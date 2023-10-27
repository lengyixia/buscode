#include "monitorpage.h"
#include "ui_monitorpage.h"
#include <QDebug>
#include "canobject.h"
#include "canreceivethread.h"
#include "monitoritem.h"
#include "monitormodel.h"
#include "monitorproxymodel.h"
#include "filtertreewidget.h"
#include <QCheckBox>
#include <QTimer>
#include "connobject.h"
#include <QButtonGroup>
#include <QFileDialog>
#include "blflogwritter.h"
#include "conversion.h"

MonitorPage::MonitorPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MonitorPage)
{
    ui->setupUi(this);

    //初始化按钮组
    //initButtonGroup();

    //初始化view
    initMonitorView();

    //添加过滤的窗口
    m_filterTreeWidget = new FilterTreeWidget(m_filterData,this);
    connect(m_filterTreeWidget,&FilterTreeWidget::filterDataChange,this,&MonitorPage::onFilterDataChange);
    ui->splitter->addWidget(m_filterTreeWidget);
    ui->splitter->setSizes(QList<int>()<<1<<0);

    //初始化刷新窗口的timer
    m_updateUiTimer = new QTimer(this);
    connect(m_updateUiTimer,&QTimer::timeout,this,&MonitorPage::onUpdateTimerTimeOut);

    //连接接收到数据的信号
    connect(&AppSingleton<CanObject>::instance(),&CanObject::readyRead,this,&MonitorPage::onCanMsgReadyRead,Qt::QueuedConnection);

    //开启接收数据的线程
    m_canRecvThread = new CanReceiveThread(this);
    m_canRecvThread->start(QThread::HighPriority);
}

MonitorPage::~MonitorPage()
{
    if(m_canRecvThread)
    {
        m_canRecvThread->stopReceive();
        m_canRecvThread->wait();
    }
    delete ui;
}

//void MonitorPage::initButtonGroup()
//{
//    QButtonGroup *runGroup = new QButtonGroup(this);
//    runGroup->addButton(ui->startMonitorBtn);
//    runGroup->addButton(ui->endMonitorBtn);
//    runGroup->addButton(ui->stopMonitorBtn);

//    QButtonGroup *logGroup = new QButtonGroup(this);
//    logGroup->addButton(ui->startRecordBtn);
//    logGroup->addButton(ui->stopRecordBtn);
//}

void MonitorPage::initMonitorView()
{
    //设置view
    ui->treeView->setSelectionBehavior(QTreeView::SelectRows);
    ui->treeView->setFocusPolicy(Qt::NoFocus);
    ui->treeView->setUniformRowHeights(true);
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->treeView->setAlternatingRowColors(true);
    ui->treeView->setStyleSheet("alternate-background-color:#81E98B;");

    ui->treeView->header()->setStretchLastSection(true);
    //ui->treeView->header()->setSectionsClickable(true);
    //connect(ui->treeView->header(),&QHeaderView::sectionClicked,this,&MonitorPage::onSectionClicked);

    //添加模型
    m_showModel = new MonitorModel(ui->treeView,this,true);
    m_proxyModel = new MonitorProxyModel(m_filterData,this);
    m_proxyModel->setSourceModel(m_showModel);
    ui->treeView->setModel(m_proxyModel);
    m_showModel->setViewColumnWidth();
}

void MonitorPage::onCanMsgReadyRead(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs)
{
    //只负责插入数据
    for(int i =0;i<msgs.size();++i)
    {
        QList<QVariant> data = getCanRowFromRx(msgs[i]);
        m_showModel->appendData(data);
        m_filterTreeWidget->appendData(data);
    }
    m_hasNewData = true;
}

void MonitorPage::onUpdateTimerTimeOut()
{
    if(!m_hasNewData) return;

    m_showModel->updateUi();        //刷新treeview
    m_filterTreeWidget->updateUi(); //刷新treewidget

    m_hasNewData = false;
}

void MonitorPage::onFilterDataChange()
{
    if(m_updateUiTimer->isActive())
    {
        m_hasNewData = true;
        return;
    }
    m_showModel->updateUi();
}

void MonitorPage::on_startMonitorBtn_clicked()
{
    m_updateUiTimer->start(200);
}

void MonitorPage::on_endMonitorBtn_clicked()
{
    m_updateUiTimer->stop();
}

void MonitorPage::on_filterBtn_clicked()
{
    QList<int> l;
    if (ui->splitter->sizes().at(1))
    {
        l << 1 << 0;
    }
    else
    {
        l << this->width()*3/4 << this->width()/4;
    }
    ui->splitter->setSizes(l);
}

//记录日志
void MonitorPage::on_startRecordBtn_clicked()
{
//#ifdef QT_NO_DEBUG
    QString fileName = QFileDialog::getSaveFileName(this,"Save","./","BusInsight Log Files (*.blf)");
    qDebug() << fileName;
//#else
//    QString fileName = "C:/Users/dingyu/Desktop/123.blf";
//#endif

    m_blfLogger = new BlfLogWritter(fileName,this);
    if(!m_blfLogger->startLog())
    {
        m_blfLogger->deleteLater();
        m_blfLogger = nullptr;
        //提示失败
    }
}

//完成记录
void MonitorPage::on_stopRecordBtn_clicked()
{
    m_blfLogger->deleteLater();
    m_blfLogger = nullptr;
}
