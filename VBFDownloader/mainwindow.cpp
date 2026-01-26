#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "channelsettingdialog.h"
#include "debusvbfparser.h"
#include "projectloader.h"
#include "projectsaver.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include "Debus_Common_CPP.h"
#include "flashingfileconfigdialog.h"
#include "udschannelparametersettingdialog.h"
#include "vbffilemanagerdialog.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QTimer>
#include <QTreeWidgetItem>
#include <QMenu>
#include <QDebug>
#include <QCloseEvent>

CHANNEL_PARAMETER MainWindow::m_channelParameter;
DIAGNOSE_PARAMETER MainWindow::m_diagnoseParameter;
QList<VBFFileInfoToDownLoad> MainWindow::m_vbfInfoList;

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
    int num=0;
    for(int i=0;i<r;i++)
    {
        for(int j=0;j<c;j++)
        {
            auto w=layout->itemAtPosition(i,j)->widget();
            auto ecu=qobject_cast<ECUDownloader*>(w);
            ecu->setEcuName(QString("ECU_%1").arg(num++));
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

    m_projectLoader = new ProjectLoader(*this);
    m_projectSaver = new ProjectSaver(*this);
        emit canChannelChanged(list2);
    };
    SetChnsChangeCallBackOBj(f);
    initToolButton();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initToolButton()
{
    m_openMenu = new QMenu(this);
    m_saveMenu = new QMenu(this);
    QAction *saveAction = new QAction(tr("Save Project"));
    connect(saveAction, &QAction::triggered, this, [=](){
        if (m_projectSaver->getProjectPath().isEmpty())
        {
             auto savePath = QFileDialog::getSaveFileName(this, tr("Save"), "", "Project Files (*.dyvbf)");
             qDebug() << "savePath" << savePath;
             m_projectSaver->saveProject(savePath);
        }
        else
        {
            m_projectSaver->saveProject(m_projectSaver->getProjectPath());
        }

    });
    m_saveMenu->addAction(saveAction);
    m_openRecentMenu = new QMenu(this);
    initOpenRecentMenu();
    m_openMenu->addMenu(m_openRecentMenu);
    QAction *pAct = new QAction("Open In Other Path");
    pAct->setIcon(QIcon(""));
    connect(pAct, &QAction::triggered, this, &MainWindow::openProject);
    m_openMenu->addAction(pAct);

}

void MainWindow::initOpenRecentMenu()
{

}

void MainWindow::checkSaveProject()
{

}

void MainWindow::openProject()
{
    QString loadPath = QFileDialog::getOpenFileName(this, tr("Open"));
    m_projectLoader->loadProject(loadPath);
}

void MainWindow::loadVBFFile(const QString &vbfPath)
{
    DebusVbfParser parser;
    VBF vbfInfo;
    int ret = parser.parseVbfFile(vbfPath.toStdString(), &vbfInfo);
    if (!ret)
    {
        m_vbfInfoList.push_back(VBFFileInfoToDownLoad());
        auto& f=m_vbfInfoList.back();
        f.fileName=vbfPath;
        f.vbfInfo=vbfInfo;

    }
}

void MainWindow::setUseChannelSettings(bool useChannelSettings)
{
    m_channelParameter.enable = useChannelSettings;
}

void MainWindow::setDiagnoseParameter(const DIAGNOSE_PARAMETER &parameter)
{
    m_diagnoseParameter = parameter;
}

void MainWindow::setChannelSettings(const CHANNEL_PARAMETER &parameter)
{
    m_channelParameter = parameter;
}

bool MainWindow::saveProject(bool isSaveAs)
{
    QString projectNameBeforeSave;
    if (projectNameBeforeSave.right(4) == ".dyVbf")
    {
        projectNameBeforeSave.chop(4);
    }
    if (projectNameBeforeSave.isEmpty())
    {
        projectNameBeforeSave = QString("%1/New Project.dyVbf").arg(QCoreApplication::applicationDirPath());
    }

    QString fileName = QFileDialog::getSaveFileName(this, "Save Project", projectNameBeforeSave, "(*.dyVbf)");
    if (fileName.isEmpty())
        return false;
    return true;
}

void MainWindow::addServiceBeforeDownload(const QString& vbfPath, const UserDefineService &userdefineService)
{
    VBF *vbfInfo = nullptr;
//    if (getVBFInfoByName(vbfPath, vbfInfo))
//    {
//        vbfInfo->
//    }
}

void MainWindow::addServiceAfterDownload(const QString& vbfPath, const UserDefineService &userdefineService)
{

}

void MainWindow::on_toolButton_openProject_clicked()
{

}

void MainWindow::on_toolButton_saveProject_clicked()
{

}

bool MainWindow::getVBFInfoByName(const QString &vbfPath, VBF *vbfInfo)
{
    for (auto &vbfPair: m_vbfInfoList)
    {
        if (vbfPair.fileName == vbfPath)
        {
            *vbfInfo = vbfPair.vbfInfo;
            return true;
        }
    }
    return false;
}

void MainWindow::removeVBFInfoByName(const QString &vbfPath)
{
    int index = 0;
    for (auto &vbfPair: m_vbfInfoList)
    {
        if (vbfPair.fileName == vbfPath)
        {
            m_vbfInfoList.removeAt(index);
            break;
            index ++;
        }
    }
}

void MainWindow::initWorkArea()
{

}

bool MainWindow::getFileToDownLoadByName(const QString &vbfPath, VBFFileInfoToDownLoad *fileToDownLoad)
{
    for (auto &vbfPair: m_vbfInfoList)
    {
        if (vbfPair.fileName == vbfPath)
        {
            fileToDownLoad = &vbfPair;
            return true;
        }
    }
    return false;
}



void MainWindow::on_toolButton__project_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_toolButton_parameter_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_toolButton_about_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::on_toolButton_channelSetting_clicked()
{
    UdsChannelParameterSettingDialog dialog(m_channelParameter, m_diagnoseParameter, this);
    dialog.exec();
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

void MainWindow::on_toolButton_fileConfig_clicked()
{
    VbfFileManagerDialog dialog(m_vbfInfoList);
    dialog.exec();
}

void MainWindow::on_startDwonLoad_clicked()
{
    auto &&list=ui->ecugroupbox->findChildren<ECUDownloader*>();
    QMap<QString,ECUDownloader*> downloaderMap;
    for(auto& ecu:list)
    {
        if(!ecu->isEnable())
            continue;
        if(downloaderMap.contains(ecu->getCanChnName()))
        {
            QString str=QString("Critical,%1 and %2 used the same CAN channel!").arg(downloaderMap.value(ecu->getCanChnName())->getEcuName()
                                                                                       ,ecu->getEcuName());
            QMessageBox::critical(this,"Error",str);
            return;
        }
        downloaderMap.insert(ecu->getCanChnName(),ecu);
    }

    foreach (auto ecu, downloaderMap) {
        ecu->startDownLoad();
    }
}


void MainWindow::on_startDwonLoad_2_clicked()
{
    QStringList list=ECUDownloader::getCurrentDownloadChn();
    if(list.isEmpty())
        return;
    auto bt=QMessageBox::question(this,"Info",QString("Some channels are downloading, are you sure to stop them?"));
    if(bt!=QMessageBox::Yes)
        return;
    auto &&eculist=ui->ecugroupbox->findChildren<ECUDownloader*>();
    foreach (auto ecu, eculist) {
        ecu->stopDownLoad();
    }

}

void MainWindow::closeEvent(QCloseEvent *e)
{
    QStringList list=ECUDownloader::getCurrentDownloadChn();
    if(!list.isEmpty())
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

