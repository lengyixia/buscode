#include "canconfigurationwidget.h"
#include "ui_canconfigurationwidget.h"
#include <QDebug>
#include <QMenu>
#include "canmsgmodel.h"
#include "canmsgdelegate.h"
#include "cansigmodel.h"
#include "cansigdelegate.h"
#include "hierarchicalheaderview.h"
#include "canperiodicmessage.h"
#include "hexeditdialog.h"
#include "projectsavehelper.h"
#include "graphicwidget.h"
#include "datawindow.h"
#include "appmessagebox.h"
#include "projectobject.h"
#include "signaldisplaydialog.h"
#include "canmsgdisplaydialog.h"
#include "canperiodicmessage.h"
#include "mainwindow.h"
#include "bscore.h"

CanConfigurationWidget::CanConfigurationWidget(const Channel &chn,QList<CanPeriodicMessage*> &periodicMessages,bool canSetChn,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CanConfigurationWidget)
    , m_periodicMessages(periodicMessages)
    , m_channel(chn)
    , m_canSetChannel(canSetChn)
{
    ui->setupUi(this);
    initMsgView(chn,periodicMessages);
    initSigView(chn,periodicMessages);

    connect(m_msgmodel,&CanMsgModel::dataChanged,this,&CanConfigurationWidget::onCanMsgModelDataChanged);
    connect(m_sigmodel,&CanSigModel::dataChanged,this,&CanConfigurationWidget::onCanSigModelDataChanged);
    BsCore &bsCore=AppSingleton<BsCore>::instance();
    connect(m_sigmodel,&CanSigModel::dataChanged,[&](QModelIndex index1,QModelIndex index2){
        if(index1!=index2||!index1.isValid()) return;
        int cMsgRow=m_sigmodel->getActivedMsgIdx();
        auto chnIndex=m_msgmodel->index(cMsgRow,2);
        if(!chnIndex.isValid())
            return;
        auto idIndex=m_msgmodel->index(cMsgRow,1);
        if(!idIndex.isValid())
            return;
        int row=index1.row();
        auto nameIndex=m_sigmodel->index(row,0);
        if(!nameIndex.isValid())
            return;
        auto valueIndex=m_sigmodel->index(row,2);
        if(!valueIndex.isValid())
            return;
        PanelNeedPara para;
        para.chnName=chnIndex.data().toString();
        para.sigName=nameIndex.data().toString();
        para.msgId=idIndex.data().toString().toUInt(nullptr,16);
        para.phyValue=valueIndex.data().toDouble();
        QVariant inValue=QVariant::fromValue(&para);
        emit bsCore.eventTrigger(BsCore::eventType::eFrame,inValue);
    });
    connect(&AppSingleton<ProjectObject>::instance(),QOverload<CanPeriodicMessage*,bool>::of(&ProjectObject::updateMsgModel),this,&CanConfigurationWidget::onUpdateMsgModel,Qt::QueuedConnection);
}

CanConfigurationWidget::~CanConfigurationWidget()
{
    delete ui;
}

void CanConfigurationWidget::setActive(bool active)
{
    m_active = active;
    for(auto *msg : m_periodicMessages)
    {
        msg->setActive(active);
        QThread::msleep(15);
    }
}

//此函数给pannel界面使用添加消息
void CanConfigurationWidget::addMessage(const QString chnName,  quint32 id)
{
    m_msgmodel->addNewRow(m_periodicMessages.size(),m_active,isEnable);
    //修改数据内容
    m_periodicMessages.last()->setDataFromDb(chnName,id);
    qDebug()<<"addMessage End";
}

void CanConfigurationWidget::initMsgView(const Channel &chn,QList<CanPeriodicMessage*> &periodicMessages)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    m_msgmodel = new CanMsgModel(chn.name,periodicMessages,this);
    ui->msgTableView->setModel(m_msgmodel);
    m_msgdelegate = new CanMsgDelegate(periodicMessages,m_canSetChannel,this);
    ui->msgTableView->setItemDelegate(m_msgdelegate);

    //设置列宽
    ui->msgTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->msgTableView->verticalHeader()->setDefaultSectionSize(16);
    ui->msgTableView->verticalHeader()->setMinimumWidth(24);

    ui->msgTableView->horizontalHeader()->setStretchLastSection(true);

    QVector<int> msgTableWidths = {
        111,69,87,91,29,63,53,61,61,61
    };

    const int num = static_cast<int>(CanMsgColumn::Comment);
    for(int i =0;i<num;++i)
    {
        if(i<msgTableWidths.size())
        {
            ui->msgTableView->setColumnWidth(i,msgTableWidths[i]);
        }
        else
        {
            ui->msgTableView->setColumnWidth(i,29);
        }
    }
}

void CanConfigurationWidget::initSigView(const Channel &chn,QList<CanPeriodicMessage*> &periodicMessages)
{
    HierarchicalHeaderView *hvSignal = new HierarchicalHeaderView(Qt::Horizontal, ui->sigTableView);
    hvSignal->setHighlightSections(true);
    hvSignal->setSectionsClickable(true);
    ui->sigTableView->setHorizontalHeader(hvSignal);

    m_sigmodel = new CanSigModel(chn,periodicMessages,this);
    ui->sigTableView->setModel(m_sigmodel);
    m_sigdelegate = new CanSigDelegate(periodicMessages,this);
    ui->sigTableView->setItemDelegate(m_sigdelegate);
    ui->sigTableView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->sigTableView, &QTableView::customContextMenuRequested, this, &CanConfigurationWidget::onContextMenuRequested);

    ui->sigTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->sigTableView->verticalHeader()->setDefaultSectionSize(16);
    ui->sigTableView->verticalHeader()->setMinimumWidth(24);
    ui->sigTableView->horizontalHeader()->setStretchLastSection(true);

    QVector<int> sigTableWidths = {
        220,160,160,160
    };

    for(int i =0;i<sigTableWidths.size();++i)
    {
        ui->sigTableView->setColumnWidth(i,sigTableWidths[i]);
    }
}

void CanConfigurationWidget::addsignalselect(const QString &winName, const QString &signalName,const QString &chnname)
{
    //    QString chnname = m_channel.name;

    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    if(winName == ""){
        obj.getMainwindow()->quickCreateGraphic();
        QList<GraphicWidget *> graphiclist = obj.getGraphicList();

        GraphicWidget *latestPage = graphiclist.last();
        SigInfo sigInfo;
        sigInfo.m_sigName=signalName;
        latestPage->addSignal(chnname,sigInfo);
        latestPage->show();

    }else {
        QList<GraphicWidget *> graphiclist = obj.getGraphicList();
        for (GraphicWidget *page : graphiclist)
        {
            if (page->windowTitle() == winName)
            {
                SigInfo sigInfo;
                sigInfo.m_sigName=signalName;
                if(!page->addSignal(chnname,sigInfo))
                {
                    AppMessageBox::information(this,tr("Tip"),tr("There are added signals that have been ignored."));
                }
                break;
            }
        }
    }
}

void CanConfigurationWidget::addsignalDataWindow(const QString &winName, const QString &signalName,const QString &chnname)
{
    //    QString chnname = m_channel.name;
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

void CanConfigurationWidget::delesignal(quint32 id)
{
    for (int i = 0; i < m_periodicMessages.size(); ++i)
    {
        if (m_periodicMessages[i]->getId() == id)
        {
            CanPeriodicMessage *m = m_periodicMessages[i];
            m_periodicMessages.removeAt(i);
            delete m;
            m_msgmodel->refresh();
            break;
        }
    }
}

void CanConfigurationWidget::delesignal(QString chnname, quint32 id)
{
    for (int i = 0; i < m_periodicMessages.size(); ++i)
    {
        if (m_periodicMessages[i]->getChnName() == chnname && m_periodicMessages[i]->getId() == id)
        {
            CanPeriodicMessage *m = m_periodicMessages[i];
            m_periodicMessages.removeAt(i);
            delete m;
            m_msgmodel->refresh();
            break;
        }
    }
}

void CanConfigurationWidget::penelEnable()
{
    on_enablebtn_clicked();
}

void CanConfigurationWidget::startAll()
{
    on_enablebtn_clicked();
}

void CanConfigurationWidget::hideSomeAction()
{
    ui->copyBtn->hide();
    ui->delBtn->hide();
    ui->addBtn->hide();

    m_doubleClickEnabled = false;
}

QString CanConfigurationWidget::addPeriodicMessageByScript(const QString channelName,const QString &messageName)
{
    int row = m_periodicMessages.size();
    m_msgmodel->addNewRow(m_periodicMessages.size(),m_active,false);
    //修改数据内容
    auto ret{m_periodicMessages[row]->setDataFromDbByScript(channelName,messageName)};
    m_periodicMessages[row]->setEnable(true);
    return ret;
}

void CanConfigurationWidget::panelDisbale()
{
    on_disableBtn_clicked();
}

void CanConfigurationWidget::onCanMsgModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    //qDebug() << __LINE__ << topLeft << bottomRight;
    if(topLeft!=bottomRight || !topLeft.isValid()) return;
    m_sigmodel->setActivedMsgIdx(topLeft.row());
}

void CanConfigurationWidget::onCanSigModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    //qDebug() << __LINE__ << topLeft << bottomRight;
    if(topLeft!=bottomRight || !topLeft.isValid()) return;
    m_msgmodel->refresh();
}

void CanConfigurationWidget::onUpdateMsgModel(CanPeriodicMessage* msg,bool updateSig)
{
    //qInfo()<<"chnname:"<<msg getChnName()<<msg;
    bool flag = false;
    for(int i =0;i<m_periodicMessages.size();++i)
    {
        if(m_periodicMessages[i]==msg)
        {
            flag = true;
            break;
        }
    }

    if(flag)
    {
        m_msgmodel->refresh();
        if(updateSig) m_sigmodel->setActivedMsgIdx(-1);
    }
}

void CanConfigurationWidget::setMessageFromDb()
{
    auto &canMsgDialog = AppSingleton<CanMsgDisplayDialog>::instance();
    std::tuple<bool,QString,QString,quint32> selectMsg;
    if(m_canSetChannel) selectMsg = canMsgDialog.getMessage();
    else selectMsg = canMsgDialog.getMessage(m_channel);
    if(!std::get<0>(selectMsg))
        return;

    int row = ui->msgTableView->currentIndex().row();
    if(row == m_periodicMessages.size())//创建
    {
        m_msgmodel->addNewRow(m_periodicMessages.size(),m_active,false);
    }
    //修改数据内容
    m_periodicMessages[row]->setDataFromDb(std::get<1>(selectMsg),std::get<3>(selectMsg));
}

void CanConfigurationWidget::on_msgTableView_doubleClicked(const QModelIndex &index)
{
    CanMsgColumn canMsgCol = CanMsgColumn(index.column());
    switch (canMsgCol)
    {
    case CanMsgColumn::Name:
    {
        if (!m_doubleClickEnabled)
        {
            return;
        }
        if(m_periodicMessages.count() < index.row()) return;
        setMessageFromDb();
        break;
    }
    case CanMsgColumn::Id:
    {
        if (!m_doubleClickEnabled)
        {
            return;
        }
        m_msgmodel->addNewRow(index.row(),m_active,false);
        break;
    }
    case CanMsgColumn::Add:
    {
        if(m_periodicMessages.count() <= index.row()) return;
        HexEditDialog dialog(&m_periodicMessages[index.row()]->getMessageRef(),ChannelType::CAN,m_periodicMessages[index.row()]->isFd(),this);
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
    if(!index.isValid()) return;
    QString chn=m_msgmodel->getCurChnName(index);
    if(chn.isEmpty())
        return;
    Channel c(m_channel.type,chn);
    m_sigmodel->setChannel(c);
    m_sigmodel->setActivedMsgIdx(index.row());
}

void CanConfigurationWidget::on_copyBtn_clicked()
{
    int row = ui->msgTableView->currentIndex().row();
    m_msgmodel->copyRow(row);
}

void CanConfigurationWidget::on_addBtn_clicked()
{
    m_msgmodel->addNewRow(m_periodicMessages.size(),m_active,false);
}

void CanConfigurationWidget::on_delBtn_clicked()
{
    QModelIndex idx = ui->msgTableView->currentIndex();
    if(!idx.isValid()) return;

    int r = idx.row();
    if(r<0 || r>=m_periodicMessages.size()) return;

    CanPeriodicMessage *m = m_periodicMessages[r];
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
    isEnable=true;
    m_msgmodel->refresh();
}

void CanConfigurationWidget::on_disableBtn_clicked()
{
    for(int i =0;i<m_periodicMessages.size();++i)
    {
        m_periodicMessages[i]->setEnable(false);
    }
    isEnable=false;
    m_msgmodel->refresh();
}

void CanConfigurationWidget::onContextMenuRequested(const QPoint &pos)
{
    QModelIndex index = ui->sigTableView->indexAt(pos);
    if(!index.isValid()) return;

    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    QList<GraphicWidget *> graphiclist = obj.getGraphicList();
    QList<DataWindow *> datawindowlist = obj.getDataWindowList();

    QStringList list;
    for (GraphicWidget *page : graphiclist)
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
    graphicMenu.setTitle(tr("Add to Graphic Windows"));
    dataMenu.setTitle(tr("Add to Data Windows"));
    //dataMenu.setIcon(iconData);
    //graphicMenu.setIcon(iconGraphic);
    // 添加菜单项
    QAction *action1 = graphicMenu.addAction(tr("New Graphic Window"));
    QAction *action3 = dataMenu.addAction(tr("New Data Window"));
    // 连接菜单项的信号和槽函数
    connect(action1, &QAction::triggered, this,[=](){
        QAbstractItemModel* msgModel = ui->msgTableView->model(); // 获取msg model
        QModelIndex msgindex = msgModel->index(m_sigmodel->getActivedMsgIdx(), 2);
        QString chnname = msgModel->data(msgindex).toString();

        QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
        QModelIndex index = ui->sigTableView->indexAt(pos);
        QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
        QString name = model->data(index1).toString();
        addsignalselect("",name,chnname);
    });
    graphicMenu.addSeparator();
    for(auto& str:list)
    {
        QAction *action2 = graphicMenu.addAction(str);
        connect(action2, &QAction::triggered, this,[=](){
            QAbstractItemModel* msgModel = ui->msgTableView->model(); // 获取msg model
            QModelIndex msgindex = msgModel->index(m_sigmodel->getActivedMsgIdx(), 2);
            QString chnname = msgModel->data(msgindex).toString();

            QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
            QModelIndex index = ui->sigTableView->indexAt(pos);
            QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
            QString name = model->data(index1).toString();
            addsignalselect(str,name,chnname);
        });
    }

    //==========================================================
    connect(action3, &QAction::triggered, this,[=](){
        QAbstractItemModel* msgModel = ui->msgTableView->model(); // 获取msg model
        QModelIndex msgindex = msgModel->index(m_sigmodel->getActivedMsgIdx(), 2);
        QString chnname = msgModel->data(msgindex).toString();

        QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
        QModelIndex index = ui->sigTableView->indexAt(pos);
        QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
        QString name = model->data(index1).toString();
        addsignalDataWindow("",name,chnname);
    });
    dataMenu.addSeparator();
    for(auto& str:list_2)
    {
        QAction *action4 = dataMenu.addAction(str);
        connect(action4, &QAction::triggered, this,[=](){
            QAbstractItemModel* msgModel = ui->msgTableView->model(); // 获取msg model
            QModelIndex msgindex = msgModel->index(m_sigmodel->getActivedMsgIdx(), 2);
            QString chnname = msgModel->data(msgindex).toString();

            QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
            QModelIndex index = ui->sigTableView->indexAt(pos);
            QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
            QString name = model->data(index1).toString();
            addsignalDataWindow(str,name,chnname);
        });
    }

    // 显示菜单栏
    contextMenu.exec(ui->sigTableView->viewport()->mapToGlobal(pos));
}

void CanConfigurationWidget::on_findBtn_clicked()
{
    QList<std::tuple<QString, QString, quint32> > sigInfoList;
    if(m_canSetChannel)
        sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getAllSignalInfo(DbDisplayDialog::ChannelFlag::kCanFlag);
    else
        sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getAllSignalInfo(m_channel);
    if(sigInfoList.isEmpty()) return;
    auto &[vName,sigName,id] = sigInfoList.last();

            //先选择对应信号的消息
            int msgIdx = -1;
            for(int i =0;i<m_periodicMessages.size();++i)
    {
        if(m_periodicMessages[i]->getId()==id)
        {
            msgIdx = i;
            break;
        }
    }
    if(msgIdx==-1)
    {
        AppMessageBox::information(this,tr("Find failed"),QString(tr("There is no signal for %1")).arg(sigName));
        return;
    }
    m_sigmodel->setActivedMsgIdx(msgIdx);

    //选择对应消息行
    QModelIndex modelIdx;
    modelIdx = ui->msgTableView->model()->index(msgIdx,0);
    ui->msgTableView->setCurrentIndex(modelIdx);
    ui->msgTableView->scrollTo(modelIdx);

    //选择对应信号行
    int sigIdx = m_sigmodel->getCurrentIdxBySigName(sigName);
    if(sigIdx != -1)
    {
        modelIdx = ui->sigTableView->model()->index(sigIdx,0);
        ui->sigTableView->setCurrentIndex(modelIdx);
        ui->sigTableView->scrollTo(modelIdx);
    }
}

void CanConfigurationWidget::on_addFromDbBtn_clicked()
{
    ui->msgTableView->setCurrentIndex(m_msgmodel->index(m_periodicMessages.size(),0));
    setMessageFromDb();
}
