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
    int ret = createDownloadTask(&m_instance);
    if (ret)
    {
        // 在窗口打印提示信息，实例化ECU失败
    }
}

ECUDownloader::~ECUDownloader()
{
    delete ui;
}

void ECUDownloader::setDownloadTaskName(const QString &taskName)
{
    ui->groupBox->setWindowTitle(taskName);
    ::setDownloadTaskName(m_instance, taskName.toStdString().data());
}

QString ECUDownloader::getDownloadTaskName()
{
    QString result;
    char buffer[1024] = {0};
    int ret = ::getDownloadTaskName(m_instance, buffer, 1024);
    if (!ret)
        result = buffer;
    return result;
}

void ECUDownloader::startDownloadTask()
{
    ::startDownLoadTask(m_instance, nullptr);
}

bool ECUDownloader::isDownloadTaskEnable()
{
    bool enable;
    if (!::getDownloadTaskEnable(m_instance, &enable))
        return enable;
    return false;
}

QString ECUDownloader::getUsedChannelName()
{
    QString result;
    VbfDownloadLib::TransProtocol protocol;
    char channelName[255];
    if (!::getTransportParams(m_instance, &protocol, channelName, 255));
    {
        result = channelName;
    }
    return result;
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
    setTransportParams(m_instance, VbfDownloadLib::TransProtocol::TransByDoCan, arg1.toStdString().data());
}

void ECUDownloader::on_testConnect_clicked()
{

}

void ECUDownloader::on_pushButton_clicked()
{
    ::startDownLoadTask(m_instance, nullptr);
}

void ECUDownloader::on_groupBox_toggled(bool arg1)
{
    ::setDownloadTaskEnable(m_instance, arg1);
}
