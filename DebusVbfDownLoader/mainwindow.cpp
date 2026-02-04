#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "debusvbfdownloaderlib.h"
#include "projectloader.h"
#include "projectsaver.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include "Debus_Common_CPP.h"
#include "flashingfileconfigdialog.h"
#include "udschannelparametersettingdialog.h"
#include "vbffilemanagerdialog.h"
#include "activemessageconfigdialog.h"
#include "activeperiodicmessage.h"
#include "programesettingdialog.h"
#include "aboutdialog.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QTimer>
#include <QTreeWidgetItem>
#include <QMenu>
#include <QDebug>
#include <QCloseEvent>

QList<ActivePeriodicMessage> MainWindow::m_activeMessageList;
QList<QPair<QString, VbfDownloadLib::VBFFILEHANDLE>> MainWindow::m_handleList;
bool MainWindow::m_enableActiveMessage = false;

#define ITEM_ROLE Qt::UserRole + 1

enum ITEM_TYPE {
    FILE_ITEM, BLOCK_ITEM
};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("VBFDownLoader");
    auto l=ui->ecugroupbox->layout();
    auto layout=qobject_cast<QGridLayout*>(l);
    auto c=layout->columnCount();
    auto r=layout->rowCount();
    int num=1;
    for(int i=0;i<r;i++)
    {
        for(int j=0;j<c;j++)
        {
            auto w=layout->itemAtPosition(i,j)->widget();
            auto ecu=qobject_cast<ECUDownloader*>(w);
            ecu->setDownloadTaskName(QString("ECU_%1").arg(num++));
            connect(this,&MainWindow::canChannelChanged,ecu,&ECUDownloader::updateCanChannel);
        }
    }

    auto f=[this](const char* chns){
        QStringList list=QString(chns).split(",");
        QStringList list2;
        for(auto& chn: list)
        {
            c_uint8_t protok;
            GetProtocolByChnName(chn.toLatin1().data(),&protok);
            if(BusCAN==(BUSPROTOCOL)protok)
                list2.append(std::move(chn));
        }

        emit canChannelChanged(list2);
    };
    SetChnsChangeCallBackOBj(f);
    initToolButton();
    ui->stackedWidget->setCurrentWidget(ui->projectPage);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initToolButton()
{

}

void MainWindow::loadVBFFile(const QString &vbfPath)
{
    VbfDownloadLib::VBFFILEHANDLE handle;
    if (openVbfFile(vbfPath.toUtf8().data(), &handle))
    {
        QMessageBox::warning(this, tr("Warning"), tr("Load VBF File error!"));
        return;
    }
    m_handleList.push_back({vbfPath, handle});
}

VbfDownloadLib::VBFFILEHANDLE MainWindow::getHandleByFilePath(const QString &filePath)
{
    for (const auto &handlePair: m_handleList)
    {
        if (handlePair.first == filePath)
            return handlePair.second;
    }
    return 0;
}

QList<ActivePeriodicMessage> &MainWindow::getActivePeriodicMessageList()
{
    return m_activeMessageList;
}

void MainWindow::removeVbfPair(const QString &vbfPath)
{
    int row = -1;
    for (int i = 0; i < m_handleList.size(); i++)
    {
        if (m_handleList[i].first == vbfPath)
        {
            row = i;
            break;
        }
    }
    m_handleList.removeAt(row);
}

void MainWindow::moveVbfPairUp(const QString &vbfPath)
{
    int row = -1;
    for (int i = 0; i < m_handleList.size(); i++)
    {
        if (m_handleList[i].first == vbfPath)
        {
            row = i;
            break;
        }
    }
    if (row > 0)
    {
        m_handleList.swapItemsAt(row, row - 1);
    }
}

void MainWindow::enableActiveMessage(bool state)
{
    m_enableActiveMessage = state;
}

bool MainWindow::isEnableActiveMessage()
{
    return m_enableActiveMessage;
}


void MainWindow::on_toolButton_fileConfig_clicked()
{
    VbfFileManagerDialog dialog(m_handleList);
    dialog.exec();
}

void MainWindow::on_toolButton_configUserService_clicked()
{
    FlashingFileConfigDialog dialog(FlushConfigWidgetType::FlushConfigDialog);
    dialog.getFlashingConfig();
}

void MainWindow::on_toolButton_channelSetting_clicked()
{
    UdsChannelParameterSettingDialog dialog;
    dialog.getTransmitParameter();
}

void MainWindow::on_toolButton_ActiveMessageConfig_clicked()
{
    ActiveMessageConfigDialog dialog(m_activeMessageList);
    dialog.getActivePeriodicMessageList(m_activeMessageList);
}

void MainWindow::on_startAllEcu_clicked()
{
    int ret = checkEraseRoutineIdValid();
    if (ret)
    {
        QString str=QString("Critical,Erase Routine Id not configured!"
                              "Please config Erase Routine Routine Id in Trasmit Setting Window!");
        QMessageBox::critical(this,"Error",str);
        return;
    }
    ret = checkActiveBooloaderRoutineIdValid();
    if (ret)
    {
        QString str=QString("Critical,Active bootloader Routine Id not configured!"
                              "Please config Active bootloader Routine Id in Trasmit Setting Window!");
        QMessageBox::critical(this,"Error",str);
        return;
    }
    ret = checkCalcCrcRoutineIdValid();
    if (ret)
    {
        QString str=QString("Warning! Calc Routine ID not configured,"
                              "programe will not check CRC after download! Continue?");
        auto bt=QMessageBox::question(this,"Warning",str);
        if(bt!=QMessageBox::Yes)
            return;
    }


    auto &&list=ui->ecugroupbox->findChildren<ECUDownloader*>();
    QMap<QString,ECUDownloader*> downloaderMap;
    for(auto& ecu:list)
    {
        if (!ecu->isDownloadTaskEnable())
            continue;
        if(downloaderMap.contains(ecu->getUsedChannelName()))
        {
            QString str = QString("Critical,%1 and %2 used the same CAN channel!").arg(downloaderMap.value(ecu->getUsedChannelName())->getDownloadTaskName()
                                                                                       ,ecu->getUsedChannelName());
            QMessageBox::critical(this,"Error",str);
            return;
        }
        downloaderMap.insert(ecu->getUsedChannelName(),ecu);
    }

    foreach (auto ecu, downloaderMap) {
        ecu->startDownloadTask();
    }
}
