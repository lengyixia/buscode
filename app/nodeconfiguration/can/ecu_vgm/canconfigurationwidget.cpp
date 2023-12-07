#include "canconfigurationwidget.h"
#include "ui_canconfigurationwidget.h"
#include <QDebug>
#include "canmsgmodel.h"
#include "canmsgdelegate.h"
#include "cansigmodel.h"
#include "hierarchicalheaderview.h"
#include "periodicmessage.h"
#include "hexeditdialog.h"
#include "projectsavehelper.h"
#include "graphicpage.h"
#include "dbobjselectdialog.h"
#include "datawindow.h"
#include <QMenu>

CanConfigurationWidget::CanConfigurationWidget(const Channel &chn,QList<PeriodicMessage*> &periodicMessages,bool canSetChn,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CanConfigurationWidget)
    , m_periodicMessages(periodicMessages)
    , m_channel(chn)
    , m_canSetChannel(canSetChn)
{
    ui->setupUi(this);
    initMsgView(chn,periodicMessages);
    initSigView(chn,periodicMessages);
}

CanConfigurationWidget::~CanConfigurationWidget()
{
    qDebug() << __func__;
    delete ui;
}

void CanConfigurationWidget::initMsgView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    m_msgmodel = new CanMsgModel(chn.name,periodicMessages,this);
    ui->msgTableView->setModel(m_msgmodel);
    m_msgdelegate = new CanMsgDelegate(periodicMessages,m_canSetChannel,this);
    ui->msgTableView->setItemDelegate(m_msgdelegate);

    //CanSigModel

    //设置列宽
    ui->msgTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->msgTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->msgTableView->horizontalHeader()->setStretchLastSection(true);

    ui->msgTableView->resizeColumnToContents(CanPeriodicMessage::Name);
    ui->msgTableView->resizeColumnToContents(CanPeriodicMessage::Brs);
    ui->msgTableView->resizeColumnToContents(CanPeriodicMessage::Enable);
    for(int i =CanPeriodicMessage::Bit0;i<=CanPeriodicMessage::Add;++i)
    {
        ui->msgTableView->setColumnWidth(i, 32);
    }

    ui->msgTableView->setColumnWidth(CanPeriodicMessage::Id,75);
    ui->msgTableView->setColumnWidth(CanPeriodicMessage::Chn,75);
    ui->msgTableView->setColumnWidth(CanPeriodicMessage::Format,100);
    ui->msgTableView->setColumnWidth(CanPeriodicMessage::DataLen,65);
    ui->msgTableView->setColumnWidth(CanPeriodicMessage::Period,65);
    ui->msgTableView->setColumnWidth(CanPeriodicMessage::Delay,65);
    ui->msgTableView->setColumnWidth(CanPeriodicMessage::Times,65);

    ui->msgTableView->resizeColumnToContents(CanPeriodicMessage::Comment);
}

void CanConfigurationWidget::initSigView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages)
{
    HierarchicalHeaderView *hvSignal = new HierarchicalHeaderView(Qt::Horizontal, ui->sigTableView);
    hvSignal->setHighlightSections(true);
    hvSignal->setSectionsClickable(true);
    ui->sigTableView->setHorizontalHeader(hvSignal);

    m_sigmodel = new CanSigModel(chn,periodicMessages);
    ui->sigTableView->setModel(m_sigmodel);
//    m_sigdelegate = new CanMsgDelegate(periodicMessages);
//    ui->sigTableView->setItemDelegate(m_sigdelegate);

    ui->sigTableView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->sigTableView, &QTableView::customContextMenuRequested, this, &CanConfigurationWidget::onContextMenuRequested);

    ui->sigTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->sigTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->sigTableView->horizontalHeader()->setStretchLastSection(true);

    ui->sigTableView->setColumnWidth(static_cast<int>(CanSigModel::CanSigCol::Dec), 25);
    ui->sigTableView->setColumnWidth(static_cast<int>(CanSigModel::CanSigCol::Inc), 25);
    ui->sigTableView->setColumnWidth(static_cast<int>(CanSigModel::CanSigCol::Enable), 48);
    ui->sigTableView->resizeColumnToContents(static_cast<int>(CanSigModel::CanSigCol::Enable));
}

void CanConfigurationWidget::addsignalselect(const QString &winName, const QString &signalName)
{
    QString chnname = m_channel.name;

    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();   
    if(winName == ""){
        obj.getMainwindow()->quickCreateGraphic();
        QList<GraphicPage *> graphiclist = obj.getGraphicList();

        GraphicPage *latestPage = graphiclist.last();
        latestPage->addselectSignal(chnname,signalName);
        latestPage->show();

    }else {
        QList<GraphicPage *> graphiclist = obj.getGraphicList();
        for (GraphicPage *page : graphiclist)
        {
            if (page->windowTitle() == winName)
            {
                page->addselectSignal(chnname,signalName);
                break;
            }
        }
    }
}

void CanConfigurationWidget::addsignalDataWindow(const QString &winName, const QString &signalName)
{
    QString chnname = m_channel.name;
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    if(winName == ""){
        obj.getMainwindow()->quickCreateData();
        QList<DataWindow *> datalist = obj.getDataWindowList();

        DataWindow *latestPage = datalist.last();
        latestPage->addselectSignal(chnname,signalName);
        latestPage->show();

    }else {
        QList<DataWindow *> datalist = obj.getDataWindowList();
        for (DataWindow *page : datalist)
        {
            if (page->windowTitle() == winName)
            {
                page->addselectSignal(chnname,signalName);
                break;
            }
        }
    }
}

void CanConfigurationWidget::setMessageFromDb()
{
    DbcSignalSelectDialog d(m_channel,this);
    QStringList sigNameList;
    QList<quint32> msgdbcKeyList;
    if(!d.customExec()) return;
    if(!d.getSelectSignal(sigNameList, msgdbcKeyList)) return;
    if(msgdbcKeyList.size()<=0) return;

    int row = ui->msgTableView->currentIndex().row();
    if(row == m_periodicMessages.size())//创建
    {
        m_msgmodel->addNewRow(m_periodicMessages.size());
    }
    //修改数据内容
    CanPeriodicMessage *cpm = static_cast<CanPeriodicMessage*>(m_periodicMessages[row]);
    cpm->setDataFromDb(m_channel.name,msgdbcKeyList[0]);
}

void CanConfigurationWidget::on_msgTableView_doubleClicked(const QModelIndex &index)
{
    switch (index.column())
    {
        case CanPeriodicMessage::Name:
        {
            if(m_canSetChannel) return;    //true表示是sendwidget窗口
            if(m_periodicMessages.count() < index.row()) return;
            setMessageFromDb();
            break;
        }
        case CanPeriodicMessage::Id:
        {
            m_msgmodel->addNewRow(index.row());
            break;
        }
        case CanPeriodicMessage::Add:
        {
            if(m_periodicMessages.count() <= index.row()) return;
            HexEditDialog dialog(&m_periodicMessages[index.row()]->getDataRef(), this);
            dialog.exec();
            break;
        }
        default:
        {
            break;
        }
    }
}

void CanConfigurationWidget::on_msgTableView_clicked(const QModelIndex &index)
{
    m_sigmodel->setActivedMsgIdx(index.row());
}

void CanConfigurationWidget::on_copyBtn_clicked()
{
    int row = ui->msgTableView->currentIndex().row();
    m_msgmodel->copyRow(row);
}

void CanConfigurationWidget::on_addBtn_clicked()
{
    m_msgmodel->addNewRow(m_periodicMessages.size());
}

void CanConfigurationWidget::on_delBtn_clicked()
{
    QModelIndex idx = ui->msgTableView->currentIndex();
    if(!idx.isValid()) return;

    int r = idx.row();
    if(r<0 || r>=m_periodicMessages.size()) return;

    PeriodicMessage *m = m_periodicMessages[r];
    m_periodicMessages.removeAt(r);
    delete m;
    m_msgmodel->refresh();
}

void CanConfigurationWidget::on_enablebtn_clicked()
{
    for(int i =0;i<m_periodicMessages.size();++i)
    {
        m_periodicMessages[i]->setEnable(true);
    }
    m_msgmodel->refresh();
}

void CanConfigurationWidget::on_disableBtn_clicked()
{
    for(int i =0;i<m_periodicMessages.size();++i)
    {
        m_periodicMessages[i]->setEnable(false);
    }
    m_msgmodel->refresh();
}

void CanConfigurationWidget::onContextMenuRequested(const QPoint &pos)
{
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    QList<GraphicPage *> graphiclist = obj.getGraphicList();
    QList<DataWindow *> datawindowlist = obj.getDataWindowList();

    QStringList list;
    for (GraphicPage *page : graphiclist)
    {
        list.append(page->windowTitle());
    }

    QStringList list_2;
    for (DataWindow *page_2 : datawindowlist)
    {
        list_2.append(page_2->windowTitle());
    }

    // 创建菜单栏
    QMenu contextMenu(this);
    QMenu graphicMenu;
    QMenu dataMenu;
    contextMenu.addAction(graphicMenu.menuAction());
    contextMenu.addAction(dataMenu.menuAction());
    graphicMenu.setTitle("Add to Graphic Windows");
    dataMenu.setTitle("Add to Data Windows");
    //dataMenu.setIcon(iconData);
    //graphicMenu.setIcon(iconGraphic);
    // 添加菜单项
//    QAction *action1 = graphicMenu.addAction(iconGraphic,"New Graphic Window");
//    QAction *action3 = dataMenu.addAction(iconData,"New Data Window");
    QAction *action1 = graphicMenu.addAction("New Graphic Window");
    QAction *action3 = dataMenu.addAction("New Data Window");
    // 连接菜单项的信号和槽函数
    connect(action1, &QAction::triggered, this,[=](){
        QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
        QModelIndex index = ui->sigTableView->indexAt(pos);
        QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
        QString name = model->data(index1).toString();
        qDebug()<<"name"<<name;
        addsignalselect("",name);
    });
    graphicMenu.addSeparator();
    for(auto& str:list)
    {
       QAction *action2 = graphicMenu.addAction(str);
       connect(action2, &QAction::triggered, this,[=](){
           QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
           QModelIndex index = ui->sigTableView->indexAt(pos);
           QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
           QString name = model->data(index1).toString();
           addsignalselect(str,name);
       });
    }
//==========================================================
    connect(action3, &QAction::triggered, this,[=](){
        QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
        QModelIndex index = ui->sigTableView->indexAt(pos);
        QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
        QString name = model->data(index1).toString();
        addsignalDataWindow("",name);
    });
    dataMenu.addSeparator();
    for(auto& str:list_2)
    {
        QAction *action4 = dataMenu.addAction(str);
        connect(action4, &QAction::triggered, this,[=](){
            QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
            QModelIndex index = ui->sigTableView->indexAt(pos);
            QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
            QString name = model->data(index1).toString();
            addsignalDataWindow(str,name);
        });
    }

    // 显示菜单栏
    contextMenu.exec(ui->sigTableView->viewport()->mapToGlobal(pos));
}
