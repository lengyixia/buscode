#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "debusudsdownloaderlib.h"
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
#include "serviceconfigbeforeandafterdialog.h"
#include "aboutdialog.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QTimer>
#include <QTreeWidgetItem>
#include <QMenu>
#include <QDebug>
#include <QCloseEvent>

QList<ActivePeriodicMessage> MainWindow::m_activeMessageList;
QList<QPair<QString, DyUdsDownloadLib::ProgrammingFileHandle>> MainWindow::m_handleList;
bool MainWindow::m_enableActiveMessage = false;
ProgrammeSettings MainWindow::programeSetting;

#define ITEM_ROLE Qt::UserRole + 1

enum ITEM_TYPE {
    FILE_ITEM, BLOCK_ITEM
};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("DyUdsDownLoader");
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
            ecu->setDownloadTaskName(QString("Download Task %1").arg(num++));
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
    m_projectLoader = new ProjectLoader(*this);
    m_projectSaver = new ProjectSaver(*this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initToolButton()
{
    m_saveMenu = new QMenu(this);
    QAction *pact = nullptr;
    pact = new QAction(tr("Save Project"));
    connect(pact, &QAction::triggered, this, [=](){
        if (m_projectLoader->getLoadedProjectPath().isEmpty())
        {
             auto savePath = QFileDialog::getSaveFileName(this, tr("Save"), "", "Project Files (*.dyvbf)");
             m_projectSaver->saveProject(savePath);
        }
        else
        {
            m_projectSaver->saveProject(m_projectLoader->getLoadedProjectPath());
        }

    });
    m_saveMenu->addAction(pact);
    pact = new QAction(tr("Save As Other Project"));
    connect(pact, &QAction::triggered, this, [=](){
        auto savePath = QFileDialog::getSaveFileName(this, tr("Save"), "", "Project Files (*.dyvbf)");
        m_projectSaver->saveProject(savePath);
    });
    m_saveMenu->addAction(pact);

    m_openMenu = new QMenu(this);
    pact = new QAction("Open In Other Path");
    connect(pact, &QAction::triggered, this, [=](){
        if (QMessageBox::question(this, tr("Question"), tr("Are you sure save the Project")) == QMessageBox::Yes)
        {
            if (m_projectLoader->getLoadedProjectPath().isEmpty())
            {
                 auto savePath = QFileDialog::getSaveFileName(this, tr("Save"), "", "Project Files (*.dyvbf)");
                 m_projectSaver->saveProject(savePath);
            }
            else
            {
                m_projectSaver->saveProject(m_projectLoader->getLoadedProjectPath());
            }
        }
        QString loadPath = QFileDialog::getOpenFileName(this, tr("Open"));
        clearProject();
        m_projectLoader->loadProject(loadPath);
    });
    m_openMenu->addAction(pact);
}

QList<ActivePeriodicMessage> &MainWindow::getActivePeriodicMessageList()
{
    return m_activeMessageList;
}

void MainWindow::addPeriodicMessage(const QList<ActivePeriodicMessage> &messageList)
{
    m_activeMessageList = messageList;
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

ProgrammeSettings MainWindow::getProgrameSettings()
{
    return programeSetting;
}

void MainWindow::setProgrameSettings(const ProgrammeSettings &programmeSettings)
{
    programeSetting = programmeSettings;
}

bool MainWindow::loadVbfFile(const QString &filePath, uint32_t startAddress)
{
    if (filePath.isEmpty()) return false;
    DyUdsDownloadLib::ProgrammingFileHandle handle;
    int ret = openPgmFile(filePath.toUtf8().data(), &handle);
    if (ret)
    {
        QMessageBox::information(this, tr("Warning"), tr("Parse VBF File Error!"));
        return false;
    }
    if (filePath.endsWith(".bin"))
    {
        ::setPgmFileStartAddress(handle, startAddress);
    }
    DyUdsDownloadLib::DownloadFileInfo fileInfo;
    ret = getPgmFileInfo(handle, &fileInfo);
    if (ret)
        return false;
    m_handleList.push_back({filePath, handle});
    return true;
}

bool MainWindow::getVbfFileInfoByName(const QString &filePath, DyUdsDownloadLib::ProgrammingFileHandle *handle)
{
    for (const auto &handlePair: m_handleList)
    {
        if(handlePair.first == filePath)
        {
            *handle = handlePair.second;
        }
    }
    return false;
}

QList<QPair<QString, DyUdsDownloadLib::ProgrammingFileHandle> > MainWindow::getHandleList()
{
    return m_handleList;
}

void MainWindow::clearProject()
{
    auto &&list=ui->ecugroupbox->findChildren<ECUDownloader*>();
    bool isEcuRuning=false;
    for(auto& ecu:list)
    {
        isEcuRuning=isEcuRuning||ecu->isTaskRunning();
    }
    if (isEcuRuning)
    {
        QMessageBox::warning(this,tr("Warning"),QString("Some channels are downloading, please stop downloading"));
        return;
    }
    for (const auto &filePair: m_handleList)
    {
        ::closePgmFile(filePair.second);
    }
    m_handleList.clear();
}


void MainWindow::on_toolButton_fileConfig_clicked()
{
    VbfFileManagerDialog dialog(m_handleList);
    dialog.exec();
}

void MainWindow::on_toolButton_configUserService_clicked()
{
    ServiceConfigBeforeAndAfterdialog dialog;
    dialog.getFlashingConfig();
}

void MainWindow::on_toolButton_channelSetting_clicked()
{
    UdsChannelParameterSettingDialog dialog;
    dialog.exec();
    int protocol=dialog.getCurrentProtocol();
    auto list=this->findChildren<ECUDownloader*>();
    for(auto& e:list)
        e->setProtocl(protocol);
}

void MainWindow::on_toolButton_ActiveMessageConfig_clicked()
{
    ActiveMessageConfigDialog dialog;
    dialog.getActivePeriodicMessageList();
}

void MainWindow::on_startAllEcu_clicked()
{
    if(m_handleList.isEmpty())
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

    auto &&list=ui->ecugroupbox->findChildren<ECUDownloader*>();
    QMap<QString,ECUDownloader*> downloaderMap;
    QMap<QString,ECUDownloader*> usedAddr;  //已经开始的ECU使用的端口
    for(auto& ecu:list)
    {
        auto string=ecu->getUsedChannelName();
        if(string.isEmpty())
            continue;
        usedAddr.insert(string,ecu);
    }

    for(auto& ecu:list)
    {
        if (!ecu->isDownloadTaskEnable()||ecu->isTaskRunning())
            continue;
        auto string=ecu->getWillUseChannelName();
        if(usedAddr.contains(string))
        {
            QString str = QString("Critical,%1 and %2 used the same CAN channel!").arg(usedAddr.value(string)->getDownloadTaskName()
                                                                                       ,ecu->getDownloadTaskName());
            QMessageBox::critical(this,"Error",str);
            return;
        }
        if(downloaderMap.contains(string))
        {
            QString str = QString("Critical,%1 and %2 used the same CAN channel!").arg(downloaderMap.value(string)->getDownloadTaskName()
                                                                                       ,ecu->getDownloadTaskName());
            QMessageBox::critical(this,"Error",str);
            return;
        }
        downloaderMap.insert(string,ecu);
    }

    foreach (auto ecu, downloaderMap) {
        ecu->startDownloadTask();
    }
}

void MainWindow::on_toolButton_save_clicked()
{
    m_saveMenu->move(ui->toolButton_save->mapToGlobal(QPoint(0,ui->toolButton_save->height())));
    m_saveMenu->exec();
}

void MainWindow::on_toolButton_open_clicked()
{
    m_openMenu->move(ui->toolButton_open->mapToGlobal(QPoint(0,ui->toolButton_open->height())));
    m_openMenu->exec();
}

void MainWindow::on_toolButton_open_2_clicked()
{
    ProgrameSettingDialog pdialog(programeSetting, this);
    pdialog.exec();
}

void MainWindow::on_toolButton__project_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_toolButton_about_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::closeEvent(QCloseEvent *e)
{
    auto &&list=ui->ecugroupbox->findChildren<ECUDownloader*>();
    bool isEcuRuning=false;
    for(auto& ecu:list)
    {
        isEcuRuning=isEcuRuning||ecu->isTaskRunning();
    }
    if (isEcuRuning)
    {
        auto bt=QMessageBox::question(this,"Info",QString("Some channels are downloading, are you sure to stop them?"));
        if(bt!=QMessageBox::Yes)
        {
            e->ignore();
            return;
        }
    }
    e->accept();
}

void MainWindow::on_stopAllEcu_clicked()
{
    auto &&list=ui->ecugroupbox->findChildren<ECUDownloader*>();
    bool isEcuRuning=false;
    for(auto& ecu:list)
    {
        isEcuRuning=isEcuRuning||ecu->isTaskRunning();
    }
    if (isEcuRuning)
    {
        auto bt=QMessageBox::question(this,"Info",QString("Some channels are downloading, are you sure to stop them?"));
        if(bt!=QMessageBox::Yes)
        {
            return;
        }
    }

    for(auto& ecu:list)
        ecu->stopDownload();
}

