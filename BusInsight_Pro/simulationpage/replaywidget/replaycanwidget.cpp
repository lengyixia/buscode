#include "replaycanwidget.h"
#include "ui_replaycanwidget.h"
#include "periodicmsgreceiver.h"
#include "projectobject.h"

#include "wizbus_basic.h"
#include "appmessagebox.h"
#include "databasemanager.h"
#include "nodedisplaydialog.h"
#include "lasaLog.h"
#include <QDebug>
#include <QComboBox>
#include <QStandardItemModel>
#include <QFileDialog>
#include <QTimer>
#include <QMessageBox>

static QString lastPath = "./";
extern bool isChinese;

ReplayCanWidget::ReplayCanWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ReplayCanWidget)
{
    ui->setupUi(this);
    ui->replayTabWidget->setStyleSheet("QTabWidget::pane{border: 0px;};");
//    m_parseThread=new ReplayParseThread(dataQueue, mutex, m_replayInfo, this);
//    qDebug()<<"ReplayCanWidget::ReplayCanWidget";
//    //connect(m_parseThread, &ReplayParseThread::vnameListUpdated, this, &ReplayCanWidget::handleVnameListUpdate);
//    connect(m_parseThread, &ReplayParseThread::vnameListUpdated, [&](const QStringList & vnameList){qDebug()<<"lala11"<<vnameList;});
}

ReplayCanWidget::~ReplayCanWidget()
{
    delete ui;
}

/// @date: 2024.03.12 change by whm
/// @brief:这个类包含了太多控件，如果直接在构造函数中执行下面的操作
/// 会导致调用setStyle函数时需要多花费大概300ms的时间
/// 创建该类时先使用createWorkWidnow，在调用init
void ReplayCanWidget::init()
{
    if(!m_isInit)
    {
        initCanTableWidget();
        initFxrTableWidget();
        initLinTableWidget();
        initFilterTableView();
        setBtnsEnable(true,false,false);
    }
    m_isInit = true;
}

void ReplayCanWidget::initTableWidget(QTableWidget *w, int row, const QString &prefix,QList<ChnFilterPair> &edList)
{
    w->setColumnWidth(0,200);
    w->setColumnWidth(1,200);

    w->setRowCount(row);
    w->verticalHeader()->setVisible(false);

    QLineEdit *sourceItem = new QLineEdit(QString("%1").arg(prefix));
    w->setCellWidget(0,0,sourceItem);
    sourceItem->setAlignment(Qt::AlignCenter);
    sourceItem->setReadOnly(true);

    QComboBox *targetCmb = new QComboBox(this);
    w->setCellWidget(0,1,targetCmb);
    edList.push_back(qMakePair(sourceItem,targetCmb));
}

void ReplayCanWidget::addTableWidgetItem(QTableWidget *w, const QString &prefix, QList<ChnFilterPair> &edList, int num, const QString &cobPre)
{
    w->insertRow(w->rowCount());
    int currentRowCount=w->rowCount()-1;

    QLineEdit *sourceItem = new QLineEdit(QString("%1-").arg(prefix));
    w->setCellWidget(currentRowCount,0,sourceItem);
    sourceItem->setAlignment(Qt::AlignCenter);

    PrefixIntValidator *validator = new PrefixIntValidator(prefix + "-", this);
    sourceItem->setValidator(validator);


    connect(sourceItem, &QLineEdit::textEdited, this, [=](const QString &text) {
            QString currentText = sourceItem->text();
            if (!currentText.startsWith(prefix + "-"))
            {
                sourceItem->setText(QString("%1-%2").arg(prefix).arg(text));
                sourceItem->setCursorPosition(sourceItem->text().length());
            }
            else
            {
                QString numberPart = currentText.mid(prefix.length() + 1);
                if (numberPart.isEmpty()) return;
                bool ok;
                numberPart.toInt(&ok);
                if (!ok)
                {
                    QMessageBox::warning(this, tr("Input Error"), tr("Please enter a valid number!"));
                    sourceItem->setText(QString("%1-").arg(prefix));
                    sourceItem->setCursorPosition(sourceItem->text().length());
                }

            }
        });
    // 连接信号与槽，当失去焦点时检查输入值
        connect(sourceItem, &QLineEdit::editingFinished, this, [this, sourceItem, &edList, prefix, cobPre](){
            checkAndWarn(sourceItem, &edList, prefix, cobPre);
        });

    QComboBox *targetCmb = new QComboBox(this);
    w->setCellWidget(currentRowCount, 1, targetCmb);
    targetCmb->addItem("ignore");
    for(int i=1;i<=num;i++)
    {
      targetCmb->addItem(QString("%1-%2").arg(cobPre).arg(i));
    }
    edList.push_back(qMakePair(sourceItem,targetCmb));
}

void ReplayCanWidget::checkAndWarn(QLineEdit *lineEdit, QList<ChnFilterPair> *edList, const QString &prefix, const QString &cobPre)
{
    bool ok;
    int value = lineEdit->text().mid(prefix.length() + 1).toInt(&ok); // +1 to skip the dash
    if (ok && value > 0)
    {
        // 检查输入值是否唯一
        for (const auto &pair : *edList)
        {
            if (pair.first->text() == lineEdit->text() && pair.first != lineEdit)
            {
                // 如果值不唯一，显示警告并清空输入
                QMessageBox::warning(this, "Input Error", "This number is already in use, please enter a different number.");
                lineEdit->setText(QString("%1-").arg(prefix));
                lineEdit->setCursorPosition(lineEdit->text().length());
                return;
            }
        }
    }
}

void ReplayCanWidget::initCanTableWidget()
{
    initTableWidget(ui->canTableWidget,1,"default",CanChnFilter);
    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&ReplayCanWidget::onCanNumChange);
    int canNum = obj.getChannelNum(Channel::CanChannel);

    onCanNumChange(canNum);
}

void ReplayCanWidget::initLinTableWidget()
{
    initTableWidget(ui->linTableWidget,1,"default",LinChnFilter);
    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::linNumChange,this,&ReplayCanWidget::onLinNumChange);
    int linNum = obj.getChannelNum(Channel::LinChannel);

    onLinNumChange(linNum);
}

void ReplayCanWidget::initFxrTableWidget()
{
    initTableWidget(ui->fxrTableWidget,1,"default",FrChnFilter);
    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::fxrNumChange,this,&ReplayCanWidget::onFxrNumChange);
    int fxrNum = obj.getChannelNum(Channel::FxrChannel);

    onFxrNumChange(fxrNum);
}

//void ReplayCanWidget::initMappingTableWidget()
//{
//    ui->tableWidget->setColumnWidth(0,150);
//    ui->tableWidget->setColumnWidth(1,150);

//    ui->tableWidget->setRowCount(InterfacePage::m_canMaxNum);
//    ui->tableWidget->verticalHeader()->setVisible(false);

//    for(int i =0;i<ui->tableWidget->rowCount();++i)
//    {
//        QTableWidgetItem *sourceItem = new QTableWidgetItem(QString("CAN-%1").arg(i+1));
//        sourceItem->setTextAlignment(Qt::AlignCenter);
//        sourceItem->setFlags(Qt::ItemIsEnabled);
//        ui->tableWidget->setItem(i,0,sourceItem);

//        QComboBox *targetCmb = new QComboBox(this);
//        ui->tableWidget->setCellWidget(i,1,targetCmb);
//        m_comboBoxList.push_back(targetCmb);
//    }

//    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
//    connect(&obj,&ProjectObject::canNumChange,this,&ReplayCanWidget::setAllComboBox);
//    int cannum = obj.getChannelNum(Channel::CanChannel);
//    setAllComboBox(cannum);
//}

void ReplayCanWidget::initFilterTableView()
{
    m_filterModel = new QStandardItemModel(0,2,this);
    m_filterModel->setHeaderData(0,Qt::Horizontal,tr("Name"));
    m_filterModel->setHeaderData(1,Qt::Horizontal,tr("ID"));
    ui->tblViewFilterList->setModel(m_filterModel);
}

void ReplayCanWidget::setBtnsEnable(bool startEn, bool pauseEn, bool stopEn)
{
    ui->startBtn->setEnabled(startEn);
    ui->pauseBtn->setEnabled(pauseEn);
    ui->stopBtn->setEnabled(stopEn);
}

void ReplayCanWidget::fillReplayInfo()
{
    //除了filterIdSet动态在修改，其他值需要重新获取
    m_replayInfo.filePath = ui->lineEdit->text();
    m_replayInfo.isOnline = ui->rbOnline->isChecked();
    m_replayInfo.cycles = ui->spinBoxReplayCycles->value();
    m_replayInfo.speed = ui->sliderMultiple->value();
    m_replayInfo.dir = ui->rbReplayTxEnable->isChecked() ? 1 :
                       ui->rbReplayRxEnable->isChecked() ? 2 : 3;
    m_replayInfo.isInclude = ui->rbIncludeReplay->isChecked();

//    //先清空，防止上一次的映射残留
//    m_replayInfo.channelMap.clear();
    m_replayInfo.canCahnSelect.userMap.clear();
    m_replayInfo.canCahnSelect.defhn.clear();
    m_replayInfo.linCahnSelect.userMap.clear();
    m_replayInfo.linCahnSelect.defhn.clear();
    m_replayInfo.frCahnSelect.userMap.clear();
    m_replayInfo.frCahnSelect.defhn.clear();

    /// @date: 2024.01.24 change by whm
    /// @brief:离线模式直接回放，在线模式才需要考虑用户输入的映射
    if(!m_replayInfo.isOnline) return;

    //CAN
    for(auto & canchn:CanChnFilter)
    {
        if(canchn.first->text()=="default")
           m_replayInfo.canCahnSelect.defhn= canchn.second->currentText();
        else
        {
         if(canchn.first->text()=="CAN-")
             continue;
         m_replayInfo.canCahnSelect.userMap[canchn.first->text()]=canchn.second->currentText();
        }
    }
    sabug<<"m_replayInfo.canCahnSelect.defhn:"<<m_replayInfo.canCahnSelect.defhn;
    sabug<<"m_replayInfo.canCahnSelect.userMap:"<<m_replayInfo.canCahnSelect.userMap;
    //LIN
    for(auto & linchn:LinChnFilter)
    {
        if(linchn.first->text()=="default")
           m_replayInfo.linCahnSelect.defhn= linchn.second->currentText();
        else
        {
         if(linchn.first->text()=="LIN-")
             continue;
         m_replayInfo.linCahnSelect.userMap[linchn.first->text()]=linchn.second->currentText();
        }
    }
    //FR
    for(auto & frchn:FrChnFilter)
    {
        if(frchn.first->text()=="default")
            m_replayInfo.frCahnSelect.defhn= frchn.second->currentText();
        else
        {
            if(frchn.first->text()=="FlexRay-")
                continue;
            m_replayInfo.frCahnSelect.userMap[frchn.first->text()]=frchn.second->currentText();
        }
    }
}

void ReplayCanWidget::resetMappingCb(QList<ChnFilterPair> &cbList, int num, const QString &prefix)
{
    for(auto &row : cbList)
    {
        auto&& cmb=row.second;
        const QString curText = cmb->currentText();
        cmb->clear();

        cmb->addItem("ignore");
        for(int i =1;i<=num;++i)
        {
            cmb->addItem(QString("%1-%2").arg(prefix).arg(i));
        }
        cmb->setCurrentText(curText);
    }
}

bool ReplayCanWidget::msgHasAddedAlready(quint32 id)
{
    return m_replayInfo.filterIdSet.contains(id);
}

void ReplayCanWidget::addMsgToFilterTableModel(const QString &name, const QString &id)
{
    QList<QStandardItem *> standardItem;

    QStandardItem *nameitem = new QStandardItem(name);
    QStandardItem *iditem = new QStandardItem(id);

    nameitem->setTextAlignment(Qt::AlignCenter);
    nameitem->setEditable(false);
    iditem->setTextAlignment(Qt::AlignCenter);
    iditem->setEditable(false);

    //standardItem.append(index);
    standardItem.append(nameitem);
    standardItem.append(iditem);

    // 4. insert to model
    m_filterModel->insertRow(m_filterModel->rowCount(), standardItem);
}

void ReplayCanWidget::onReplayOver(bool isPause)
{
    qDebug() << "回放结束";
    QString pause = isChinese? "暂停" : "pause";
    if(!isPause)
    {
        ui->pauseBtn->setText(pause);
        setBtnsEnable(true,false,false);
    }
}

/// @date: 2024.04.03 change by whm
/// @brief:目前只有离线数据才会进入该槽
/// 待到DataBaseManager改为线程安全的类后，将在回放线程中直接处理
void ReplayCanWidget::onLogDataReadyRead(const std::vector<std::shared_ptr<BusDataFrame> > &dataframes)
{
    /// @date: 2024.08.07 change by mahg
    /// @brief:在需要时解析信号
//    for(const auto &frame : dataframes)
//    {
//        frame->fillDbInfo();
//    }
    emit pMsgReciever->readyRead(dataframes);
}

void ReplayCanWidget::onCanNumChange(int canNum)
{
    resetMappingCb(CanChnFilter,canNum,"CAN");
}

void ReplayCanWidget::onLinNumChange(int linNum)
{
    resetMappingCb(LinChnFilter,linNum,"LIN");
}

void ReplayCanWidget::onFxrNumChange(int fxrNum)
{
    resetMappingCb(FrChnFilter,fxrNum,"FlexRay");
}

void ReplayCanWidget::on_pbLoadReplayFile_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
                this,
                tr("Open Log file"),
                lastPath,
                tr("Log Files (*.blf *.asc *.bin)"));
    if(fileName.isEmpty()) return;
    lastPath = QFileInfo(fileName).path();
    ui->lineEdit->setText(fileName);
}

void ReplayCanWidget::on_startBtn_clicked()
{
    qDebug()<<"on_startBtn_clicked";
    fillReplayInfo();
    m_isOnline = m_replayInfo.isOnline;

    //启动发送线程
    if(!m_sendThread)
    {
        m_sendThread = new ReplaySendThread(m_replayInfo,this);
//        connect(m_sendThread, &ReplaySendThread::vnameListUpdated1, this, &ReplayCanWidget::handleVnameListUpdate);
        connect(m_sendThread,&ReplaySendThread::replayOver,this,&ReplayCanWidget::onReplayOver,Qt::QueuedConnection);
        connect(m_sendThread,&ReplaySendThread::logDataReadyRead,this,&ReplayCanWidget::onLogDataReadyRead,Qt::QueuedConnection);

    }
    m_sendThread->resetReplayInfo(m_replayInfo);
    m_sendThread->startSend();
    setBtnsEnable(false,true,true);
}

void ReplayCanWidget::on_pauseBtn_clicked()
{
    if(m_sendThread->isRunning())
    {
        m_sendThread->stopSend();
        ui->pauseBtn->setText(tr("continue"));
    }
    else
    {
        m_sendThread->startSend();
        ui->pauseBtn->setText(tr("pause"));
    }
}

void ReplayCanWidget::on_stopBtn_clicked()
{
    m_sendThread->stopSend();

    ui->pauseBtn->setText(tr("pause"));
    setBtnsEnable(true,false,false);
}

void ReplayCanWidget::on_sliderMultiple_valueChanged(int value)
{
    ui->lbMultipleValue->setText(QString::number(value));
}

//select node
void ReplayCanWidget::on_pbSelectNodeFromDBC_clicked()
{
    auto chnNodeList = AppSingleton<NodeDisplayDialog>::instance().getNodeName();

    bool hasRepeat = false;
    for(const auto &chnNode : chnNodeList)
    {
        const QString chnName = chnNode.first;
        const QString nodeName = chnNode.second;
        QList<quint32> idList;
        if(chnName.startsWith("CAN"))
        {
            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnName);
            idList = DataBaseManager::getIdByDbNodeName(network,nodeName);
        }
        else if(chnName.startsWith("LIN"))
        {
            auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnName);
            idList = DataBaseManager::getIdByDbNodeName(network,nodeName);
        }
        else if(chnName.startsWith("FlexRay"))
        {
            auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnName);
            idList = DataBaseManager::getIdByDbNodeName(network,nodeName);
        }

//        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnName);
//        DataBaseManager::getIdByDbNodeName(network,nodeName);
        for(const auto &id : idList)
        {
            if(msgHasAddedAlready(id))
            {
                hasRepeat = true;
                continue;
            }
            addMsgToFilterTableModel(nodeName,QString::number(id,16).prepend("0x"));
            m_replayInfo.filterIdSet.insert(id);
        }
    }

    if(hasRepeat)
    {
        AppMessageBox::information(this,tr("Tip"),tr("There are added id that have been ignored."));
    }
}

//delete message
void ReplayCanWidget::on_pbDeleteSingleMsgInFilterList_clicked()
{
    int row = ui->tblViewFilterList->currentIndex().row();
    if(row < 0 || row >= m_filterModel->rowCount()) return;
    QStandardItem *item = m_filterModel->item(row,1);
    if(!item) return;
    bool ok = false;
    quint32 id = item->text().toUInt(&ok,16);
    if(!ok) return;

    QString title = "Delete Message";
    QString content = "Message will be clear.Continue?";
    ButtonNames btnNames;
    if(isChinese)
    {
        title = "删除";
        content = "该消息将删除，是否继续？";
        btnNames<<qMakePair(QString("确定"),ButtonValue::Yes)<<qMakePair(QString("取消"),ButtonValue::Cacel);
    }
    else
        btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);

    auto ret = AppMessageBox::warning(this,title,content,btnNames);
    if(ret != ButtonValue::Yes) return;

    m_filterModel->removeRow(row);
    m_replayInfo.filterIdSet.remove(id);
}

//clear
void ReplayCanWidget::on_pbClearFilterList_clicked()
{
    if(m_filterModel->rowCount() > 0)
    {
        QString title = "Delete filter";
        QString content = "Filter will be clear.Continue?";
        ButtonNames btnNames;
        if(isChinese)
        {
            title = "删除";
            content = "过滤器将清空，是否继续？";
            btnNames<<qMakePair(QString("确定"),ButtonValue::Yes)<<qMakePair(QString("取消"),ButtonValue::Cacel);
        }
        else
            btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);
        auto ret = AppMessageBox::warning(this,title,content,btnNames);
        if(ret != ButtonValue::Yes) return;
    }

    m_filterModel->removeRows(0,m_filterModel->rowCount());
    m_replayInfo.filterIdSet.clear();
}

//add message
void ReplayCanWidget::on_addSingleFilterButton_clicked()
{
    QString idStr = ui->leAddMsgIdReplay->text();
    idStr = idStr.trimmed().toLower();
    if(!idStr.startsWith("0x"))
    {
        AppMessageBox::information(this,tr("Input Error"),tr("Please enter the number in hexadecimal format as \"0x**\"."));
        return;
    }
    bool ok = false;
    quint32 id = idStr.toUInt(&ok,16);
    if(!ok)
    {
        AppMessageBox::information(this,tr("Input Error"),tr("The format of the number input is incorrect."));
        return;
    }
    if(!id)
    {
        AppMessageBox::information(this,tr("Input Error"),tr("The number cannot be zero."));
        return;
    }
    if(msgHasAddedAlready(id))
    {
        AppMessageBox::information(this,tr("Add Failed"),QString(tr("Message 0x%1 in the node already Exists in the list,the other same infos will not display!")).arg(QString::number(id,16)));
        return;
    }
    addMsgToFilterTableModel("--",QString::number(id,16).prepend("0x"));
    m_replayInfo.filterIdSet.insert(id);
}


void ReplayCanWidget::on_canAddTarget_clicked()
{
    auto num = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::CanChannel);
    addTableWidgetItem(ui->canTableWidget,"CAN",CanChnFilter,num,"CAN");
}

void ReplayCanWidget::on_linAddTarget_clicked()
{
    auto num = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::LinChannel);
    addTableWidgetItem(ui->linTableWidget,"LIN",LinChnFilter,num,"LIN");

}

void ReplayCanWidget::on_flexAddTarget_clicked()
{
    auto num = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::FxrChannel);
    addTableWidgetItem(ui->fxrTableWidget,"FlexRay",FrChnFilter,num,"FlexRay");
}


void ReplayCanWidget::on_canDeleteTarget_clicked()
{
   auto index=ui->canTableWidget->currentIndex();
   if(!index.isValid())
       return;
   auto row=index.row();
   if(0==row)
   {
       QMessageBox::information(this,tr("Tips"),tr("Can Not Delete the default line!"));
       return ;
   }
   ui->canTableWidget->removeRow(row);
   CanChnFilter.removeAt(row);

}

void ReplayCanWidget::on_flaDeleTartget_clicked()
{
    auto index=ui->fxrTableWidget->currentIndex();
    if(!index.isValid())
        return;
    auto row=index.row();
    if(0==row)
    {
        QMessageBox::information(this,tr("Tips"),tr("Can Not Delete the default line!"));
        return ;
    }
    ui->fxrTableWidget->removeRow(row);
    FrChnFilter.removeAt(row);
}

void ReplayCanWidget::on_linDeleteTarget_clicked()
{
    auto index=ui->linTableWidget->currentIndex();
    if(!index.isValid())
        return;
    auto row=index.row();
    if(0==row)
        {
            QMessageBox::information(this,tr("Tips"),tr("Can Not Delete the default line!"));
            return ;
        }
    ui->linTableWidget->removeRow(row);
    LinChnFilter.removeAt(row);
}
