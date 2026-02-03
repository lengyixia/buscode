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
bool MainWindow::enableActiveMessage = false;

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
            ecu->setEcuName(QString("ECU_%1").arg(num++));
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


void MainWindow::on_toolButton_fileConfig_clicked()
{
    VbfFileManagerDialog dialog;
    dialog.exec();
}
