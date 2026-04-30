#include "ecudownloader.h"
#include "qscrollbar.h"
#include "ui_ecudownloader.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include <math.h>
#include "mainwindow.h"
#include "activeperiodicmessage.h"
#include "debusudsdownloaderlib.h"
#include "firmwareflashinglogviewerdialog.h"
#include <QDebug>
#include <QMessageBox>
#include <QDir>
#include <QDateTime>
#include <QMenu>
#include <QFileDialog>

using namespace DyUdsDownloadLib;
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
        ui->plainTextEdit->verticalScrollBar()->setValue(ui->plainTextEdit->verticalScrollBar()->maximum());
        if(state ==  ProgramState::TASK_NOT_START) //刚开始
        {
            ui->plainTextEdit->setStyleSheet(defaultStyle);
        }
        else if (state == ProgramState::PROGRAME_SUCCESS)
        {
            ui->plainTextEdit->setStyleSheet("background-color: rgb(0, 255, 0);");
        }
        else if (state == ProgramState::PROGRAME_BREAK)
        {
            ui->plainTextEdit->setStyleSheet("background-color: rgb(255, 0, 0);");
        }
        else if (state == ProgramState::PROGRAMMING || state == ProgramState::BEFORE_PROGRAM || state == ProgramState::AFTER_PROGRAMMING)
        {
            ui->plainTextEdit->setStyleSheet("background-color: rgb(0, 255, 255);");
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
        usedLogDir = "D:/DyProgameLog/UdsDownLoaderLog";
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
        QMessageBox::critical(this, "Task Error",
                              QString("The Task is not exist!")
                              .arg(ui->comboBox->currentText()));
        return;
    }
    else if(ret == DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_PARAMIT_ERROR)
    {
        QMessageBox::critical(this, "Channel Config Error",
                              QString("UDS channel parameter configuration failed!"));
        return;
    }
    else if(ret==DyUdsDownloadLib::RESULT::PORT_MULTI_USED)
    {
        QMessageBox::critical(this, "Channel Config Error",
                              QString("Channel is multi used!"));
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
    ui->groupBox->setChecked(enable);
}

QString ECUDownloader::getUsedChannelName()
{
    QString result;
    DyUdsDownloadLib::TransProtocol protocol;
    char channelName[255]={0};
    if (!::getTransportParams(m_instance, &protocol, channelName, 255))
    {
        result = channelName;
    }
    return result;
}

QString ECUDownloader::getWillUseChannelName()
{
    return prot==DyUdsDownloadLib::TransProtocol::TransByDoCan?ui->comboBox->currentText():ui->lineEdit->text();
}

void ECUDownloader::setWillUseChannelName(const QString &channelName)
{
    if (prot == DyUdsDownloadLib::TransProtocol::TransByDoCan)
    {
        ui->comboBox->setCurrentText(channelName);
    }
    else
    {
        ui->lineEdit->setText(channelName);
    }
}

DyUdsDownloadLib::TransProtocol ECUDownloader::getWillUseProtocol()
{
    return prot;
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
    auto cobox=ui->stackedWidget->currentWidget()->findChild<QComboBox*>();
    QString chnName=cobox->currentText();
    qDebug()<<"#######"<<chnName;
    if(chnName=="-") //使用以太网下载，没配置唤醒的的通道
        return;
    OpenCanChn(chnName.toLatin1().data(),1000);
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
        SetCycleMsgInHw(chnName.toLatin1().data(), index, periodicMessage.getMessagePeriod(), periodicMessage.getMessageDelay(), &message);
        EnableCycleMsgInHw(chnName.toLatin1().data(),index++,true);
    }
}

void ECUDownloader::flushProgressCallback(int progress)
{
    QMetaObject::invokeMethod(ui->progressBar, "setValue", Qt::QueuedConnection,
                              Q_ARG(int, progress));
}

void ECUDownloader::flushProgramCallBack(const DyUdsDownloadLib::NoticeInformation *info)
{
    QMetaObject::invokeMethod(this, "displayAndLog", Qt::QueuedConnection,
                              Q_ARG(const QString &, QString("%1 %2").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),info->runstate.errorInfo)),
                              Q_ARG(int, info->runstate.state),
                              Q_ARG(int, info->runstate.error));
    if (info->runstate.error || info->runstate.state == DyUdsDownloadLib::ProgramState::AFTER_PROGRAMMING)
    {
        QMetaObject::invokeMethod(this, "setButtonText", Qt::QueuedConnection,
                                  Q_ARG(QString, QString("Start")));
    }
    if(QString(info->runstate.errorInfo).contains("Task End"))
    {
        QMetaObject::invokeMethod(this, "writeLog", Qt::QueuedConnection,
                                  Q_ARG(const QStringList &, QStringList()<<"\n\r")
                                  );
    }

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
    char info[1024];

    if (!::getDownloadTaskRunState(m_instance, &state, &error, &progress,info,1024))
    {
        if (state != DyUdsDownloadLib::ProgramState::TASK_NOT_START && state != DyUdsDownloadLib::ProgramState::PROGRAME_BREAK && state != DyUdsDownloadLib::ProgramState::PROGRAME_SUCCESS)
            return true;
    }
    return false;
}

void ECUDownloader::stopDownload()
{
    stopDownLoadTask(m_instance);
}

void ECUDownloader::destroyHandle()
{
    ::destoryDownloadTask(m_instance);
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
        setButtonText("Start");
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
        setButtonText("Stop");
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
    QString fileNm=usedLogDir+"/"+ui->groupBox->title()+"_"+lastLogDate.toString("yyyyMMdd")+".log";
    if (logWriter->getLogFilePath() != fileNm)
    {
        logWriter->deleteLater();
        lastLogDate=QDate::currentDate();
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

