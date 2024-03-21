#include "panelwidget.h"
#include "ui_panelwidget.h"
#include "panelsignalform.h"
#include "appmessagebox.h"
#include "signaldisplaydialog.h"

#include <QDebug>
#include <QStyle>
#include <QToolBar>

#define SHOWCOLUM 2
#define MAXCOLUMWIDHT 400
#define MINCOLUMWIDHT 300

PanelWidget::PanelWidget(Channel::ChannelType chnType,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PanelWidget)
    , m_chnType(chnType)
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

PanelWidget::~PanelWidget()
{
    delete ui;
}

//(vname,signame,customname,value)
QStringList PanelWidget::getChannelAndSignals()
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

void PanelWidget::addNewSignals(const QStringList &sigList)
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

void PanelWidget::initToolBar()
{
    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setIconSize(QSize(size, size));
    ui->verticalLayout->insertWidget(0,toolBar);

    m_addAct = toolBar->addAction(QIcon(":/resource/monitorpage/addSignal.png"),tr("Add Signal"));
    connect(m_addAct,&QAction::triggered,this,&PanelWidget::onAddActTriggered);

    m_delSignal = toolBar->addAction(QIcon(":/resource/monitorpage/deleteSignal.png"),tr("Delete Selected Signals"));
    connect(m_delSignal,&QAction::triggered,this,&PanelWidget::onDelSignalTriggered);

    m_delAct = toolBar->addAction(QIcon(":/resource/monitorpage/deleteAllSignal.png"),tr("Delete All Signals"));
    connect(m_delAct,&QAction::triggered,this,&PanelWidget::onDelActTriggered);

    m_runAct = toolBar->addAction(QIcon(":/resource/trace/start.png"),tr("Start"));
    connect(m_runAct,&QAction::triggered,this,&PanelWidget::onRunActTriggered);

    QAction *findAct = toolBar->addAction(QIcon(":/resource/monitorpage/find.png"),tr("Find Signal"));
    connect(findAct,&QAction::triggered,this,&PanelWidget::onFindActTriggered);
}

void PanelWidget::onNeedDelete(const QString &name)
{
    QString title = tr("Delete Signal");
    QString content = tr("Signal will be deleted.Continue?");
    QStringList btnNames = {tr("Yes"),tr("Cancel")};
    QString ret = AppMessageBox::warning(this,title,content,btnNames);
    if(ret != btnNames[0]) return;

    if(m_running)
    {
        AppMessageBox::warning(this,tr("Delete Failed"),tr("Please don't delete signal when running."));
        return;
    }
    auto psf = m_formTable[name];
    m_formTable.remove(name);
    psf->deleteLater();
    removeFunc(name);
}

void PanelWidget::onSelectedFrom(const QString &name)
{
    if(m_formTable.contains(m_lastSelectName))
    {
        m_formTable[m_lastSelectName]->setChecked(false);
    }
    if(m_lastSelectName == name)
    {
        m_lastSelectName.clear();
        return;
    }
    m_formTable[name]->setChecked(true);
    m_lastSelectName = name;
}

void PanelWidget::addItem(PanelSignalForm *psf)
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

void PanelWidget::onRunActTriggered()
{
    m_running = !m_running;
    if(m_running)
    {
        startFunc();
        m_runAct->setToolTip("Stop");
        m_runAct->setIcon(QIcon(":/resource/trace/stop.png"));
        m_addAct->setEnabled(false);
        m_delAct->setEnabled(false);
    }
    else
    {
        sotpFunc();
        m_runAct->setToolTip("Start");
        m_runAct->setIcon(QIcon(":/resource/trace/start.png"));
        m_addAct->setEnabled(true);
        m_delAct->setEnabled(true);
    }
}

void PanelWidget::onAddActTriggered()
{
    DbDisplayDialog::ChannelFlag flag;
    if(m_chnType==Channel::CanChannel) flag = DbDisplayDialog::kCanFlag;
    else if(m_chnType==Channel::FxrChannel) flag = DbDisplayDialog::kFxrFlag;
    else Q_ASSERT(false);
    auto sigList = AppSingleton<SignalDisplayDialog>::instance().getAllSignalInfo(flag);

    bool hasRepeat = false;
    for(const auto &[vName,sigName,id] : sigList)
    {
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

void PanelWidget::onDelActTriggered()
{
    if(m_formTable.isEmpty()) return;
    QStringList btnNames = {tr("Continue"),tr("Cancel")};
    QString ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will permanently delete all content and cannot be undone. Please operate with caution."),btnNames);
    if(ret != btnNames[0]) return;

    for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
    {
        it.value()->deleteLater();
    }
    m_formTable.clear();
}

void PanelWidget::onDelSignalTriggered()
{
    if(m_formTable.isEmpty()) return;
    if(!m_formTable.contains(m_lastSelectName)) return;

    QStringList btnNames = {tr("Continue"),tr("Cancel")};
    QString ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will permanently delete the signal and cannot be undone. Please operate with caution."),btnNames);
    if(ret != btnNames[0]) return;

    for(auto it = m_formTable.cbegin();it!=m_formTable.cend();++it)
    {
        if(it.key() == m_lastSelectName)
        {
            it.value()->deleteLater();
            break;
        }
    }
    m_formTable.remove(m_lastSelectName);
}


void test()
{
    class Solution {
    public:
        bool isMonotonic(std::vector<int>& nums) {
            bool res;
            int test = 0;
            int pre = nums.at(0);
            if(nums.size() == 1) return true;
            for(size_t i = 1;i < nums.size();++i)
            {
                if(nums.at(i) > pre)
                {
                    res = 1;
                }else {
                    test = 1;
                }
                pre = nums.at(i);
            }
            if(res == 1 && test == 0)
                return true;
        }
    };
}

void PanelWidget::onFindActTriggered()
{
    auto sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getBaseSignalInfo();
    if(sigInfoList.isEmpty()) return;
    const auto &[vName,sigName] = sigInfoList.last();
    const QString rName = QString("%1:%2").arg(vName).arg(sigName);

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
        AppMessageBox::information(this,tr("Find failed"),QString(tr("There is no signal for %1")).arg(rName));
        return;
    }
    if(m_formTable.contains(m_lastSelectName)) m_formTable[m_lastSelectName]->setChecked(false);
    panel->setChecked(true);
    m_lastSelectName = rName;
    ui->panelScrollAera->ensureWidgetVisible(panel);
}
