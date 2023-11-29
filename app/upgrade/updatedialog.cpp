#include "updatedialog.h"
#include "ui_updateDialog.h"
#include <QDebug>
#include "app_version.h"
#include <QProcess>
#include <QDir>
#include <QPixmap>
#include <QDesktopServices>
#include "ChangeLogDialog.h"
#include "Updater.h"
#include <windows.h>
#include <Tlhelp32.h>
#include "appconfig.h"
#include <QNetworkConfigurationManager>

UpdateDialog::UpdateDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UpdateDialog)
{
    /// @date: 2023.04.10 change by laiyh
    /// @brief:隐藏标题栏？图标
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    ui->setupUi(this);
    ui->lbBusInsightCurrentVersion->setText(Core::Constants::APP_VERSION_LONG);
    m_simpleUpdater = QSimpleUpdater::getInstance();
    connect(m_simpleUpdater, &QSimpleUpdater::checkingFinished, this, &UpdateDialog::updateInfo);
    connect(m_simpleUpdater, &QSimpleUpdater::downloadFinished, this, &UpdateDialog::downloadFinished);
    connect(m_simpleUpdater, &QSimpleUpdater::networkReplyError, this, &UpdateDialog::networkReplayError);
    m_simpleUpdater->setDownloaderEnabled(jsonUrl, true);
    connect(ui->lbBusInsightChangeLog1, &QLabel::linkActivated, this, &UpdateDialog::showBusInsightLog);
    connect(ui->lbBusInsightChangeLog2, &QLabel::linkActivated, this, &UpdateDialog::showBusInsightLog);
    connect(ui->lbWizbusChangeLog1, &QLabel::linkActivated, this, &UpdateDialog::showWizbusLog);
    connect(ui->lbWizbusChangeLog2, &QLabel::linkActivated, this, &UpdateDialog::showWizbusLog);
    connect(ui->lbLink, &QLabel::linkActivated, this, &UpdateDialog::jumpToWeb);

}

void UpdateDialog::checkForUpdates()
{
    m_simpleUpdater->checkForUpdates(jsonUrl);
}

UpdateDialog::~UpdateDialog()
{
    delete ui;
}

void UpdateDialog::updateBusInsightUpdateInfo(const QString &url)
{
    QString busInightLatestVer = m_simpleUpdater->getLatestVersion(url, softWareType[0]);
    if (url == jsonUrl) {
       ui->lbBusInsightLastestVersion->setText(busInightLatestVer);
    }
    if (compare(busInightLatestVer, QString(Core::Constants::APP_VERSION_LONG)) &&
        !m_newVersionList.contains(softWareType[0])) {
        m_simpleUpdater->setUpdateAvailable(url, softWareType[0], true);
        m_newVersionList.append(softWareType[0]);
        ui->pbBusinsightUpdate->setEnabled(true);
        QStringList  changeLog= m_simpleUpdater->getChangelog(jsonUrl, softWareType[0]).split("\n");;
        QString text1,text2;
        if (changeLog.size() >=2) {
            text1 = changeLog[0];
            text2 = changeLog[1] + " <a href = www.sapaauto.com>...View More</a>";
        } else {
            text1 = changeLog[0] + " <a href = www.sapaauto.com>...View More</a>";
            text2 = "";
        }
        ui->lbBusInsightChangeLog1->setText(text1);
        ui->lbBusInsightChangeLog2->setVisible(true);
        ui->lbBusInsightChangeLog2->setText(text2);
        if (text2.isEmpty())
            ui->lbBusInsightChangeLog2->setVisible(false);
    }
}

void UpdateDialog::showBusInsightLog()
{
    if (m_changeLogDialog != nullptr) {
        delete m_changeLogDialog;
        m_changeLogDialog = nullptr;
    }
    m_changeLogDialog = new ChangeLogDialog(true, m_simpleUpdater->getChangelog(jsonUrl, softWareType[0]), this);
    m_changeLogDialog->show();
}

void UpdateDialog::showWizbusLog()
{
    if (m_changeLogDialog != nullptr) {
        delete m_changeLogDialog;
        m_changeLogDialog = nullptr;
    }
    m_changeLogDialog = new ChangeLogDialog(false, m_simpleUpdater->getChangelog(jsonUrl, softWareType[m_devIndex]), this);
    m_changeLogDialog->show();
}

void UpdateDialog::updateWIZBUSUpdateInfo(const QString &url)
{
    QString WIZBUSLatestVer = m_simpleUpdater->getLatestVersion(url, softWareType[m_devIndex]);
    if (url == jsonUrl) {
       ui->lbWizbusLastestVersion->setText(WIZBUSLatestVer);
    }
    if (m_devIndex != -1) {
        QString wizbusLastestVer = m_simpleUpdater->getLatestVersion(url, softWareType[m_devIndex]);
        if (compare(wizbusLastestVer, m_devVersion)) {
            m_simpleUpdater->setUpdateAvailable(url, softWareType[m_devIndex], true);
            m_newVersionList.append(softWareType[m_devIndex]);
            ui->pbWizbusUpdate->setEnabled(true);
            QStringList  changeLog= m_simpleUpdater->getChangelog(jsonUrl, softWareType[m_devIndex]).split("\r\n");
            QString text1,text2;
            if (changeLog.size() >=2) {
                text1 = changeLog[0];
                text2 = changeLog[1] + " <a href = www.sapaauto.com>...View More</a>";
            } else {
                text1 = changeLog[0] + " <a href = www.sapaauto.com>...View More</a>";
                text2 = "";
            }
            ui->lbWizbusChangeLog1->setText(text1);
            ui->lbWizbusChangeLog2->setVisible(true);
            ui->lbWizbusChangeLog2->setText(text2);
            if (text2.isEmpty())
                ui->lbWizbusChangeLog2->setVisible(false);
        }
    }
}

void UpdateDialog::updateNewProductText(const QString &filepath)
{
    QFile file(filepath);
    if(!file.open(QIODevice::ReadOnly))
        return;

    QString text = file.readAll();
    ui->lbIntroduction->setText(text);

}

void UpdateDialog::downloadFinished(const QString &url, const QString &filepath)
{
    if (url != jsonUrl)
        return;
    if (filepath.endsWith(".zip") || filepath.endsWith(".rar")) {
        QString unCompressDirPath = QFileInfo(filepath).path() + "/" + QFileInfo(filepath).fileName().split('.').at(0);
        QString unComPressFilePath;
        QProcess process;
        QString program = "7z.exe";
        QStringList args;
        args<<"x"<<filepath<<"-o"+unCompressDirPath;
        process.start(program, args);
        process.waitForFinished(2000);
        process.close();
        QDir dir(unCompressDirPath);
        if (!dir.exists())
            return;
        dir.setFilter(QDir::Files);
        QFileInfoList list = dir.entryInfoList();
        if (list.size() == 0)
            return;
        unComPressFilePath = list[0].filePath();
        if (unComPressFilePath.endsWith(".exe")) {
            QProcess::startDetached(unComPressFilePath);
            killCurrentProcess();
        } else if (unComPressFilePath.endsWith(".phex")) {

        }
    } else if (filepath.endsWith(".png") ||
               filepath.endsWith(".jpg") ||
               filepath.endsWith(".jpeg")) {
        ui->lbNewProduct->setPixmap(QPixmap(filepath).scaled(300,300));
        m_simpleUpdater->startDownload(jsonUrl, "NewProductIntroduction");
    } else if (filepath.endsWith(".txt")) {
        updateNewProductText(filepath);
    }
}

void UpdateDialog::networkReplayError(bool error) {
    m_isNetworkError = error;
}

void UpdateDialog::updateInfo(const QString &url)
{
    m_newVersionList.clear();
    updateBusInsightUpdateInfo(url);
    if (m_devIndex != -1) {
        updateWIZBUSUpdateInfo(url);
    }

    bool isScaned = true;
    for(auto &elem:m_newVersionList) {
        if (elem.contains("BusInsight")){
//            if (appconfig.m_busInsightVersion != m_simpleUpdater->getLatestVersion(jsonUrl, elem))
                isScaned = false;
        }else if (elem.contains("5242")) {
//            if (appconfig.m_5242Version != m_simpleUpdater->getLatestVersion(jsonUrl, elem))
                isScaned = false;
        } else if (elem.contains("5252")) {
//            if (appconfig.m_5252Version != m_simpleUpdater->getLatestVersion(jsonUrl, elem))
                isScaned = false;
         } else if (elem.contains("5262")) {
//            if (appconfig.m_5262Version != m_simpleUpdater->getLatestVersion(jsonUrl, elem))
                isScaned = false;
         } else if (elem.contains("5884")) {
//            if (appconfig.m_5884Version != m_simpleUpdater->getLatestVersion(jsonUrl, elem))
                isScaned = false;
         } else if (elem.contains("5612")) {
//            if (appconfig.m_5612Version != m_simpleUpdater->getLatestVersion(jsonUrl, elem))
                isScaned = false;
         }
    }
    if (!m_newVersionList.isEmpty() && this->isHidden() && !isScaned) {
        emit newVersionNotify();
    }

//    QString picPath = appconfig.m_newProductPicturePath;
//    QString filePath = appconfig.m_newProductIntroductionPath;
//    QString version = appconfig.m_newProductionVersion;
//    QDir dir_temp;
//    if (!picPath.isEmpty() && !filePath.isEmpty() &&
//        dir_temp.exists(picPath) && dir_temp.exists(filePath) &&
//        !compare(m_simpleUpdater->getNewProduct(jsonUrl).version, version)) {
//        m_isFileExist = true;
//        ui->lbNewProduct->setPixmap(QPixmap(picPath).scaled(300,300));
//        updateNewProductText(filePath);
//        ui->lbLink->setText("<a href = " + m_simpleUpdater->getNewProduct(jsonUrl).openUrl + ">View More</a>");
//    }

//ensure that download once product information when check finished;
    if (!m_isFileExist) {
        m_simpleUpdater->startDownload(jsonUrl, "NewProductPicture");
        m_isFileExist = true;
    }
}

void UpdateDialog::on_pbBusinsightUpdate_clicked()
{

    m_simpleUpdater->startDownload(jsonUrl, softWareType[0]);
}

void UpdateDialog::openUpdateDialog()
{
    this->show();
}

void UpdateDialog::updateDevVersion(QString devVersion)
{
    if (devVersion.contains(":")) {
        m_devVersion = devVersion.mid(devVersion.indexOf(':') + 1).simplified();
    } else {
        m_devVersion = devVersion;
    }
    ui->lbWizbusCurrentVersion->setText(m_devVersion);
    if (devVersion != "No Device" && m_currentSN != -1 && !m_isNetworkError)
        updateInfo(jsonUrl);
}

void UpdateDialog::updateCurSNAndDevIdx(QString SN)
{
    m_currentSN = SN;
    QString feature = SN.mid(2,2);
    if (feature == "6A") {                  //5242
        m_devIndex = 1;
    } else if (feature == "7A") {           //5252
        m_devIndex = 2;
    } else if (feature == "5A") {           //5262
        m_devIndex= 3;
    } else if (feature == "8A") {           //5884
        m_devIndex= 4;
    } else if (feature == "8B") {           //5612
        m_devIndex = 5;
    } else {
        m_devIndex = -1;
    }
    if (m_devIndex != -1) {
//        qInfo()<<"设备类型"<<softWareType[m_devIndex];
        ui->lbWizbusChangeLog1->setText("No NetWork!");
        ui->lbWizbusLastestVersion->setText("No NetWork!");
    } else {
        ui->lbWizbusChangeLog1->setText("No Device!");
        ui->pbWizbusUpdate->setEnabled(false);
        ui->lbWizbusLastestVersion->setText("No Device!");
    }
}

void simplifyVersion(QString &v)
{
    if (!v.front().isNumber()) {
        v = v.mid(1);
    }
    if (!v.at(v.size()-1).isNumber()) {
        v = v.mid(0, v.size() - 1);
    }
}

bool UpdateDialog::compare(QString newV, QString oldV)
{
   if (newV.isEmpty())
        return false;
   if (oldV.isEmpty())
        return true;
   QString newBeatSuffix, oldBeatSuffix;
   if (newV.contains("beat")) {
       newBeatSuffix = newV.split("-beat").at(1);
       newV = newV.split("-beat").at(0);
   }
   if (oldV.contains("beat")) {
       oldBeatSuffix = oldV.split("-beat").at(1);
       oldV = oldV.split("-beat").at(0);
   }
   int i;
   for (i = 0; i < newV.size(); i++) {
       if (newV[i].isDigit())
           break;
   }
   newV = newV.mid(i);
   for (i = 0; i < oldV.size(); i++) {
       if (oldV[i].isDigit())
           break;
   }
   oldV = oldV.mid(i);
   if (newV == oldV) {
       if (oldBeatSuffix.isEmpty() && !newBeatSuffix.isEmpty()) {
           return false;
       } else if (newBeatSuffix.toInt() > oldBeatSuffix.toInt()) {
           return true;
       } else if (!oldBeatSuffix.isEmpty() && newBeatSuffix.isEmpty()) {
           return true;
       }
   }
   simplifyVersion(newV);
   simplifyVersion(oldV);
//   qInfo()<<"newV"<<newV;
//   qInfo()<<"oldV"<<oldV;
   QStringList versionsX = newV.split(".");
   QStringList versionsY = oldV.split(".");

   int count = qMin(versionsX.count(), versionsY.count());

   for (int i = 0; i < count; ++i)
   {
      int a = QString(versionsX.at(i)).toInt();
      int b = QString(versionsY.at(i)).toInt();

      if (a > b)
         return true;

      else if (b > a)
         return false;
   }
   return false;
}

void UpdateDialog::on_pbWizbusUpdate_clicked()
{
    if (m_devIndex != -1)
        m_simpleUpdater->startDownload(jsonUrl, softWareType[m_devIndex]);
}

void UpdateDialog::showEvent(QShowEvent *event)
{
   if (m_isNetworkError) {
       checkForUpdates();
   }
}

void UpdateDialog::writeCurVer()
{

}

void UpdateDialog::killCurrentProcess() {
    qApp->exit(0);
}

void UpdateDialog::jumpToWeb(const QString url) {
    QDesktopServices::openUrl(url);
}



