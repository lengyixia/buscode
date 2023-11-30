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
#include "replayinfo.h"
#include "replaythread.h"
#include  "wizbus_basic.h"

ReplayCanWidget::ReplayCanWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ReplayCanWidget)
{
    ui->setupUi(this);
    ui->replayTabWidget->setStyleSheet("QTabWidget::pane{border: 0px;};");

    initTableWidget();


    setBtnsEnable(true,false,false);
}

ReplayCanWidget::~ReplayCanWidget()
{
    delete ui;
}

void ReplayCanWidget::initTableWidget()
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

void ReplayCanWidget::setBtnsEnable(bool startEn, bool pauseEn, bool stopEn)
{
    ui->startBtn->setEnabled(startEn);
    ui->pauseBtn->setEnabled(pauseEn);
    ui->stopBtn->setEnabled(stopEn);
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
    ReplayInfo info;
    info.filePath = ui->lineEdit->text();
    info.isOnline = ui->rbOnline->isChecked();
    info.cycles = ui->spinBoxReplayCycles->value();
    info.speed = ui->sliderMultiple->value();
    info.dir = ui->rbReplayTxEnable->isChecked() ? 1 :
                   ui->rbReplayRxEnable->isChecked() ? 2 : 3;
    for(int i =0;i<m_comboBoxList.size();++i)
    {
        if(m_comboBoxList[i]->currentIndex() != 0)
        {
            QString vname = QString("CAN-%1").arg(i+1);
            QString rname = m_comboBoxList[i]->currentText();
            info.channelMap.insert(vname,rname);
        }
    }
    m_isOnline = info.isOnline;

    //启动发送线程
    if(!m_sendThread)
    {
        m_sendThread = new ReplaySendThread(info,this);
        connect(m_sendThread,&ReplaySendThread::replayOver,this,&ReplayCanWidget::onReplayOver,Qt::QueuedConnection);
        connect(m_sendThread,&ReplaySendThread::logDataReadyRead,this,&ReplayCanWidget::onLogDataReadyRead,Qt::QueuedConnection);
    }
    m_sendThread->resetReplayInfo(info);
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
