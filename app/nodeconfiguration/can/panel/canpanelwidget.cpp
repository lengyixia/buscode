#include "canpanelwidget.h"
#include "ui_canpanelwidget.h"
#include <QDebug>
#include "dbobjselectdialog.h"
#include "databasemanager.h"
#include "periodicmessage.h"
#include "panelsignalform.h"
#include <QMessageBox>

#define SHOWCOLUM 2
#define MAXCOLUMWIDHT 400
#define MINCOLUMWIDHT 300

CanPanelWidget::CanPanelWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CanPanelWidget)
{
    ui->setupUi(this);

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
        list.push_back(it.value()->vName());
        list.push_back(it.value()->sigName());
        list.push_back(it.value()->customName());
        list.push_back(it.value()->value());
    }
    return list;
}

void CanPanelWidget::addNewSignals(const QStringList &sigList)
{

}

void CanPanelWidget::resizeEvent(QResizeEvent *event)
{
    return QWidget::resizeEvent(event);
}

void CanPanelWidget::UpdateSigValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue)
{
    qDebug() << QString("msgId:%1,vName:%2,sigName:%3,sigValue:%4").arg(msgId).arg(vName,sigName,sigValue);
    if(!m_isRunning) return;
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(vName);
    if(!network) return;
    auto sig = network->findSignalByName(sigName);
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
        sig->getValueDescriptionValue(sigValue,rawValue);
    }

    for(const auto &pmsg : PeriodicMessage::m_allCycleMessage)
    {
        if(pmsg->getChnName() == vName && pmsg->getId() == msgId)
        {
            sig->encode((uint8_t*)pmsg->getDataRef().data(),rawValue);
        }
    }
}

void CanPanelWidget::onNeedDelete(const QString &name)
{
    if(m_isRunning)
    {
        QMessageBox::warning(this,"Warning","Please don't delete signal when running");
        return;
    }

    auto psf = m_formTable[name];
    m_formTable.remove(name);
    psf->deleteLater();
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

void CanPanelWidget::on_addSigBtn_clicked()
{
    AllDbSignalSelectDialog d;
    if(!d.customExec()) return;

    QList<std::tuple<QString,QString,quint32>> sigList;
    d.getSelectSignal(sigList);
                              //value ,text
    QList<std::tuple<SignalInfo,double,QString>> selectInfos;
    DataBaseManager &dbObj = AppSingleton<DataBaseManager>::instance();
    for(int i =0;i<sigList.size();++i)
    {
        const QString vname = std::get<0>(sigList[i]);
        const QString signame = std::get<1>(sigList[i]);
        const quint32 id = std::get<2>(sigList[i]);
        const QString rname = vname + ":" + signame;
        if(m_formTable.contains(rname)) continue;

        auto network = dbObj.getDbcNetwork(vname);
        if(!network) continue;

        SignalInfo sigInfo;
        double defaultValue;
        QString defaultText;
        auto sig = network->findSignalByName(signame);
        if(!sig) continue;
        sigInfo.m_msgId = id;
        sigInfo.m_vname = vname;
        sigInfo.m_sigName = signame;
        sigInfo.m_valueList = sig->getValueDescriptionTextAll();
        sigInfo.m_unit = sig->unit;
        sigInfo.m_minPhyValue = sig->minimumPhysicalValue;
        sigInfo.m_maxPhyValue = sig->maximumPhysicalValue;

        defaultValue = sig->rawToPhysicalValue(0);
        if(sigInfo.m_valueList.empty())
        {
            sigInfo.m_valueList.append(QString("%1").arg(QString::number(defaultValue, 'f', 6)));
        }
        else
        {
            defaultText = sig->getValueDescriptionText(defaultValue);
        }
        selectInfos.push_back(std::make_tuple(sigInfo,defaultValue,defaultText));
    }

    //添加控件
    PanelSignalForm *sigForm = nullptr;
    for (int i = 0; i < selectInfos.size(); i++)
    {
        SignalInfo &info = std::get<0>(selectInfos[i]);
        if (std::get<0>(selectInfos[i]).m_valueList.size() == 1)
        {
            sigForm = new PanelSignalForm(SignalContinuous, info, nullptr, "", QString("%1").arg(QString::number(std::get<1>(selectInfos[i]), 'f', 6)));
        }
        else
        {
            sigForm = new PanelSignalForm(SignalDiscrete, info, nullptr, "", QString("%1").arg(std::get<2>(selectInfos[i])), std::get<2>(selectInfos[i]));
        }

        addItem(sigForm);
        m_formTable.insert(info.m_vname + ":" + info.m_sigName, sigForm);
        connect(sigForm, &PanelSignalForm::sigValueChanged, this, &CanPanelWidget::UpdateSigValue);
        connect(sigForm, &PanelSignalForm::needDelete,this,&CanPanelWidget::onNeedDelete);
    }
}

void CanPanelWidget::on_deleteAllBtn_clicked()
{
    for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
    {
        it.value()->deleteLater();
    }
    m_formTable.clear();
}

void CanPanelWidget::on_runningBtn_clicked()
{
    m_isRunning = !m_isRunning;
    QString tip = "start";
    QString iconPath = ":/resource/trace/start.png";
    if(m_isRunning)
    {
        tip = "stop";
        iconPath = ":/resource/trace/stop.png";
    }

    ui->runningBtn->setToolTip(tip);
    ui->runningBtn->setIcon(QIcon(iconPath));
    ui->addSigBtn->setEnabled(!m_isRunning);
    ui->deleteAllBtn->setEnabled(!m_isRunning);

    //如果是运行，需要发送一遍信号
    if(m_isRunning)
    {
        for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
        {
            UpdateSigValue(it.value()->msgId(),
                           it.value()->vName(),
                           it.value()->sigName(),
                           it.value()->value());
        }
    }
}
