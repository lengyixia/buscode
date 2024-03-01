#include "replaycanwidget.h"
#include "ui_replaycanwidget.h"
#include <QDebug>
#include "interfacepage.h"
#include <QComboBox>
#include "recvhandle.h"
#include "connobject.h"
#include "projectobject.h"
#include <QStandardItemModel>
#include <QFileDialog>
#include "replaythread.h"
#include "wizbus_basic.h"
#include "appmessagebox.h"
#include "dbobjselectdialog.h"
#include "databasemanager.h"

static QString lastPath = "./";
extern bool isChinese;

ReplayCanWidget::ReplayCanWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ReplayCanWidget)
{
    ui->setupUi(this);
    ui->replayTabWidget->setStyleSheet("QTabWidget::pane{border: 0px;};");

    initMappingTableWidget();
    initFilterTableView();

    setBtnsEnable(true,false,false);
}

ReplayCanWidget::~ReplayCanWidget()
{
    delete ui;
}

void ReplayCanWidget::initMappingTableWidget()
{
    ui->tableWidget->setColumnWidth(0,150);
    ui->tableWidget->setColumnWidth(1,150);

    ui->tableWidget->setRowCount(InterfacePage::m_canMaxNum);
    ui->tableWidget->verticalHeader()->setVisible(false);

    for(int i =0;i<ui->tableWidget->rowCount();++i)
    {
        QTableWidgetItem *sourceItem = new QTableWidgetItem(QString("CAN-%1").arg(i+1));
        sourceItem->setTextAlignment(Qt::AlignCenter);
        sourceItem->setFlags(Qt::ItemIsEnabled);
        ui->tableWidget->setItem(i,0,sourceItem);

        QComboBox *targetCmb = new QComboBox(this);
        ui->tableWidget->setCellWidget(i,1,targetCmb);
        m_comboBoxList.push_back(targetCmb);
    }

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&ReplayCanWidget::setAllComboBox);
    int cannum = obj.getChannelNum(Channel::CanChannel);
    setAllComboBox(cannum);
}

void ReplayCanWidget::initFilterTableView()
{
    m_filterModel = new QStandardItemModel(0,2,this);
    m_filterModel->setHeaderData(0,Qt::Horizontal,"Name");
    m_filterModel->setHeaderData(1,Qt::Horizontal,"ID");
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

    //先清空，防止上一次的映射残留
    m_replayInfo.channelMap.clear();
    /// @date: 2024.01.24 change by whm
    /// @brief:离线模式直接回放，在线模式才需要考虑用户输入的映射
    if(m_replayInfo.isOnline)
    {
        for(int i =0;i<m_comboBoxList.size();++i)
        {
            if(m_comboBoxList[i]->currentIndex() != 0)
            {
                QString vname = QString("CAN-%1").arg(i+1);
                QString rname = m_comboBoxList[i]->currentText();
                m_replayInfo.channelMap.insert(vname,rname);
            }
        }
    }
    else
    {
        for(int i =0;i<m_comboBoxList.size();++i)
        {
            QString chnName = QString("CAN-%1").arg(i+1);
            m_replayInfo.channelMap.insert(chnName,chnName);
        }
    }
    m_replayInfo.isInclude = ui->rbIncludeReplay->isChecked();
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
    if(!isPause)
    {
        ui->pauseBtn->setText("pause");
        setBtnsEnable(true,false,false);
    }
}

void ReplayCanWidget::onLogDataReadyRead(const std::vector<std::shared_ptr<BusDataFrame> > &dataframes)
{
    if(dataframes.size()<=0) return;

    if(m_isOnline)
    {
        for(const auto frame : dataframes)
        {
            TxDataMessage message;
            message.m_Id.canId = frame->getId();
            message.dataLen = frame->rxMsg->dataLeng;
            //message.data = (wb_uint8_t*)frame->data.data();
            memcpy(message.data,frame->rxMsg->data,frame->rxMsg->dataLeng);
            message.option.CanOption.option = 0;
            message.option.CanOption = frame->rxMsg->option.CanOption;
            QString realChannel = AppSingleton<ConnObject>::instance().getRealName(frame->vChnName);
            wbSendMsg(realChannel.toLatin1().data(),&message);
        }
    }
    else
    {
        for(int i =0;i<dataframes.size();++i)
        {
            dataframes[i]->fillDbInfo();
        }
        emit AppSingleton<RecvHandle>::instance().readyRead(dataframes);
    }
}

void ReplayCanWidget::setAllComboBox(int cannum)
{
    for(auto cmb : m_comboBoxList)
    {
        int curIdx = cmb->currentIndex();
        cmb->clear();

        cmb->addItem("ignore");
        for(int i =1;i<=cannum;++i)
        {
            cmb->addItem(QString("CAN-%1").arg(i));
        }

        if(curIdx<0 || curIdx>cannum) curIdx = 0;
        cmb->setCurrentIndex(curIdx);
    }
}

void ReplayCanWidget::on_pbLoadReplayFile_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
                this,
                tr("Open Log file"),
                lastPath,
                tr("BusInsight Log Files (*.blf)"));
    if(fileName.isEmpty()) return;
    lastPath = QFileInfo(fileName).path();
    ui->lineEdit->setText(fileName);
}

void ReplayCanWidget::on_startBtn_clicked()
{
    fillReplayInfo();
    m_isOnline = m_replayInfo.isOnline;

    //启动发送线程
    if(!m_sendThread)
    {
        m_sendThread = new ReplaySendThread(m_replayInfo,this);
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
        ui->pauseBtn->setText("continue");
    }
    else
    {
        m_sendThread->startSend();
        ui->pauseBtn->setText("pause");
    }
}

void ReplayCanWidget::on_stopBtn_clicked()
{
    m_sendThread->stopSend();

    ui->pauseBtn->setText("pause");
    setBtnsEnable(true,false,false);
}

void ReplayCanWidget::on_sliderMultiple_valueChanged(int value)
{
    ui->lbMultipleValue->setText(QString::number(value));
}

//select node
void ReplayCanWidget::on_pbSelectNodeFromDBC_clicked()
{
    AllDbcNodeSelectDialog d(this);
    if(!d.customExec()) return;
    QList<QPair<QString,QString>> chnNodeList;
    if(!d.getSelectedNodes(chnNodeList)) return;

    bool hasRepeat = false;
    for(const auto &chnNode : chnNodeList)
    {
        const QString chnName = chnNode.first;
        const QString nodeName = chnNode.second;
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnName);
        QList<quint32> idList = DataBaseManager::getIdByDbNodeName(network,nodeName);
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
        AppMessageBox::information(this,"Tip","There are added id that have been ignored.");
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
    QStringList btnNames = {"Yes","Cancel"};
    if(isChinese)
    {
        title = "删除";
        content = "该消息将删除，是否继续？";
        btnNames = (QStringList() << "确定" << "取消");
    }
    QString ret = AppMessageBox::warning(this,title,content,btnNames);
    if(ret != btnNames[0]) return;

    m_filterModel->removeRow(row);
    m_replayInfo.filterIdSet.remove(id);
}

//clear
void ReplayCanWidget::on_pbClearFilterList_clicked()
{
    if(m_filterModel->rowCount() > 0)
    {
        QString title = "Delete filter";
        QString content = "filter will be clear.Continue?";
        QStringList btnNames = {"Yes","Cancel"};
        if(isChinese)
        {
            title = "删除";
            content = "过滤器将清空，是否继续？";
            btnNames = (QStringList() << "确定" << "取消");
        }
        QString ret = AppMessageBox::warning(this,title,content,btnNames);
        if(ret != btnNames[0]) return;
    }

    m_filterModel->removeRows(0,m_filterModel->rowCount());
    m_replayInfo.filterIdSet.clear();
}

//add message
void ReplayCanWidget::on_pbAddSingleFilterMsg_clicked()
{
    QString idStr = ui->leAddMsgIdReplay->text();
    idStr = idStr.trimmed().toLower();
    if(!idStr.startsWith("0x"))
    {
        AppMessageBox::information(this,"Input Error","Please enter the number in hexadecimal format as \"0x**\".");
        return;
    }
    bool ok = false;
    quint32 id = idStr.toUInt(&ok,16);
    if(!ok)
    {
        AppMessageBox::information(this,"Input Error","The format of the number input is incorrect.");
        return;
    }
    if(!id)
    {
        AppMessageBox::information(this,"Input Error","The number cannot be zero.");
        return;
    }
    if(msgHasAddedAlready(id))
    {
        AppMessageBox::information(this,"Add Failed",QString("Message 0x%1 in the node already Exists in the list,the other same infos will not display!").arg(QString::number(id,16)));
        return;
    }
    addMsgToFilterTableModel("--",QString::number(id,16).prepend("0x"));
    m_replayInfo.filterIdSet.insert(id);
}
