#include "fxrconfigurationwidget.h"
#include "ui_fxrconfigurationwidget.h"
#include "hierarchicalheaderview.h"
#include "fxrperiodicmessage.h"
#include "fxrmsgmodel.h"
#include "fxrmsgdelegate.h"
#include "fxrsigmodel.h"
#include "fxrsigdelegate.h"
#include "projectobject.h"
#include "signaldisplaydialog.h"
#include "fxrmsgdisplaydialog.h"
#include "databasemanager.h"
#include "hexeditdialog.h"

#include "projectsavehelper.h"
#include "graphicwidget.h"
#include "datawindow.h"
#include "appmessagebox.h"
#include "mainwindow.h"
#include "bscore.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"
#include "configslotcountdialog.h"

#include <QTimer>
#include <QDebug>

FxrConfigurationWidget::FxrConfigurationWidget(const Channel &chn, QList<FxrPeriodicMessage *> &fxrPeriodicMsgs, bool fromEcu, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FxrConfigurationWidget)
    , m_fxrPeriodicMsgs(fxrPeriodicMsgs)
    , m_channel(chn)
    , m_fromEcu(fromEcu)
{
    ui->setupUi(this);

    ui->msgTableView->setContextMenuPolicy(Qt::ContextMenuPolicy::CustomContextMenu);
    p_menu = new QMenu(this);
    QAction* actionSet = new QAction(p_menu);
    actionSet->setText("Config Slot Count");
    connect(actionSet, &QAction::triggered, this, [this](){
        auto selIndex = ui->msgTableView->currentIndex();
        if (!selIndex.isValid() || selIndex.row() >= m_fxrPeriodicMsgs.size())
            return;
        ConfigSlotCountDialog dialog(m_fxrPeriodicMsgs[selIndex.row()]);
        if (!dialog.getSlotConfig())
        {
            QMessageBox::warning(this, tr("Warning"), tr("Failed to set user-defined Rolling Counter parameters."));
            return;
        }
    });
    p_menu->addAction(actionSet);

    QAction* actionSave = new QAction(p_menu);
    actionSave->setText("Save Slot Count");
    connect(actionSave, &QAction::triggered, this, [this](){
        auto selIndex = ui->msgTableView->currentIndex();
        if (!selIndex.isValid() || selIndex.row() >= m_fxrPeriodicMsgs.size())
            return;
        if (!m_fxrPeriodicMsgs[selIndex.row()]->saveUserRollingCounter())
        {
            QMessageBox::warning(this, tr("Warning"), tr("Failed to save user-defined Rolling Counter parameters."));
            return;
        }
    });
    p_menu->addAction(actionSave);

    QAction* actionClear = new QAction(p_menu);
    actionClear->setText("Clear Slot Count");
    connect(actionClear, &QAction::triggered, this, [this](){
        auto selIndex = ui->msgTableView->currentIndex();
        if (!selIndex.isValid() || selIndex.row() >= m_fxrPeriodicMsgs.size())
            return;
        if (!m_fxrPeriodicMsgs[selIndex.row()]->clearUserRollingCounter())
        {
            QMessageBox::warning(this, tr("Warning"), tr("Failed to clear user-defined Rolling Counter parameters."));
            return;
        }
    });
    p_menu->addAction(actionClear);

    QAction* actionSaveMsg = new QAction(p_menu);
    actionSaveMsg->setText("Save Message");
    connect(actionSaveMsg, &QAction::triggered, this, [this](){
        auto selIndex = ui->msgTableView->currentIndex();
        if (!selIndex.isValid() || selIndex.row() >= m_fxrPeriodicMsgs.size())
            return;
        if (!m_fxrPeriodicMsgs[selIndex.row()]->saveMsg())
        {
            QMessageBox::warning(this, tr("Warning"), tr("Failed to save message."));
            return;
        }
    });
    p_menu->addAction(actionSaveMsg);

    initMsgView(chn,fxrPeriodicMsgs);
    initSigView(chn,fxrPeriodicMsgs);

    connect(m_msgModel,&FxrMsgModel::dataChanged,this,&FxrConfigurationWidget::onFxrMsgModelDataChanged);
    connect(m_sigModel,&FxrSigModel::dataChanged,this,&FxrConfigurationWidget::onFxrSigModelDataChanged);
    connect(m_sigModel,&FxrMsgModel::dataChanged,[&,this](QModelIndex index1,QModelIndex index2){
        if(index1!=index2||!index1.isValid())
            return;
        auto cMsgRow=m_sigModel->getActivedMsgIdx();
        auto idIndex=m_msgModel->index(cMsgRow,1);
        if(!idIndex.isValid())
            return;
        auto chnIndex=m_msgModel->index(cMsgRow,4);
        if(!chnIndex.isValid())
            return;
        auto cSigRow=index1.row();
        auto nameIndex=m_sigModel->index(cSigRow,0);
        if(!nameIndex.isValid())
            return;
        auto valueIndex=m_sigModel->index(cSigRow,1);
        if(!valueIndex.isValid())
            return;
        PanelNeedPara para;
        para.chnName=chnIndex.data().toString();
        para.sigName=nameIndex.data().toString();
        para.msgId=idIndex.data().toString().toUInt(nullptr,16);
        para.rawvalue=valueIndex.data().toDouble();
        QVariant inValue=QVariant::fromValue(&para);
        auto &bscore=AppSingleton<BsCore>::instance();
        emit bscore.eventTrigger(BsCore::eventType::eFrame,inValue);
    });
    connect(&AppSingleton<ProjectObject>::instance(),&ProjectObject::updateFxrMsgModel,m_msgModel,&FxrMsgModel::refresh);
}

FxrConfigurationWidget::~FxrConfigurationWidget()
{
    delete ui;
}

void FxrConfigurationWidget::setActive(bool active)
{
    m_active = active;
    for(int i =0;i<m_fxrPeriodicMsgs.size();++i)
    {
        m_fxrPeriodicMsgs[i]->setActive(active);
        QThread::msleep(15);
    }
}

void FxrConfigurationWidget::panelDisbale()
{
    on_disableBtn_clicked();
}

void FxrConfigurationWidget::panelEnable()
{
    on_enablebtn_clicked();
}

void FxrConfigurationWidget::hideSomeAction()
{
    ui->copyBtn->hide();
    ui->delBtn->hide();
    ui->addBtn->hide();

    m_doubleClickEnabled = false;
}

void FxrConfigurationWidget::delesignal(QString chnName, quint32 id, QString signalName)
{
    for (int i = 0; i < m_fxrPeriodicMsgs.size(); ++i)
    {
        if (m_fxrPeriodicMsgs[i]->getChnName() == chnName && m_fxrPeriodicMsgs[i]->getId() == id)
        {
            FxrPeriodicMessage *m = m_fxrPeriodicMsgs[i];

            auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnName));
            if(isArxml)
            {
                auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnName);
                if(!AutosarArxmlHandle)
                    return;
                auto [signal,frame]=AutosarArxmlHandle->findFlexraySignalAndFrameByName(signalName.toUtf8().data());
                if(!signal)
                    return;
                if(frame->offset==m->getOffset()&&frame->repetation==m->getRepetition())
                {
                    m_fxrPeriodicMsgs.removeOne(m);
                    delete m;
                    m_msgModel->refresh();
                    break;
                }
            }
            else
            {
                //有些繁琐，不频繁调用对性能影响不大
                auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnName);
                if(!network)
                    return;

                auto [sig, frame] = network->findSignalAndFrameByName(signalName);
                if(!sig)
                    return;
                if(frame->m_baseCycle == m->getOffset() && frame->m_cycleRepetition == m->getRepetition())
                {
                    m_fxrPeriodicMsgs.removeOne(m);
                    delete m;
                    m_msgModel->refresh();
                    break;
                }
            }
        }
    }
}

void FxrConfigurationWidget::startAll()
{
    on_enablebtn_clicked();
}

void FxrConfigurationWidget::onFxrMsgModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    if(topLeft!=bottomRight || !topLeft.isValid()) return;
    m_sigModel->setActivedMsgIdx(topLeft.row());
}

void FxrConfigurationWidget::onFxrSigModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    if(topLeft!=bottomRight || !topLeft.isValid()) return;
    m_msgModel->refresh();
}

void FxrConfigurationWidget::on_msgTableView_doubleClicked(const QModelIndex &index)
{
    FxrMsgColumn fxrMsgCol = FxrMsgColumn(index.column());
    switch (fxrMsgCol)
    {
        case FxrMsgColumn::Name:
        {
            if (!m_doubleClickEnabled)
            {
                return;
            }
            if(m_fxrPeriodicMsgs.count() < index.row()) return;
            setMessageFromDb();
            break;
        }
        case FxrMsgColumn::Id:
        {
            if (!m_doubleClickEnabled)
            {
                return;
            }
            if(!m_fromEcu)
            {
                m_msgModel->addNewRow(index.row(),m_active);
            }
            break;
        }
        case FxrMsgColumn::Add:
        {
            if(m_fxrPeriodicMsgs.count() <= index.row()) return;
            FxrPeriodicMessage *fpm = m_fxrPeriodicMsgs[index.row()];
            QByteArray ba = fpm->getMessage();
            HexEditDialog dialog(&ba,ChannelType::FLEXRAY,false,this);
            connect(&dialog,&HexEditDialog::dataChanged,[&ba,fpm](){
                fpm->setMessage(ba);
            });
            dialog.exec();
            m_msgModel->refresh();
            break;
        }
        default:
        {
            break;
        }
    }
}

void FxrConfigurationWidget::initMsgView(const Channel &chn, QList<FxrPeriodicMessage*> &fxrPeriodicMsgs)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    m_msgModel = new FxrMsgModel(chn.name,fxrPeriodicMsgs,m_fromEcu,this);
    ui->msgTableView->setModel(m_msgModel);
    m_msgDelegate = new FxrMsgDelegate(fxrPeriodicMsgs,m_fromEcu,this);
    ui->msgTableView->setItemDelegate(m_msgDelegate);

    //设置列宽
    ui->msgTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->msgTableView->verticalHeader()->setDefaultSectionSize(16);
    ui->msgTableView->verticalHeader()->setMinimumWidth(24);
    ui->msgTableView->horizontalHeader()->setStretchLastSection(true);
    QVector<int> msgTableWidths = {
        111,48,47,77,78,97,57,29,29,63,53,113,29,29,29,29,29,29,29,29,29,87
    };
    for(int i =0;i<msgTableWidths.size();++i)
    {
        ui->msgTableView->setColumnWidth(i,msgTableWidths[i]);
    }
}

void FxrConfigurationWidget::initSigView(const Channel &chn, QList<FxrPeriodicMessage *> &fxrPeriodicMsgs)
{
    HierarchicalHeaderView *hvSignal = new HierarchicalHeaderView(Qt::Horizontal, ui->sigTableView);
    hvSignal->setHighlightSections(true);
    hvSignal->setSectionsClickable(true);
    ui->sigTableView->setHorizontalHeader(hvSignal);

    m_sigModel = new FxrSigModel(chn.name,fxrPeriodicMsgs,this);
    ui->sigTableView->setModel(m_sigModel);
    m_sigDelegate = new FxrSigDelegate(fxrPeriodicMsgs,this);
    ui->sigTableView->setItemDelegate(m_sigDelegate);

    ui->sigTableView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->sigTableView, &QTableView::customContextMenuRequested, this, &FxrConfigurationWidget::onContextMenuRequested);

    //设置列宽
    ui->sigTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->sigTableView->verticalHeader()->setDefaultSectionSize(16);
    ui->sigTableView->verticalHeader()->setMinimumWidth(24);
    ui->sigTableView->horizontalHeader()->setStretchLastSection(true);
    QVector<int> msgTableWidths = {
        260,120,120,240
    };
    for(int i =0;i<msgTableWidths.size();++i)
    {
        ui->sigTableView->setColumnWidth(i,msgTableWidths[i]);
    }
}

void FxrConfigurationWidget::setMessageFromDb()
{
    auto &fxrMsgDialog = AppSingleton<FxrMsgDisplayDialog>::instance();
    std::tuple<bool,QString,QString,FibexFrameKey> selectMsg;
    if(m_fromEcu) selectMsg = fxrMsgDialog.getMessage(m_channel);
    else selectMsg = fxrMsgDialog.getMessage();
    auto &[ret,chnName,msgName,key] = selectMsg;
    if(!ret) return;

    int row = ui->msgTableView->currentIndex().row();
    if(row == m_fxrPeriodicMsgs.size())//创建
    {
        m_msgModel->addNewRow(m_fxrPeriodicMsgs.size(),m_active);
    }
    //修改数据内容
    m_fxrPeriodicMsgs[row]->setDataFromDb(chnName,key);
}


void FxrConfigurationWidget::on_msgTableView_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;
    auto str=m_msgModel->getMsgChnName(index);
    if(str.isEmpty())
        return;
    m_sigModel->setChnName(str);
    m_sigModel->setActivedMsgIdx(index.row());
}

void FxrConfigurationWidget::onContextMenuRequested(const QPoint &pos)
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
        QModelIndex msgindex = msgModel->index(m_sigModel->getActivedMsgIdx(), 4);
        QString chnname = msgModel->data(msgindex).toString();
        QString fname=qobject_cast<FxrMsgModel*>(msgModel)->getCurMsgName(msgindex);

        QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
        QModelIndex index = ui->sigTableView->indexAt(pos);
        QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
        QString name = model->data(index1).toString();
        AppSingleton<ProjectSaveHelper>::instance().addSignalToGraphic(this,"",fname,name,chnname);
    });
    graphicMenu.addSeparator();
    for(auto& str:list)
    {
       QAction *action2 = graphicMenu.addAction(str);
       connect(action2, &QAction::triggered, this,[=](){
           QAbstractItemModel* msgModel = ui->msgTableView->model(); // 获取msg model
           QModelIndex msgindex = msgModel->index(m_sigModel->getActivedMsgIdx(), 4);
           QString chnname = msgModel->data(msgindex).toString();
           QString fname=qobject_cast<FxrMsgModel*>(msgModel)->getCurMsgName(msgindex);

           QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
           QModelIndex index = ui->sigTableView->indexAt(pos);
           QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
           QString name = model->data(index1).toString();
           AppSingleton<ProjectSaveHelper>::instance().addSignalToGraphic(this,str,fname,name,chnname);
       });
    }
//==========================================================
    connect(action3, &QAction::triggered, this,[=](){
        QAbstractItemModel* msgModel = ui->msgTableView->model(); // 获取msg model
        QModelIndex msgindex = msgModel->index(m_sigModel->getActivedMsgIdx(), 4);
        QString chnname = msgModel->data(msgindex).toString();
        QString fname=qobject_cast<FxrMsgModel*>(msgModel)->getCurMsgName(msgindex);

        QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
        QModelIndex index = ui->sigTableView->indexAt(pos);
        QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
        QString name = model->data(index1).toString();
        AppSingleton<ProjectSaveHelper>::instance().addSignalToDataWin(this,"",fname,name,chnname);
    });
    dataMenu.addSeparator();
    for(auto& str:list_2)
    {
        QAction *action4 = dataMenu.addAction(str);
        connect(action4, &QAction::triggered, this,[=](){
            QAbstractItemModel* msgModel = ui->msgTableView->model(); // 获取msg model
            QModelIndex msgindex = msgModel->index(m_sigModel->getActivedMsgIdx(), 4);
            QString chnname = msgModel->data(msgindex).toString();
            QString fname=qobject_cast<FxrMsgModel*>(msgModel)->getCurMsgName(msgindex);

            QAbstractItemModel* model = ui->sigTableView->model();  // 获取 QTableView 的模型
            QModelIndex index = ui->sigTableView->indexAt(pos);
            QModelIndex index1 = model->index(index.row(), 0);  // 假设列索引为 0
            QString name = model->data(index1).toString();
            AppSingleton<ProjectSaveHelper>::instance().addSignalToDataWin(this,str,fname,name,chnname);
        });
    }

    // 显示菜单栏
    contextMenu.exec(ui->sigTableView->viewport()->mapToGlobal(pos));
}

void FxrConfigurationWidget::on_copyBtn_clicked()
{
    const int row = ui->msgTableView->currentIndex().row();
    m_msgModel->copyRow(row);
}

void FxrConfigurationWidget::on_addBtn_clicked()
{
    m_msgModel->addNewRow(m_fxrPeriodicMsgs.size(),m_active);
}

void FxrConfigurationWidget::on_delBtn_clicked()
{
    QModelIndex idx = ui->msgTableView->currentIndex();
    if(!idx.isValid()) return;

    const int r = idx.row();
    if(r<0 || r>=m_fxrPeriodicMsgs.size()) return;

    FxrPeriodicMessage *lpm = m_fxrPeriodicMsgs[r];
    m_fxrPeriodicMsgs.removeOne(lpm);
    delete lpm;
    m_msgModel->refresh();
}

void FxrConfigurationWidget::on_enablebtn_clicked()
{
    for(int i=0;i<m_fxrPeriodicMsgs.size();++i)
    {
        m_fxrPeriodicMsgs[i]->setEnable(true);
        QThread::msleep(15);
    }
    m_msgModel->refresh();
}

void FxrConfigurationWidget::on_disableBtn_clicked()
{
    for(int i=0;i<m_fxrPeriodicMsgs.size();++i)
    {
        m_fxrPeriodicMsgs[i]->setEnable(false);
    }
    m_msgModel->refresh();
}

void FxrConfigurationWidget::on_findBtn_clicked()
{
    QList<std::tuple<QString, QString, quint32> > sigInfoList;
    if(m_fromEcu)
        sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getAllSignalInfo(m_channel);
    else
        sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getAllSignalInfo(DbDisplayDialog::ChannelFlag::kFxrFlag);

    if(sigInfoList.isEmpty()) return;
    auto &[vName,sigName,id] = sigInfoList.last();

    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(vName);
    auto frm = network->findSignalAndFrameByName(sigName);

    //先选择对应信号的消息
    int msgIdx = -1;
    for(int i =0;i<m_fxrPeriodicMsgs.size();++i)
    {
        if(m_fxrPeriodicMsgs[i]->getId()==frm.second->m_slotId
                && m_fxrPeriodicMsgs[i]->getOffset() == frm.second->m_baseCycle
                && m_fxrPeriodicMsgs[i]->getRepetition() == frm.second->m_cycleRepetition)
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

void FxrConfigurationWidget::addMessage(const QString chnName, FibexFrameKey key)
{
    m_msgModel->addNewRow(m_fxrPeriodicMsgs.size(),m_active);
    //修改数据内容
    m_fxrPeriodicMsgs.last()->setDataFromDb(chnName,key);
}

void FxrConfigurationWidget::on_addFromDbBtn_clicked()
{
    ui->msgTableView->setCurrentIndex(m_msgModel->index(m_fxrPeriodicMsgs.size(),0));
    setMessageFromDb();
}

void FxrConfigurationWidget::on_msgTableView_customContextMenuRequested(const QPoint &pos)
{
    auto selIndex = ui->msgTableView->indexAt(pos);
    if (!selIndex.isValid())
        return;
    qDebug() << selIndex.column();
    auto aa = selIndex.siblingAtColumn(11).data().toString();
    if (aa == "Time Triggered")
    {
        p_menu->exec(QCursor::pos());
    }

}
