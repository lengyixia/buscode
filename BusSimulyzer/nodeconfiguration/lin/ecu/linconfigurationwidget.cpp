#include "linconfigurationwidget.h"
#include "ui_linconfigurationwidget.h"
#include "hierarchicalheaderview.h"
#include "linperiodicmessage.h"
#include "linmsgmodel.h"
#include "linmsgdelegate.h"
#include "linsigmodel.h"
#include "linsigdelegate.h"
#include "projectobject.h"
#include "devicelinkmanager.h"
#include "SDev_LIN.h"
#include "projectsavehelper.h"
#include "graphicwidget.h"
#include "datawindow.h"
#include "appmessagebox.h"
#include "signaldisplaydialog.h"
#include "linmsgdisplaydialog.h"
#include "hexeditdialog.h"
#include "signaldisplaydialog.h"
#include "mainwindow.h"
#include "bscore.h"

LinConfigurationWidget::LinConfigurationWidget(const Channel &chn, QList<LinPeriodicMessage *> &linPeriodicMsgs,bool isMaster, bool isCustom, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LinConfigurationWidget)
    , m_linPeriodicMsgs(linPeriodicMsgs)
    , m_channel(chn)
    , m_isMaster(isMaster)
    , m_isCustom(isCustom)
    , m_active(true)
{
    ui->setupUi(this);
    initMsgView(chn,linPeriodicMsgs);
    initSigView(chn,linPeriodicMsgs);

    connect(m_msgModel,&LinMsgModel::dataChanged,this,&LinConfigurationWidget::onLinMsgModelDataChanged);
    connect(m_sigModel,&LinMsgModel::dataChanged,this,&LinConfigurationWidget::onLinSigModelDataChanged);

    connect(m_sigModel,&LinMsgModel::dataChanged,[this](QModelIndex index1,QModelIndex index2){
        if(index1!=index2||!index1.isValid())
            return;
        auto cMsgRow=m_sigModel->getActivedMsgIdx();
        auto idIndex=m_msgModel->index(cMsgRow,1);
        if(!idIndex.isValid())
            return;
        auto chnIndex=m_msgModel->index(cMsgRow,2);
        if(!chnIndex.isValid())
            return;
        auto cSigRow=index1.row();
        auto nameIndex=m_sigModel->index(cSigRow,0);
        if(!nameIndex.isValid())
            return;
        auto valueIndex=m_sigModel->index(cSigRow,2);
        if(!valueIndex.isValid())
            return;
        quint8 linId=idIndex.data().toUInt();
        QString chnName=chnIndex.data().toString();
        QString sigName=nameIndex.data().toString();
        double phyValue=valueIndex.data().toDouble();
        QMap<QString,QVariant> para;
        para.insert("msgId",linId);
        para.insert("chnName",chnName);
        para.insert("sigName",sigName);
        para.insert("phyValue",phyValue);
        auto &bscore=AppSingleton<BsCore>::instance();
        QVariant paraVariant=QVariant::fromValue(para);
        emit bscore.eventTrigger(BsCore::eventType::eFrame,paraVariant);
    });
    connect(&AppSingleton<ProjectObject>::instance(),QOverload<LinPeriodicMessage*,bool>::of(&ProjectObject::updateMsgModel),this,&LinConfigurationWidget::onUpdateMsgModel);

    if(!isCustom)
    {
        ui->copyBtn->setVisible(false);
        ui->addBtn->setVisible(false);
        ui->delBtn->setVisible(false);
    }
    if(!isMaster)
    {
        ui->msgTableView->hideColumn(static_cast<int>(LinMsgColumn::Delay));
        ui->msgTableView->hideColumn(static_cast<int>(LinMsgColumn::Times));
    }
}

LinConfigurationWidget::~LinConfigurationWidget()
{
    /// @date: 2024.03.08 change by jyq
    /// @brief:删除lin界面时，lin消息停止发送
    for(int i=0;i<m_linPeriodicMsgs.size();++i)
    {
        m_linPeriodicMsgs[i]->setEnable(false);
    }
    delete ui;
}

void LinConfigurationWidget::startAll()
{
    on_enablebtn_clicked();
}

void LinConfigurationWidget::setActive(bool active)
{
    if((this->windowTitle() != "Schedule Table")&&!m_isMaster)
    {
        m_active = active;
        QString realName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_channel.name);
        if(realName.isEmpty()) return;
        if(!active)
        {
            for(int i=0;i < m_linPeriodicMsgs.size();++i)
            {
                int ret = SDev_ClearLinSlaveData(realName.toLatin1().data(),m_linPeriodicMsgs[i]->getId());
            }
        }
        else
        {
            for(int i=0;i < m_linPeriodicMsgs.size();++i)
            {
                int ret = 0;
                ret = SDev_SetLinSlaveData(realName.toLatin1().data(),
                                        m_linPeriodicMsgs[i]->getId(),
                                        (c_uint8_t *)m_linPeriodicMsgs[i]->getMessage().data(),
                                        m_linPeriodicMsgs[i]->getMessageLen(),1);
                ret = SDev_EnableLinSlaveData(realName.toLatin1().data(),
                                           m_linPeriodicMsgs[i]->getId(),
                                           1);
            }
        }
    }
}

QString LinConfigurationWidget::addPeriodicMessageByScript(const QString channelName, const QString &messageName)
{
    int row = m_linPeriodicMsgs.size();
    m_msgModel->addNewRow(m_linPeriodicMsgs.size(),m_active);
    //修改数据内容
    return m_linPeriodicMsgs[row]->setDataFromDbByScript(channelName,messageName);
}

void LinConfigurationWidget::onLinMsgModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    if(topLeft!=bottomRight || !topLeft.isValid()) return;
    m_sigModel->setActivedMsgIdx(topLeft.row());
}

void LinConfigurationWidget::onLinSigModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    if(topLeft!=bottomRight || !topLeft.isValid()) return;
    m_msgModel->refresh();
}

void LinConfigurationWidget::onUpdateMsgModel(LinPeriodicMessage *msg, bool updateSig)
{
    bool flag = false;
    for(int i =0;i<m_linPeriodicMsgs.size();++i)
    {
        if(m_linPeriodicMsgs[i]==msg)
        {
            flag = true;
            break;
        }
    }

    if(flag)
    {
        m_msgModel->refresh();
        if(updateSig) m_sigModel->setActivedMsgIdx(-1);
    }
}

void LinConfigurationWidget::initMsgView(const Channel &chn, QList<LinPeriodicMessage *> &linPeriodicMsgs)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    m_msgModel = new LinMsgModel(chn.name,linPeriodicMsgs,m_isMaster,this);
    ui->msgTableView->setModel(m_msgModel);
    m_msgDelegate = new LinMsgDelegate(linPeriodicMsgs,m_isMaster,m_isCustom,this);
    ui->msgTableView->setItemDelegate(m_msgDelegate);

    //设置列宽
    //    ui->msgTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->msgTableView->verticalHeader()->setDefaultSectionSize(16);
    ui->msgTableView->verticalHeader()->setMinimumSectionSize(16);
    ui->msgTableView->verticalHeader()->setMinimumWidth(25);

    ui->msgTableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->msgTableView->horizontalHeader()->setStretchLastSection(true);

    QVector<int> msgTableWidths = {
        111,69,79,63,53,61,61
    };

    const int num = static_cast<int>(LinMsgColumn::Comment);
    for(int i=0;i<num;++i)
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

void LinConfigurationWidget::initSigView(const Channel &chn, QList<LinPeriodicMessage *> &linPeriodicMsgs)
{
    HierarchicalHeaderView *hvSignal = new HierarchicalHeaderView(Qt::Horizontal, ui->sigTableView);
    hvSignal->setHighlightSections(true);
    hvSignal->setSectionsClickable(true);
    ui->sigTableView->setHorizontalHeader(hvSignal);

    m_sigModel = new LinSigModel(chn.name,linPeriodicMsgs,this);
    ui->sigTableView->setModel(m_sigModel);
    m_sigDelegate = new LinSigDelegate(linPeriodicMsgs,this);
    ui->sigTableView->setItemDelegate(m_sigDelegate);
    ui->sigTableView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->sigTableView, &QTableView::customContextMenuRequested, this, &LinConfigurationWidget::onContextMenuRequested);

    ui->sigTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->sigTableView->verticalHeader()->setDefaultSectionSize(16);
    ui->sigTableView->verticalHeader()->setMinimumSectionSize(16);
    ui->sigTableView->verticalHeader()->setMinimumWidth(25);

    ui->sigTableView->horizontalHeader()->setMinimumSectionSize(24);
    ui->sigTableView->horizontalHeader()->setStretchLastSection(true);
    QVector<int> sigTableWidths = {
        200,150,150,150,50
    };

    for(int i =0;i<sigTableWidths.size();++i)
    {
        ui->sigTableView->setColumnWidth(i,sigTableWidths[i]);
    }
}

void LinConfigurationWidget::addsignalselect(const QString &winName, const QString &signalName,const QString &chnname)
{
    //    QString chnname = m_channel.name;
    SigInfo sigInfo;
    sigInfo.m_sigName=signalName;
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    if(winName == ""){
        obj.getMainwindow()->quickCreateGraphic();
        QList<GraphicWidget *> graphiclist = obj.getGraphicList();

        GraphicWidget *latestPage = graphiclist.last();
        latestPage->addSignal(chnname,sigInfo);
        latestPage->show();

    }else {
        QList<GraphicWidget *> graphiclist = obj.getGraphicList();
        for (GraphicWidget *page : graphiclist)
        {
            if (page->windowTitle() == winName)
            {
                if(!page->addSignal(chnname,sigInfo))
                {
                    AppMessageBox::information(this,tr("Tip"),tr("There are added signals that have been ignored."));
                }
                break;
            }
        }
    }
}

void LinConfigurationWidget::addsignalDataWindow(const QString &winName, const QString &signalName,const QString &chnname)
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

void LinConfigurationWidget::setMessageFromDb()
{
    auto &linMsgDialog = AppSingleton<LinMsgDisplayDialog>::instance();
    std::tuple<bool,QString,QString,quint8> selectMsg;
    if(m_isMaster) selectMsg = linMsgDialog.getMessage();
    else selectMsg = linMsgDialog.getMessage(m_channel);
    auto &[ret,chnName,msgName,id] = selectMsg;
            if(!ret) return;

            int row = ui->msgTableView->currentIndex().row();
            if(row == m_linPeriodicMsgs.size())//创建
    {
        m_msgModel->addNewRow(m_linPeriodicMsgs.size(),m_active);
    }
    //修改数据内容
    m_linPeriodicMsgs[row]->setDataFromDb(chnName,id);
}

void LinConfigurationWidget::on_msgTableView_doubleClicked(const QModelIndex &index)
{
    switch (LinMsgColumn(index.column()))
    {
    case LinMsgColumn::Name:
    {
        if(m_linPeriodicMsgs.count() < index.row()) return;
        setMessageFromDb();
        break;
    }
    case LinMsgColumn::Id:
    {
        if(!m_isMaster && !m_isCustom) return;
        m_msgModel->addNewRow(index.row(),m_active);
        break;
    }
    case LinMsgColumn::Add:
    {
        if(m_linPeriodicMsgs.count() <= index.row()) return;
        HexEditDialog dialog(&m_linPeriodicMsgs[index.row()]->getMessageRef(),ChannelType::LIN,false, this);
        dialog.exec();
        break;
    }
    default:
    {
        break;
    }
    }
}

void LinConfigurationWidget::on_copyBtn_clicked()
{
    const int row = ui->msgTableView->currentIndex().row();
    m_msgModel->copyRow(row);
}

void LinConfigurationWidget::on_addBtn_clicked()
{
    m_msgModel->addNewRow(m_linPeriodicMsgs.size(),m_active);
}

void LinConfigurationWidget::on_delBtn_clicked()
{
    QModelIndex idx = ui->msgTableView->currentIndex();
    if(!idx.isValid()) return;

    const int r = idx.row();
    if(r<0 || r>=m_linPeriodicMsgs.size()) return;

    LinPeriodicMessage *lpm = m_linPeriodicMsgs[r];
    m_linPeriodicMsgs.removeOne(lpm);
    delete lpm;
    m_msgModel->refresh();
}

void LinConfigurationWidget::on_enablebtn_clicked()
{
    setActive(true);
    for(int i=0;i<m_linPeriodicMsgs.size();++i)
    {
        m_linPeriodicMsgs[i]->setEnable(true);
    }
    m_msgModel->refresh();
}

void LinConfigurationWidget::on_disableBtn_clicked()
{
    setActive(false);
    for(int i=0;i<m_linPeriodicMsgs.size();++i)
    {
        m_linPeriodicMsgs[i]->setEnable(false);
    }
    m_msgModel->refresh();
}

void LinConfigurationWidget::on_msgTableView_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;
    auto str=m_msgModel->getCurChnName(index);

    if(str.isEmpty())
        return;
    m_sigModel->setChnName(str);
    m_sigModel->setActivedMsgIdx(index.row());
}

void LinConfigurationWidget::onContextMenuRequested(const QPoint &pos)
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
    graphicMenu.setTitle("Add to Graphic Windows");
    dataMenu.setTitle("Add to Data Windows");
    //dataMenu.setIcon(iconData);
    //graphicMenu.setIcon(iconGraphic);
    // 添加菜单项
    QAction *action1 = graphicMenu.addAction("New Graphic Window");
    QAction *action3 = dataMenu.addAction("New Data Window");
    // 连接菜单项的信号和槽函数
    connect(action1, &QAction::triggered, this,[=](){
        QAbstractItemModel* msgModel = ui->msgTableView->model(); // 获取msg model
        QModelIndex msgindex = msgModel->index(m_sigModel->getActivedMsgIdx(), 2);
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
            QModelIndex msgindex = msgModel->index(m_sigModel->getActivedMsgIdx(), 2);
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
        QModelIndex msgindex = msgModel->index(m_sigModel->getActivedMsgIdx(), 2);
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
            QModelIndex msgindex = msgModel->index(m_sigModel->getActivedMsgIdx(), 2);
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

void LinConfigurationWidget::on_findBtn_clicked()
{
    QList<std::tuple<QString, QString, quint32> > sigInfoList;
    if(m_isMaster)
        sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getAllSignalInfo(m_channel);
    else
        sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getAllSignalInfo(DbDisplayDialog::ChannelFlag::kLinFlag);

    if(sigInfoList.isEmpty()) return;
    auto &[vName,sigName,id] = sigInfoList.last();
            //先选择对应信号的消息
            int msgIdx = -1;
            for(int i =0;i<m_linPeriodicMsgs.size();++i)
    {
        if(m_linPeriodicMsgs[i]->getId()==id)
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
    m_sigModel->setActivedMsgIdx(msgIdx);

    //选择对应消息行
    QModelIndex modelIdx;
    modelIdx = ui->msgTableView->model()->index(msgIdx,0);
    ui->msgTableView->setCurrentIndex(modelIdx);
    ui->msgTableView->scrollTo(modelIdx);

    //选择对应信号行
    int sigIdx = m_sigModel->getCurrentIdxBySigName(sigName);
    if(sigIdx != -1)
    {
        modelIdx = ui->sigTableView->model()->index(sigIdx,0);
        ui->sigTableView->setCurrentIndex(modelIdx);
        ui->sigTableView->scrollTo(modelIdx);
    }
}

void LinConfigurationWidget::on_addFromDbBtn_clicked()
{
    ui->msgTableView->setCurrentIndex(m_msgModel->index(m_linPeriodicMsgs.size(),0));
    setMessageFromDb();
}
