#include "ecudownloader.h"
#include "ui_ecudownloader.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include <math.h>
#include "mainwindow.h"
#include "activeperiodicmessage.h"
#include "debusvbfdownloaderlib.h"
#include "firmwareflashinglogviewerdialog.h"
#include <QDebug>
#include <QMessageBox>
#include <QDir>
#include <QDateTime>
#include <QMenu>
#include <QFileDialog>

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
    this->installEventFilter(this);
}

ECUDownloader::~ECUDownloader()
{
    delete ui;
}

void ECUDownloader::startDownloadTask()
{
    // 初始化刷程日志
    usedLogDir = MainWindow::getProgrameSettings().logDir;
    if (usedLogDir.isEmpty())
    {
        usedLogDir = "D:/DyProgameLog/VBFDownLoaderLog";
    }
    QDir dir(usedLogDir);
    if (!dir.exists())
    {
        dir.mkpath(usedLogDir);
    }
    configActiveMessages();
    ui->plainTextEdit->clear();
    int ret;
    if(prot==0)//CAN
       ret= setTransportParams(m_instance,prot,ui->comboBox->currentText().toLatin1().data());
    else
       ret= setTransportParams(m_instance,prot,ui->lineEdit->text().toLatin1().data());
    if(ret)
    {
        QMessageBox::critical(this,"Error",QString("ECU %1 set transparameter error!").arg(m_taskName));
        return;
    }

    auto callFunc = std::bind(&ECUDownloader::flushProgressCallback, this, std::placeholders::_1);
    auto programFunc = std::bind(&ECUDownloader::flushProgramCallBack, this, std::placeholders::_1);
    ret = ::startDownLoadTaskCpp(m_instance, programFunc, callFunc);
    if (ret == DyUdsDownloadLib::RESULT::FIND_ECU_ERROR)
    {
        QMessageBox::critical(nullptr, "Task Error",
                              QString("The Task is not exist!")
                              .arg(ui->comboBox->currentText()));
        return;
    }
    else if (ret == DyUdsDownloadLib::RESULT::DOWNLOAD_ISRUNNING)
    {
        auto bt= QMessageBox::question(nullptr, "Download In Progress",
                                       QString("The download task is running! Do you want to stop it?"));
        if(bt != QMessageBox::Yes)
            return;
        stopDownLoadTask(m_instance);
        return;
    }
    else if(ret == DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR)
    {
        QMessageBox::critical(nullptr, "Channel Config Error",
                              QString("UDS channel parameter configuration failed!"));
        return;
    }
    ui->startButton->setText("Stop");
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
    if (!::getTransportParams(m_instance, &protocol, channelName, 255))
    {
        result = channelName;
    }
    return result;
}

void ECUDownloader::setUsedChannelName(const QString &channelName)
{
    DyUdsDownloadLib::TransProtocol protocol;
    char chnBuffer[255];
    if (::getTransportParams(m_instance, &protocol, chnBuffer, 255))
    {
        return;
    }
    ::setTransportParams(m_instance, protocol, channelName.toStdString().data());
}

QString ECUDownloader::getDownloadTaskName()
{
    return m_taskName;
}

void ECUDownloader::setDownloadTaskName(const QString &taskName)
{
    int ret = createDownloadTask(&m_instance, taskName.toStdString().data());
    if (ret)
    {
        // 在窗口打印提示信息，实例化ECU失败
    }
    m_taskName = taskName;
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
    if (info->runstate.error || info->runstate.state == DyUdsDownloadLib::ProgramState::AFTER_PROGRAMMING)
        QMetaObject::invokeMethod(this, "setButtonText", Qt::QueuedConnection,
                                  Q_ARG(QString, QString("Start")));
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
    prot=DyUdsDownloadLib::TransProtocol(protocol);
    ui->stackedWidget->setCurrentIndex(protocol);
}

bool ECUDownloader::isTaskRunning()
{
    int state = 0;
    int error = 0;
    int progress = 0;
    if (!::getDownloadTaskRunState(m_instance, &state, &error, &progress))
    {
        if (state == DyUdsDownloadLib::ProgramState::AFTER_PROGRAMMING)
            return false;
        else
            return true;
    }
    return false;
}

void ECUDownloader::stopDownload()
{
    stopDownLoadTask(m_instance);
}

bool ECUDownloader::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == this)
    {
        if (event->type() == QEvent::MouseButtonRelease)
        {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::RightButton)
            {
                showContextMenu(mouseEvent->globalPos());
                qDebug() << "eventFilter";
                return true;
            }
        }
    }
    return QWidget::eventFilter(obj, event);
}

void ECUDownloader::setButtonText(const QString &text)
{
    ui->startButton->setText(text);
}

void ECUDownloader::updateCanChannel(const QStringList &list)
{
    auto string=ui->comboBox->currentText();
    ui->comboBox->clear();
    ui->comboBox->addItems(list);
    ui->comboBox->setCurrentText(string);

    string=ui->comboBox_2->currentText();
    ui->comboBox_2->clear();
    ui->comboBox_2->addItem("-");
    ui->comboBox_2->addItems(list);
    ui->comboBox_2->setCurrentText(string);

}

void ECUDownloader::on_comboBox_currentIndexChanged(const QString &arg1)
{
    setTransportParams(m_instance, DyUdsDownloadLib::TransProtocol::TransByDoCan, arg1.toStdString().data());
}

void ECUDownloader::testConnect()
{
    int ret = ::testConnect(m_instance);
    QString displayStr;
    if(ret)
    {
        QString displayStr=QString("%1 Connect Ecu Fail:%2!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")).arg(ret);
        displayAndLog(displayStr,0,ret);
        return;
    }
    displayStr=QString("%1 Connect Ecu Success!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    displayAndLog(displayStr,0,0);
}

void ECUDownloader::on_startButton_clicked()
{
    if(isTaskRunning())
    {
        auto bt= QMessageBox::question(this,"Warn","The download is running,Do you wan't wo abort?");
        if(bt!=QMessageBox::Yes)
            return;
        stopDownload();
    }
    else
    {
        if(MainWindow::getHandleList().isEmpty())
        {
            QMessageBox::critical(this,"Error","No File To Download!");
            return;
        }
        int ret=checkParaValidable();
        switch(ret)
        {
        case DyUdsDownloadLib::RESULT::EREASE_ROUTINEID_INVALID:
            QMessageBox::critical(this,"Error","The erase routine ID is invalid!");
            return;
        case DyUdsDownloadLib::RESULT::ACTIVE_BOOTLOADER_ROUTINEID_INVALID:
            QMessageBox::critical(this,"Error","The Active bootloader Routine ID is invalid!");
            return;
        case DyUdsDownloadLib::RESULT::CRC_ROUTINEID_INVALID:
            auto bt= QMessageBox::question(this,"Warn","The CRC Routine ID not configured,"
                                                          "Programe will not check the CRC,continue?");
            if(bt!=QMessageBox::Yes)
                return;
        }
        startDownloadTask();
    }
}

void ECUDownloader::onOpenLog()
{
    FirmwareFlashingLogViewerDialog dialog(ui->groupBox->title());
    dialog.exec();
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
    if (logWriter->getLogFilePath() != MainWindow::getProgrameSettings().logDir + +"/"+ui->groupBox->title()+"_"+lastLogDate.toString("yyyyMMdd")+".log")
    {
        logWriter->deleteLater();
        lastLogDate=QDate::currentDate();
        QString fileNm=usedLogDir+"/"+ui->groupBox->title()+"_"+lastLogDate.toString("yyyyMMdd")+".log";
        logWriter=new LogWriter(fileNm);
    }
    logWriter->writeLog(logData);
}

void ECUDownloader::showContextMenu(const QPoint &globalPos)
{
    // 创建上下文菜单
    QMenu contextMenu(this);
    QAction *testAct = new QAction("Test Connect");
    connect(testAct, &QAction::triggered, this, &ECUDownloader::testConnect);
    contextMenu.addAction(testAct);
    QAction *openLogAct = new QAction("Open Log");
    connect(openLogAct, &QAction::triggered, this, &ECUDownloader::onOpenLog);
    contextMenu.addAction(openLogAct);
    contextMenu.exec(globalPos);
}

void ECUDownloader::displayAndLog(const QString &str, int state, int ret)
{
    QStringList list;
    list << str << QString::number(ret);
    emit runDownLoadStepInfo(str, state, ret);
    writeLog(list);
}

