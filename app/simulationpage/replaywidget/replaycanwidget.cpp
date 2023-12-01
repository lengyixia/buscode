#include "replaycanwidget.h"
#include "ui_replaycanwidget.h"
#include <QDebug>
#include "interfacepage.h"
#include <QComboBox>
#include "canobject.h"
#include "connobject.h"
#include "projectobject.h"
#include <QStandardItemModel>
#include <QFileDialog>
#include "replaythread.h"
#include  "wizbus_basic.h"
#include <QMessageBox>

ReplayCanWidget::ReplayCanWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ReplayCanWidget)
{
    ui->setupUi(this);
    ui->replayTabWidget->setStyleSheet("QTabWidget::pane{border: 0px;};");

    initMappingTableWidget();
    initFilterTableView();

    setBtnsEnable(true,false,false);
    //没有做完
    ui->pbSelectNodeFromDBC->setVisible(false);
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

    for(int i =0;i<m_comboBoxList.size();++i)
    {
        if(m_comboBoxList[i]->currentIndex() != 0)
        {
            QString vname = QString("CAN-%1").arg(i+1);
            QString rname = m_comboBoxList[i]->currentText();
            m_replayInfo.channelMap.insert(vname,rname);
        }
    }

    m_replayInfo.isInclude = ui->rbIncludeReplay->isChecked();
}

void ReplayCanWidget::alreadyExistsMessageBox(const QString &name)
{
    QMessageBox::warning(this, QString("Warning Info:"), \
                         QString("Message %1 in the node already Exists in the list,"
                                 "the other same infos will not display!") \
                         .arg(name));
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
            message.m_Id.canId = frame->id;
            message.dataLeng = frame->datalen;
            message.data = (wb_uint8_t*)frame->data.data();
            message.option.CanOption.option = 0;
            if(frame->iscanfd) message.option.CanOption.option |= 1<<7;
            if(frame->isbrs) message.option.CanOption.option |= 1<<6;
            QString realChannel = AppSingleton<ConnObject>::instance().getRealName(frame->vname);
            wbSendMessage(realChannel.toLatin1().data(),&message);
        }
    }
    else
    {
        for(int i =0;i<dataframes.size();++i)
        {
            dataframes[i]->fillSigInfo();
        }
        emit AppSingleton<CanObject>::instance().readyRead(dataframes);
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
                "./",
                tr("BusInsight Log Files (*.blf)"));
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
    m_filterModel->removeRow(row);
    m_replayInfo.filterIdSet.remove(id);
}

//clear
void ReplayCanWidget::on_pbClearFilterList_clicked()
{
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
        QMessageBox::information(this,"tip","Please enter the number in hexadecimal format as \"0x**\".");
        return;
    }
    bool ok = false;
    quint32 id = idStr.toUInt(&ok,16);
    if(!ok)
    {
        QMessageBox::information(this,"tip","The format of the number input is incorrect.");
        return;
    }
    if(!id)
    {
        QMessageBox::information(this,"tip","The number cannot be zero.");
        return;
    }
    if(msgHasAddedAlready(id))
    {
        alreadyExistsMessageBox(QString::number(id,16).prepend("0x"));
        return;
    }
    addMsgToFilterTableModel("--",QString::number(id,16).prepend("0x"));
    m_replayInfo.filterIdSet.insert(id);
}
