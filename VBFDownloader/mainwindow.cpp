#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "debusvbfparser.h"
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

CHANNEL_PARAMETER MainWindow::m_channelParameter;
DIAGNOSE_PARAMETER MainWindow::m_diagnoseParameter;
QList<VBFFileInfoToDownLoad> MainWindow::m_vbfInfoList;
ProgrammeSettings MainWindow::programeSetting;
QList<ActivePeriodicMessage> MainWindow::m_activePeriodicMessageList;
ServiceBeforeAndAfterFlush MainWindow::serviceBeforeAndAfterFlush;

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
    ui->stackedWidget->setCurrentWidget(ui->projectPage);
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
        clearPrject();
        QString loadPath = QFileDialog::getOpenFileName(this, tr("Open"));
        m_projectLoader->loadProject(loadPath);
    });
    m_openMenu->addAction(pact);
}

void MainWindow::initOpenRecentMenu()
{

}

void MainWindow::checkSaveProject()
{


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

CHANNEL_PARAMETER &MainWindow::getChnParamiter(){return m_channelParameter;}

DIAGNOSE_PARAMETER &MainWindow::getDiagParamiter(){return m_diagnoseParameter;}

ProgrammeSettings &MainWindow::getProgrameSettings(){return programeSetting;}

QList<VBFFileInfoToDownLoad> &MainWindow::getFileToDownLoad(){return m_vbfInfoList;}

bool MainWindow::checkEraseRoutineIdValid()
{
    for(const auto& vbf:std::as_const(m_vbfInfoList))//对于SBL标志的文件，没有定义擦除区，对于EXE和DATA类型的文件，定义了擦除区
    {
        if(!vbf.vbfInfo.eraseBlocks.empty())
        {
            if(m_diagnoseParameter.RoutineIdDef.eraseFlashId.id<0)
                return false;
        }
    }
    return true;
}

bool MainWindow::checkCalcCrcRoutineIdValid()
{
    return m_diagnoseParameter.RoutineIdDef.checkCrcId.id>=0;
}

bool MainWindow::checkActiveBooloaderRoutineIdValid()
{
    for(const auto& vbf:std::as_const(m_vbfInfoList))//对于SBL标志的文件，定义了二级引导程序，必须定义调用函数的ID
    {
        if(vbf.vbfInfo.callAddr>0)
        {
            if(m_diagnoseParameter.RoutineIdDef.activeSecBootloaderId.id<0)
                return false;
        }
    }
    return true;
}



QList<ActivePeriodicMessage> &MainWindow::getActivePeriodicMessage()
{
    return m_activePeriodicMessageList;
}

ServiceBeforeAndAfterFlush& MainWindow::getServiceBeforeAndAfterFlush()
{
    return serviceBeforeAndAfterFlush;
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

void MainWindow::clearPrject()
{
    m_channelParameter.enable = false;
    m_channelParameter.useCanFd = false;
    m_channelParameter.aBaudrate = 0;
    m_channelParameter.aSamplePoint = 0;
    m_channelParameter.bBaudrate = 0;
    m_channelParameter.bSamplePoint = 0;
    m_diagnoseParameter.stmin = 0;
    m_diagnoseParameter.reqExtId = 0;
    m_diagnoseParameter.useCanFd = false;
    m_diagnoseParameter.blockSize = 0;
    m_diagnoseParameter.enableBrs = false;
    m_diagnoseParameter.requestId = 0;
    m_diagnoseParameter.respExtId = 0;
    m_diagnoseParameter.responseId = 0;
    m_diagnoseParameter.maxCanFdDlc = 0;
    m_diagnoseParameter.useReqExtDd = false;
    m_diagnoseParameter.useRespExtId = false;
    m_diagnoseParameter.flowControlPadding = 0;
    m_diagnoseParameter.useTransmitPadding = false;
    m_diagnoseParameter.transmitFramePadding = 0;
    m_diagnoseParameter.useFlowControlPadding = false;
    m_diagnoseParameter.enableTesterPresent = false;
    m_diagnoseParameter.unlockParamiter.userKey.clear();
    m_diagnoseParameter.unlockParamiter.unlockLevel = 0;
    m_diagnoseParameter.unlockParamiter.calcKeyDllPath.clear();
    m_diagnoseParameter.unlockParamiter.calcKeyVariant.clear();
    m_diagnoseParameter.unlockParamiter.calcKeyOption.clear();
    m_diagnoseParameter.unlockParamiter.calkKeyFromDll = false;
    programeSetting.logDir.clear();
    auto &&eculist=ui->ecugroupbox->findChildren<ECUDownloader*>();
    foreach (auto ecu, eculist) {
        ecu->setEnable(false);
        ecu->stopDownLoad();
    }
    m_vbfInfoList.clear();
    m_activePeriodicMessageList.clear();
    serviceBeforeAndAfterFlush.ServiceAfterDownload.clear();
    serviceBeforeAndAfterFlush.ServiceBeforeDownload.clear();

}

bool MainWindow::getFileToDownLoadByName(const QString &vbfPath, VBFFileInfoToDownLoad *&fileToDownLoad)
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

void MainWindow::addPeriodicMessage(const QList<ActivePeriodicMessage> &periodicMessageList)
{
    m_activePeriodicMessageList = periodicMessageList;
}



void MainWindow::on_toolButton__project_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->projectPage);
}


void MainWindow::on_toolButton_about_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->aboutPage);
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

void MainWindow::on_startAllEcu_clicked()
{
    bool erase=checkEraseRoutineIdValid();
    if(!erase)
    {
        QString str=QString("Critical,Erase Routine Id not configured!"
                              "Please config Erase Routine Routine Id in Trasmit Setting Window!");
        QMessageBox::critical(this,"Error",str);
        return;
    }
    bool active=checkActiveBooloaderRoutineIdValid();
    if(!active)
    {
        QString str=QString("Critical,Active bootloader Routine Id not configured!"
                              "Please config Active bootloader Routine Id in Trasmit Setting Window!");
        QMessageBox::critical(this,"Error",str);
        return;
    }

    bool crc=checkCalcCrcRoutineIdValid();
    if(!crc)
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


void MainWindow::on_stopAllEcu_clicked()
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

void MainWindow::on_toolButton_ActiveMessageConfig_clicked()
{
    ActiveMessageConfigDialog dialog(m_activePeriodicMessageList);
    dialog.getActivePeriodicMessageList(m_activePeriodicMessageList);
}

void MainWindow::on_toolButton_open_2_clicked()
{
    ProgrameSettingDialog pdiag(programeSetting,this);
    pdiag.exec();
}

void MainWindow::on_toolButton_open_3_clicked()
{
    AboutDialog abdiag(this);
    abdiag.exec();
}

void MainWindow::on_toolButton_configUserService_clicked()
{
    FlashingFileConfigDialog dialog(serviceBeforeAndAfterFlush);
    dialog.getFlashingConfig();
}
