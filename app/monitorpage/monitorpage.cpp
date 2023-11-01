#include "monitorpage.h"
#include "ui_monitorpage.h"
#include <QButtonGroup>
#include "tracepage.h"
#include "busloadpage.h"

MonitorPage::MonitorPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MonitorPage)
{
    ui->setupUi(this);

    //初始化按钮组
    m_topBtnGroup = new QButtonGroup(this);
    m_topBtnGroup->addButton(ui->traceBtn,0);
    m_topBtnGroup->addButton(ui->graphicBtn,1);
    m_topBtnGroup->addButton(ui->dataBtn,2);
    m_topBtnGroup->addButton(ui->loadBtn,3);
    connect(m_topBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&MonitorPage::onTopBtnsClicked);

    //初始化子页面
    ui->stackedWidget->insertWidget(0,new TracePage);
    ui->stackedWidget->insertWidget(1,new QWidget);
    ui->stackedWidget->insertWidget(2,new QWidget);
    ui->stackedWidget->insertWidget(3,new BusLoadPage);
    ui->stackedWidget->setCurrentIndex(0);
}

MonitorPage::~MonitorPage()
{
    delete ui;
}

void MonitorPage::onTopBtnsClicked(int idx)
{
//<<<<<<< HEAD
//    //设置view
//    ui->treeView->setSelectionBehavior(QTreeView::SelectRows);
//    ui->treeView->setFocusPolicy(Qt::NoFocus);
//    ui->treeView->setAlternatingRowColors(true);
//    ui->treeView->setStyleSheet("alternate-background-color:#81E98B;");

//    ui->treeView->header()->setStretchLastSection(true);
//    //ui->treeView->header()->setSectionsClickable(true);
//    //connect(ui->treeView->header(),&QHeaderView::sectionClicked,this,&MonitorPage::onSectionClicked);

//    //添加模型
//    m_showModel = new MonitorModel(ui->treeView,this);
//    m_proxyModel = new MonitorProxyModel(m_filterData,this);
//    m_proxyModel->setSourceModel(m_showModel);
//    ui->treeView->setModel(m_proxyModel);

//    //设置列宽
//    ui->treeView->setColumnWidth(1,80);
//    ui->treeView->setColumnWidth(2,80);
//    ui->treeView->setColumnWidth(3,100);
//    ui->treeView->setColumnWidth(4,50);
//    ui->treeView->setColumnWidth(5,100);
}

//void MonitorPage::onCanMsgReadyRead(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs)
//{
//    //只负责插入数据
//    for(int i =0;i<msgs.size();++i)
//    {
//        static int ii = 0;
//        MonitorRow *data = new MonitorRow;
//        data->time =  ++ii;//msg->m_timestamp.stamp.microsecond;
//        data->chnName = AppSingleton<ConnObject>::instance().getVirualName(QString((char*)msgs[i]->PortName));
//        data->id = msgs[i]->m_Id.canId;
//        data->frameType = MonitorRow::CANSTD;//"CAN STD";
//        data->isTx = false;
//        data->data = QByteArray((char*)msgs[i]->data,msgs[i]->dataLeng);

//        qDebug() << data->chnName;

//        m_showModel->appendData(data);
//        m_filterTreeWidget->appendData(data);
//    }
//}

//void MonitorPage::onUpdateTimerTimeOut()
//{
//    //刷新treeview
//    m_showModel->updateUi();

//    //刷新treewidget
//    m_filterTreeWidget->updateUi();
//}

//void MonitorPage::on_startMonitorBtn_clicked()
//{
//    m_updateUiTimer->start(250);
//}

//void MonitorPage::on_endMonitorBtn_clicked()
//{
//    m_updateUiTimer->stop();
//}

//void MonitorPage::on_filterBtn_clicked()
//{
//    QList<int> l;
//    if (ui->splitter->sizes().at(1))
//    {
//        l << 1 << 0;
//    }
//    else
//    {
//        l << this->width()*3/4 << this->width()/4;
//    }
//    ui->splitter->setSizes(l);
//=======
//    ui->stackedWidget->setCurrentIndex(idx);
//>>>>>>> 7a2dcdbdfa07c8d8452c663508132ae6efef4b5d
//}
