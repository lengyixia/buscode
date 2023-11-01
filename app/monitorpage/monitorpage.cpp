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

MonitorPage::MonitorPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MonitorPage)
{
    ui->setupUi(this);

    //初始化view
    initMonitorView();

    //添加过滤的窗口
    m_filterTreeWidget = new FilterTreeWidget(m_filterData,this);
    ui->splitter->addWidget(m_filterTreeWidget);
    ui->splitter->setSizes(QList<int>()<<this->width()*3/4 << this->width()/4);

    //初始化刷新窗口的timer
    m_updateUiTimer = new QTimer(this);
    connect(m_updateUiTimer,&QTimer::timeout,this,&MonitorPage::onUpdateTimerTimeOut);

    //连接接收到数据的信号
    connect(&AppSingleton<CanObject>::instance(),&CanObject::readyRead,this,&MonitorPage::onCanMsgReadyRead,Qt::QueuedConnection);

    //开启接收数据的线程
    m_canRecvThread = new CanReceiveThread(this);
    m_canRecvThread->start(QThread::HighPriority);

    //test
//    m_filterData.addId(17);
//    m_filterData.addIsTx(true);
//    m_filterData.addIsTx(false);
}

MonitorPage::~MonitorPage()
{
    m_canRecvThread->stopReceive();
    m_canRecvThread->wait();
    delete ui;
}

void MonitorPage::initMonitorView()
{
    //设置view
    ui->treeView->setSelectionBehavior(QTreeView::SelectRows);
    ui->treeView->setFocusPolicy(Qt::NoFocus);
    ui->treeView->setAlternatingRowColors(true);
    ui->treeView->setStyleSheet("alternate-background-color:#81E98B;");

    ui->treeView->header()->setStretchLastSection(true);
    //ui->treeView->header()->setSectionsClickable(true);
    //connect(ui->treeView->header(),&QHeaderView::sectionClicked,this,&MonitorPage::onSectionClicked);

    //添加模型
    m_showModel = new MonitorModel(ui->treeView,this);
    m_proxyModel = new MonitorProxyModel(m_filterData,this);
    m_proxyModel->setSourceModel(m_showModel);
    ui->treeView->setModel(m_proxyModel);

    //设置列宽
    ui->treeView->setColumnWidth(1,80);
    ui->treeView->setColumnWidth(2,80);
    ui->treeView->setColumnWidth(3,100);
    ui->treeView->setColumnWidth(4,50);
    ui->treeView->setColumnWidth(5,100);
}

void MonitorPage::onCanMsgReadyRead(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs)
{
    //只负责插入数据
    for(int i =0;i<msgs.size();++i)
    {
        static int ii = 0;
        MonitorRow *data = new MonitorRow;
        data->time =  ++ii;//msg->m_timestamp.stamp.microsecond;
        data->chnName = AppSingleton<ConnObject>::instance().getVirualName(QString((char*)msgs[i]->PortName));
        data->id = msgs[i]->m_Id.canId;
        data->frameType = MonitorRow::CANSTD;//"CAN STD";
        data->isTx = false;
        data->data = QByteArray((char*)msgs[i]->data,msgs[i]->dataLeng);

        qDebug() << data->chnName;

        m_showModel->appendData(data);
        m_filterTreeWidget->appendData(data);
    }
}

void MonitorPage::onUpdateTimerTimeOut()
{
    //刷新treeview
    m_showModel->updateUi();

    //刷新treewidget
    m_filterTreeWidget->updateUi();
}

void MonitorPage::on_startMonitorBtn_clicked()
{
    m_updateUiTimer->start(250);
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
