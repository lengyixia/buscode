#include "ecudownloader.h"
#include "ui_ecudownloader.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include <math.h>
#include "mainwindow.h"
#include "activeperiodicmessage.h"
#include "debusvbfdownloaderlib.h"
#include <QDebug>
#include <QMessageBox>
#include <QDir>
#include <QDateTime>

const QByteArray DefaultSession = QByteArrayLiteral("\x10\x01");
const QByteArray ProgrameSession = QByteArrayLiteral("\x10\x02");
const QByteArray EndTranster = QByteArrayLiteral("\x37\x00");

QStringList ECUDownloader::canChnUsedList;

ECUDownloader::ECUDownloader(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ECUDownloader)
{
    ui->setupUi(this);
    ui->progressBar->setRange(0, 100);
    ui->progressBar->setValue(0);
    defaultStyle = ui->plainTextEdit->styleSheet();
    connect(this,&ECUDownloader::runDownLoadStepInfo,this,[=](const QString& info,int state,int ret)
    {
        ui->plainTextEdit->appendPlainText(info);
        if(ret)
        {
            QString style("background-color: rgb(255, 0, 0);");
            ui->plainTextEdit->setStyleSheet(style);
        }
        else
        {
            if(state==0) //刚开始
            {
                ui->plainTextEdit->setStyleSheet(defaultStyle);
            }
            else if(state==1) //正在下载
            {
                QString style("background-color: rgb(0, 255, 255);");
                ui->plainTextEdit->setStyleSheet(style);
            }
            else if(state==2) //下载完成
            {
                QString style("background-color: rgb(0, 255, 0);");
                ui->plainTextEdit->setStyleSheet(style);
            }

        }
    });
}

ECUDownloader::~ECUDownloader()
{
    delete ui;
}

void ECUDownloader::startDownloadTask()
{
    usedLogDir=MainWindow::getProgrameSettings().logDir;
    if(usedLogDir.isEmpty())
        usedLogDir="D:/DyProgameLog/VBFDownLoaderLog";
    QDir dir(usedLogDir);
    if(!dir.exists())
    {
        int ret=dir.mkpath(usedLogDir);
        qDebug()<<"mk ret:"<<ret;
    }
    configActiveMessages();
    auto callFunc = std::bind(&ECUDownloader::flushProgressCallback, this, std::placeholders::_1);
    auto programFunc = std::bind(&ECUDownloader::flushProgramCallBack, this, std::placeholders::_1);
    int ret = ::startDownLoadTaskCpp(m_instance, programFunc, callFunc);
    if (ret)
    {
        displayAndLog("Parameter Settings Fail", 0, ret);
    }
}

bool ECUDownloader::isDownloadTaskEnable()
{
    return ui->groupBox->isChecked();
}

void ECUDownloader::setDownloadTeskEnable(bool enable)
{
    ui->groupBox->setEnabled(enable);
}

QString ECUDownloader::getUsedChannelName()
{
    QString result;
    DyUdsDownloadLib::TransProtocol protocol;
    char channelName[255];
    if (!::getTransportParams(m_instance, &protocol, channelName, 255));
    {
        result = channelName;
    }
    return result;
}

void ECUDownloader::setUsedChannelName(const QString &channelName)
{
    DyUdsDownloadLib::TransProtocol protocol;
    char chnBuffer[255];
    if (::getTransportParams(m_instance, &protocol, chnBuffer, 255));
    {
        return;
    }
    ::setTransportParams(m_instance, protocol, channelName.toStdString().data());
}

QString ECUDownloader::getDownloadTaskName()
{

}

void ECUDownloader::setDownloadTaskName(const QString &taskName)
{
    int ret = createDownloadTask(&m_instance, taskName.toStdString().data());
    if (ret)
    {
        // 在窗口打印提示信息，实例化ECU失败
    }
    ui->groupBox->setTitle(taskName);
}

void ECUDownloader::configActiveMessages()
{
    // 设定激活信息
    auto &periodicMessageList = MainWindow::getActivePeriodicMessageList();
    int index = 0;
    for (const auto &periodicMessage: periodicMessageList)
    {
        TxDataMessage message;
        message.m_Id.canId = periodicMessage.getMessageId();
        message.option.CanOption.option = 0;
        if (periodicMessage.getFrameType() == 1)
        {
            message.option.CanOption.option |= (0x1 << 7);
            message.option.CanOption.frameType = 0;
        }
        if (periodicMessage.isEnableBrs())
        {
            message.option.CanOption.option |= (0x1 << 6);
        }
        QByteArray array = periodicMessage.getData();
        message.data = (c_uint8_t*)array.data();
        message.dataLen = array.size();
        SetCycleMsgInHw(ui->comboBox->currentText().toLatin1().data(), index, periodicMessage.getMessagePeriod(), periodicMessage.getMessageDelay(), &message);
        EnableCycleMsgInHw(ui->comboBox->currentText().toLatin1().data(),index++,true);
    }
}

void ECUDownloader::flushProgressCallback(int progress)
{
    QMetaObject::invokeMethod(ui->progressBar, "setValue", Qt::QueuedConnection,
                              Q_ARG(int, progress));
}

void ECUDownloader::flushProgramCallBack(const DyUdsDownloadLib::NoticeInformation *info)
{
    qDebug() << info->runstate.state;
    QMetaObject::invokeMethod(this, "displayAndLog", Qt::QueuedConnection,
                              Q_ARG(const QString &, QString("%1 %2").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")).arg(info->runstate.errorInfo)),
                              Q_ARG(int, info->runstate.state),
                              Q_ARG(int, info->runstate.error));
}

DyUdsDownloadLib::TransProtocol ECUDownloader::getUsedProtocol()
{
    DyUdsDownloadLib::TransProtocol result;
    char channelName[255];
    ::getTransportParams(m_instance, &result, channelName, 255);
    return result;
}

void ECUDownloader::setUsedProtocol(DyUdsDownloadLib::TransProtocol protocol)
{
    DyUdsDownloadLib::TransProtocol tranProtocol;
    char channelName[255];
    if (::getTransportParams(m_instance, &tranProtocol, channelName, 255))
        return;
    ::setTransportParams(m_instance, protocol, channelName);
}

void ECUDownloader::setProtocl(int protocol)
{
    ui->stackedWidget->setCurrentIndex(protocol);
    ui->comboBox_2->setVisible(protocol);
}

void ECUDownloader::updateCanChannel(const QStringList &list)
{
    auto string=ui->comboBox->currentText();
    ui->comboBox->clear();
    ui->comboBox->addItems(list);
    ui->comboBox->setCurrentText(string);
}

void ECUDownloader::on_comboBox_currentIndexChanged(const QString &arg1)
{
    setTransportParams(m_instance, DyUdsDownloadLib::TransProtocol::TransByDoCan, arg1.toStdString().data());
}

void ECUDownloader::on_testConnect_clicked()
{

}

void ECUDownloader::on_pushButton_clicked()
{
    configActiveMessages();
    auto callFunc = std::bind(&ECUDownloader::flushProgressCallback, this, std::placeholders::_1);
    auto programFunc = std::bind(&ECUDownloader::flushProgramCallBack, this, std::placeholders::_1);
    int ret = ::startDownLoadTaskCpp(m_instance, programFunc, callFunc);
    if (ret)
    {
        displayAndLog("Parameter Settings Fail", 0, ret);
    }
}

void ECUDownloader::writeLog(const QStringList &logData)
{
    if(!lastLogDate.isValid())
    {
        lastLogDate=QDate::currentDate();
        QString fileNm=usedLogDir+"/"+ui->groupBox->title()+"_"+lastLogDate.toString("yyyyMMdd")+".log";
        logWriter=new LogWriter(fileNm);
    }
    else
    {
        if(lastLogDate!=QDate::currentDate()) //跨天了
        {
            if(logWriter)
            {
                logWriter->deleteLater();
            }
            lastLogDate=QDate::currentDate();
            QString fileNm=usedLogDir+"/"+ui->groupBox->title()+"_"+lastLogDate.toString("yyyyMMdd")+".log";
            logWriter=new LogWriter(fileNm);
        }

        if(!logWriter)
        {
            QString fileNm=usedLogDir+"/"+ui->groupBox->title()+"_"+lastLogDate.toString("yyyyMMdd")+".log";
            logWriter=new LogWriter(fileNm);
        }
    }

}

void ECUDownloader::displayAndLog(const QString &str, int state, int ret)
{
    QStringList list;
    list << str << QString::number(ret);
    emit runDownLoadStepInfo(str, state, ret);
}

