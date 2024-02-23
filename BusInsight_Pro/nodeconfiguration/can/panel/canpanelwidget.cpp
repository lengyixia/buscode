#include "canpanelwidget.h"
#include "ui_canpanelwidget.h"
#include <QDebug>
#include <QStyle>
#include <QToolBar>
#include "dbobjselectdialog.h"
#include "databasemanager.h"
#include "canperiodicmessage.h"
#include "panelsignalform.h"
#include "appmessagebox.h"
#include "projectobject.h"

#define SHOWCOLUM 2
#define MAXCOLUMWIDHT 400
#define MINCOLUMWIDHT 300
extern bool isChinese;
CanPanelWidget::CanPanelWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CanPanelWidget)
{
    ui->setupUi(this);
    initToolBar();

    for(int i=0;i<SHOWCOLUM;i++)
    {
        QWidget* wid=new QWidget;
        wid->setSizePolicy(QSizePolicy::Policy::Maximum,QSizePolicy::Policy::Preferred);
        wid->setMaximumWidth(MAXCOLUMWIDHT);
        QVBoxLayout* vlay=new QVBoxLayout;
        wid->setLayout(vlay);
        vlay->addStretch();
        vlay->setAlignment(Qt::AlignLeft);
        ui->horizontalLayout_3->setAlignment(Qt::AlignLeft);
        ui->horizontalLayout_3->addWidget(wid,1);
        m_widgets.append(wid);
    }
    setWindowFlag(Qt::WindowMinMaxButtonsHint);
    ui->panelScrollAera->ensureWidgetVisible(ui->panelAera);
    ui->panelAera->setStyleSheet("background-color:rgb(240,240,240);");
}

CanPanelWidget::~CanPanelWidget()
{
    delete ui;
}

//(vname,signame,customname,value)
QStringList CanPanelWidget::getChannelAndSignals()
{
    QStringList list;
    for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
    {
        quint32 id = it.value()->msgId();
        QString vname = it.value()->vName();
        QString signame  = it.value()->sigName();
        QString customname = it.value()->customName();
        QString value = it.value()->value();
        QString lineData = QString("%1,%2,%3,%4,%5").arg(id)
                                                    .arg(vname,signame,customname,value);
        list.push_back(lineData);
    }
    return list;
}

void CanPanelWidget::addNewSignals(const QStringList &sigList)
{
    for(int i =0;i<sigList.size();++i)
    {
        QStringList lineData = sigList[i].split(",");
        if(lineData.size()!=5) continue;
        const quint32 id = lineData[0].toUInt();
        const QString vName = lineData[1];
        const QString sigName = lineData[2];
        const QString customname = lineData[3];
        const QString value = lineData[4];
        addNewPanelSignalForm(id,vName,sigName,value,customname);
    }
}

void CanPanelWidget::initToolBar()
{
    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setIconSize(QSize(size, size));
    ui->verticalLayout->insertWidget(0,toolBar);

    m_addAct = toolBar->addAction(QIcon(":/resource/monitorpage/openfile.png"),"Add Signal");
    connect(m_addAct,&QAction::triggered,this,&CanPanelWidget::onAddActTriggered);

    m_delAct = toolBar->addAction(QIcon(":/resource/trace/disableAll.png"),"Delete All Signals");
    connect(m_delAct,&QAction::triggered,this,&CanPanelWidget::onDelActTriggered);

    m_delSignal = toolBar->addAction(QIcon(":/resource/trace/delete.png"),"Delete Selected Signals");
    connect(m_delSignal,&QAction::triggered,this,&CanPanelWidget::onDelSignalTriggered);

    m_runAct = toolBar->addAction(QIcon(":/resource/trace/start.png"),"Start");
    connect(m_runAct,&QAction::triggered,this,&CanPanelWidget::onRunActTriggered);

    QAction *findAct = toolBar->addAction(QIcon(":/resource/monitorpage/find.png"),"Find Signal");
    connect(findAct,&QAction::triggered,this,&CanPanelWidget::onFindActTriggered);
}

void CanPanelWidget::addNewPanelSignalForm(quint32 id,const QString &vName,const QString &sigName,const QString &sigValue,const QString &customName)
{
    //获取信息
    SignalInfo sigInfo;
    double defaultValue;
    QString defaultText;
    const QString rname = vName + ":" + sigName;
    if(m_formTable.contains(rname)) return;

    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(vName);
    if(!network) return;
    auto sig = network->findSignalByName(sigName);
    if(!sig) return;
    sigInfo.m_msgId = id;
    sigInfo.m_vname = vName;
    sigInfo.m_sigName = sigName;
    sigInfo.m_valueList = sig->getValueDescriptionTextAll();
    sigInfo.m_unit = sig->unit;
    sigInfo.m_minPhyValue = sig->minimumPhyValue();
    sigInfo.m_maxPhyValue = sig->maximumPhyValue();
    defaultValue = sig->rawToPhysicalValue(0);

    //直接在 sig->getValueDescriptionTextAll() 加上value值
//    bool ok = false;
//    DataBaseManager &dbObj = AppSingleton<DataBaseManager>::instance();
//    auto it = dbObj.getDbcMessage(vName,id,ok).m_signals.cbegin();
//    double p =0;
//    for (int i =0;i< sigInfo.m_valueList.count();i++)
//    {
//        it->getValueDescriptionValue(sigInfo.m_valueList.at(i),p);
//        QString pre = QString("[")+QString::number(it->physicalToRawValue(p))+QString("]");
//        sigInfo.m_valueList.replace(i,pre+sigInfo.m_valueList.at(i));
//    }

    if(sigInfo.m_valueList.empty())
    {
        QString tmp = sigValue.isEmpty() ? QString::number(defaultValue,'f',6)
                                       : sigValue;
        sigInfo.m_valueList.append(tmp);
    }
    else
    {
        defaultText = sigValue.isEmpty() ? sig->getValueDescriptionText(defaultValue)
                                         : sigValue;
    }

    //创建控件
    PanelSignalForm *sigForm = nullptr;
    if(sigInfo.m_valueList.size()==1)
    {
        sigForm = new PanelSignalForm(SignalContinuous,sigInfo,nullptr,QString::number(defaultValue,'f',6));
    }
    else
    {
        sigForm = new PanelSignalForm(SignalDiscrete,sigInfo,nullptr,defaultText,defaultText);
    }
    if(!customName.isEmpty()) sigForm->setCustomName(customName);
    addItem(sigForm);
    m_formTable.insert(rname,sigForm);
    connect(sigForm, &PanelSignalForm::sigValueChanged, this, &CanPanelWidget::UpdateSigValue);
    connect(sigForm, &PanelSignalForm::needDelete,this,&CanPanelWidget::onNeedDelete);
    connect(sigForm,&PanelSignalForm::selected,this,&CanPanelWidget::restoreStyleSheet);
}

void CanPanelWidget::UpdateSigValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue)
{

//    DataBaseManager &dbObj = AppSingleton<DataBaseManager>::instance();
//    bool ok =false;
//    auto it = dbObj.getDbcMessage(vName,msgId,ok).m_signals.cbegin();
//    double p =0;
//    it->getValueDescriptionValue(sigName,p);

    int j = sigName.indexOf("]");
    QString temp = sigName.mid(j+1,-1);

    //qDebug() <<QString("msgId:%1,vName:%2,sigName:%3,sigValue:%4").arg(msgId).arg(vName,sigName,sigValue);
    if(!m_isRunning) return;
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(vName);
    if(!network) return;
    auto sig = network->findSignalByName(temp);
    if(!sig) return;

    bool ok;
    double value = sigValue.toDouble(&ok);
    double rawValue = 0;
    if(ok) //滑动条
    {
        rawValue = sig->physicalToRawValue(value);
    }
    else //下拉框
    {
        /// @date: 2024.01.18 change by whm
        /// @brief:格式改为了:[值]信号描述，如[9]Reserve.
        /// 所以要去掉sigValue前面的[值]
        QString sigText = sigValue;
        int pos = sigText.indexOf(']');
        if(pos != -1) sigText = sigText.mid(pos+1);
        sig->getValueDescriptionValue(sigText,rawValue);
    }

    QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
    for(const auto &pmsg : CanPeriodicMessage::m_allCycleMessage)
    {
        if(pmsg->getChnName() == vName && pmsg->getId() == msgId)
        {
            sig->encode((uint8_t*)pmsg->getMessageRef().data(),rawValue);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateMsgModel(pmsg,true);
        }
    }
}

void CanPanelWidget::onNeedDelete(const QString &name)
{
    QString title = "Delete Signal";
    QString content = "Signal will be deleted.Continue?";
    QStringList btnNames = {"Yes","Cancel"};
    if(isChinese)
    {
        title = "删除";
        content = "信号将删除，是否继续？";
        btnNames = (QStringList() << "确定" << "取消");
    }
    QString ret = AppMessageBox::warning(this,title,content,btnNames);
    if(ret != btnNames[0]) return;

    if(m_isRunning)
    {
        AppMessageBox::warning(this,"Delete Failed","Please don't delete signal when running.");
        return;
    }

    auto psf = m_formTable[name];
    m_formTable.remove(name);
    psf->deleteLater();
}

void CanPanelWidget::restoreStyleSheet(const QString &name)
{
    if(selectName != "")
    {
        if (m_formTable.contains(selectName))
        {
            auto sect = m_formTable[selectName];
            sect->setStyleSheet(savedStyleSheet);
        }
    }

    selectName = name;

    if (m_formTable.contains(name)) {
        auto psf = m_formTable.value(name);
        savedStyleSheet = psf->styleSheet();
    }
}

void CanPanelWidget::addItem(PanelSignalForm *psf)
{
    int column=0;
    QVBoxLayout* firstlay=dynamic_cast<QVBoxLayout*>(m_widgets.first()->layout());
    int count=firstlay->count();
    for (int i=0;i<m_widgets.size();i++) {
        QVBoxLayout* lay=dynamic_cast<QVBoxLayout*>(m_widgets.at(i)->layout());
        if(count>lay->count())
        {
            count=lay->count();
            column=i;
        }
    }
    QVBoxLayout* lay=dynamic_cast<QVBoxLayout*>(m_widgets.at(column)->layout());
    int pos=lay->count()-1;
    lay->insertWidget(pos,psf);
}

void CanPanelWidget::onRunActTriggered()
{
    m_isRunning = !m_isRunning;

    if(m_isRunning)
    {
        m_runAct->setToolTip("Stop");
        m_runAct->setIcon(QIcon(":/resource/trace/stop.png"));
        m_addAct->setEnabled(false);
        m_delAct->setEnabled(false);

        //启动时先发送一遍信号
        for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
        {
            UpdateSigValue(it.value()->msgId(),
                           it.value()->vName(),
                           it.value()->sigName(),
                           it.value()->value());
        }
    }
    else
    {
        m_runAct->setToolTip("Start");
        m_runAct->setIcon(QIcon(":/resource/trace/start.png"));
        m_addAct->setEnabled(true);
        m_delAct->setEnabled(true);
    }
}

void CanPanelWidget::onAddActTriggered()
{
    AllDbcSignalSelectDialog d;
    if(!d.customExec()) return;

    QList<std::tuple<QString,QString,quint32>> sigList;
    d.getSelectSignal(sigList);

    bool hasRepeat = false;
    for(int i =0;i<sigList.size();++i)
    {
        quint32 id = std::get<2>(sigList[i]);
        QString vName = std::get<0>(sigList[i]);
        QString sigName = std::get<1>(sigList[i]);
        if(m_formTable.contains(vName+":"+sigName))
        {
            hasRepeat = true;
            continue;
        }
        addNewPanelSignalForm(id,vName,sigName);
    }
    if(hasRepeat)
    {
        AppMessageBox::information(this,tr("Tip"),tr("There are added signals that have been ignored."));
    }
}

void CanPanelWidget::onDelActTriggered()
{
    if(m_formTable.isEmpty()) return;
    QStringList btnNames = {"Continue","Cancel"};
    QString ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will permanently delete all content and cannot be undone. Please operate with caution."),btnNames);
    if(ret != btnNames[0]) return;

    for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
    {
        it.value()->deleteLater();
    }
    m_formTable.clear();
}

void CanPanelWidget::onDelSignalTriggered()
{
    if(m_formTable.isEmpty()) return;
    if(!m_formTable.contains(selectName)) return;

    QStringList btnNames = {"Continue","Cancel"};
    QString ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will permanently delete the signal and cannot be undone. Please operate with caution."),btnNames);
    if(ret != btnNames[0]) return;

    for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
    {
        if(it.key() == selectName)
        {
            it.value()->deleteLater();
            break;
        }
    }

    m_formTable.remove(selectName);
}

void CanPanelWidget::onFindActTriggered()
{
    const QString rName = AllDbcSignalSelectDialog::getRealSigName();
    if(rName.isEmpty()) return;

    PanelSignalForm *panel = nullptr;
    for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
    {
        if(it.key() == rName)
        {
            panel = it.value();
            break;
        }
    }

    if(!panel)
    {
        AppMessageBox::information(this,"Find failed",QString("There is no signal for %1").arg(rName));
        return;
    }

    panel->setSelected(true);
    ui->panelScrollAera->ensureWidgetVisible(panel);
}
