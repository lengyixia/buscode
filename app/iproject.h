#ifndef IPROJECT_H
#define IPROJECT_H

#include <QDialog>
#include <QAction>
#include <QThread>
#include <QStandardItemModel>
#include <QSignalMapper>
//#include "simulationwindow.h"
//#include "simulationview.h"
//#include "iconfig.h"
//#include "xblock.h"
//#include "projectconfigdialog.h"
//#include "connectdialog.h"
//#include "hal.h"
#include "project.h"


/// @date: 2023.08.30 change by name
/// @brief:

class MainWindow;
class MdiWindow;
class XFrameDispatcher;
class ProjectConfigDialog;
class DeviceConfig;
class QMdiSubWindow;
class XDialogDbcNodeSelect;
class XDialogDbcMsgSelect;
class XDialogDbcSignalSelect;
class XDialogLdfNodeSelect;
class XDialogLdfMsgSelect;
class XDialogLdfSignalSelect;
class XDialogFibexMsgSelect;
class XDialogFibexSignalSelect;
class XDialogFibexNodeSelect;
class XDialogAllSignalSelect;
class MsgSenderDialog;
class UpgradeDialog;
class Remote;
class Diagnostics;
class TestDiag;
class SScreenConfigDialog;
class DevTraceDialog;
class AscLogToCsvDialog;
class LogViewWindow;
class CarConfigWindow;
class DiagnosticWindow;
class UpdateDialog;
class pythonIDE;
class pythonConsoleWindow;
class UDSClient;
class UdsServiceObject;
class ServiceObject;
class DataBaseManager;
class ChannelSelDialog;
class StatisticsDialog;


enum {
    OLD_HW_VER,
    NEW_HW_LOW,
    NEW_HW_HIGH_OK,
    NEW_HW_HIGH_FA
};

class subWindowAction :public QAction
{
    Q_OBJECT

public:
    int windowType;
    subWindowAction(int t):QAction(Q_NULLPTR) {windowType = t;}
    int getWindowType() {return windowType;}
    ~subWindowAction(){}

};

class IProject final :public Project
{
    Q_OBJECT
private:
    QString m_fileName;
    int m_currentTab = 0;   //the bus type

//    Iconfig *iconf = nullptr;

    QThread *m_dispatcherThread = nullptr;
    XFrameDispatcher *m_dispatcher = nullptr;
//    ConnectDialog *m_connectDialog = nullptr;
    DeviceConfig *m_deviceConfigDialog = nullptr;
    MsgSenderDialog *m_dialogMsgSender = nullptr;
    UpgradeDialog *m_dialogUpgrade = nullptr;
    SScreenConfigDialog *m_sscreenConfigDialog = nullptr;
    DevTraceDialog *m_devTraceDialog = nullptr;
    LogViewWindow *m_logView = nullptr;
    DiagnosticWindow *m_diagnosticWindow = nullptr;
    pythonConsoleWindow *m_consoleWindow = nullptr;
    UpdateDialog *m_updateDialog = nullptr;
    pythonIDE *sapyIDE = nullptr;
    CarConfigWindow *m_carConfigWindow = nullptr;
    Remote *m_remote = nullptr;
    QString m_devVersion;
    QString m_currentSN;

    unsigned char ids[32]= {0,};
    int hwReady = 0;
    int hwMode = 0;
    int nextAuto = 0;
    void setLight(int s);
    void dumpHwMode();
    void startDispatcherWorker();
    void stopDispatcherWorker();

public:
    IProject(QWidget*, const QString &f);
    ~IProject();

    XDialogDbcNodeSelect *m_dbcnodeSelectDialog = nullptr;
    XDialogDbcMsgSelect *m_dbcmsgSelectDialog = nullptr;
    XDialogDbcSignalSelect *m_dbcsignalSelectDialog = nullptr;
    XDialogLdfSignalSelect *m_ldfSignalSelectDialog = nullptr;
    XDialogLdfMsgSelect *m_ldfMsgSelectDialog = nullptr;
    XDialogLdfNodeSelect *m_ldfNodeSelectDialog = nullptr;
    XDialogFibexNodeSelect *m_fibexNodeSelectDialog = nullptr;
    XDialogFibexMsgSelect *m_fibexMsgSelectDialog = nullptr;
    XDialogFibexSignalSelect *m_fibexSignalSelectDialog = nullptr;
    XDialogAllSignalSelect *m_allSignalSelectDialog = nullptr;
    ProjectConfigDialog *m_projectConfigDialog = nullptr;
    ChannelSelDialog *m_channelSelDialog = nullptr;
    StatisticsDialog *m_canStatisticsDialog = nullptr;  //can统计窗口（显示负载率）

    void showConf();
    void showDeviceConfigDialog();
    void showConnectDialog();
    void showDialogSScreen();
    void showDevTraceDialog();
    void showLogConvertDialog();
    void showLogViewWindow();
    void showDiagnosticWindow();
    void showUpdateDialog();
    void showCarConfigWindow();
    void showCanStatisticsDialog();
    void execChannelSelDialog(int page,QString &chnName);
    void createUpdateWindow(MainWindow *w);
    void createSapyIDE(MainWindow *w);
    void createConsoleWindow(MainWindow *w);
    int saveConf(bool isLocationTobeIndicated = false);
    int showSaveBox();
    void exportProject(const QString &dirName);
    void closeProject();

    void closeProjectnew();
    void tabChanged(int ni); // only implement 50%
    void testF(int);
//	void arrageAllWindows(int);
    XFrameDispatcher *getDispatcher() {return m_dispatcher;}
//    QList<MdiWindow *> *getMdiWindowList(int i){return &mdiWindowList[i];}
//    void updateMainWindowBusList(const IntStringPairList &infInfoList, QString pname)
//    {
//        emit updateBusList(infInfoList, pname);
//    }

//    IniNode &getConf(QString name) {return iconf->getConf(name);}

//    void notifyRxFrameToXblock(QStringList &, QStringList &, FrameDataWrapper &fdWrapper);
//    void notifyTxFrameToXblock(QStringList &, QStringList &, FrameDataWrapper &fdWrapper);
//    void notifyFrameToRoot(int bus, FrameDataWrapper &fdWrapper, bool rx);
//    void notifyFrameToScheduleBlock(int bus, FrameDataWrapper &fdWrapper, bool rx);
    unsigned char allocXbId();
    void freeXbId(unsigned char id){ids[id / 8] &= ~(1 << (id % 8));}
//    bool isNullProject(){return (iconf->getAbsolutePath().isEmpty() ? true :false);}
//    QString getAbsolutePath() {return iconf->getAbsolutePath();}
    int findWinType(QString, QString&);
    int renameWinName(QString, QString, QString);
    int renameWinName(QString, QString);
    MainWindow *getMw() {return reinterpret_cast<MainWindow *>(mw);}
//    double getLogSizePerFile() {return getConf(ProjectConfigDialog::global)[ProjectConfigDialog::sizeperfile]().toDouble();}
//    int getLogMsgPerFile() {return getConf(ProjectConfigDialog::global)[ProjectConfigDialog::msgperfile]().toInt();}
//    int getMsgPerTrace() {return getConf(ProjectConfigDialog::global)[ProjectConfigDialog::msgpertrace]().toInt();}
//    int getLogMsgFiles() {return getConf(ProjectConfigDialog::global)[ProjectConfigDialog::logfiles]().toInt();}
    void setAction(int s, int type = 0);
//    void configHW() {m_connectDialog->exec();}
//    int getHwReady() {return hwReady;}
//    int isConfModified() {return iconf->isModified();}
//    void setConfModify(int s) {iconf->setModify(s);}
#ifdef DIAGNOSTIC_SUPPORT
    Diagnostics *getDiagnostics() {return dag;}
#endif
    void startProject();
    void startProjectnew();
    void handleFrame(const QByteArray &);
    void initDialogUpgrade();
    void setUpgradeFilePath(QString filePath);
    void initDialogMsgSender();
//    void sendFrame(const XBusFrame *frame);
    void initRemote();
    void initDiagnostics();
    bool isHWcanAdvanced() {return hwMode == NEW_HW_HIGH_OK;}
    int currentTab() const {return m_currentTab;}

    QString getFileName() const;

    const QString &devVersion() const;

    void updateDevVersion(QString);
    void updateCurrentSN(QString);

    pythonIDE *getSapyIDE() const;
    pythonConsoleWindow *consoleWindow() const;

    //diagnostic window interfaces, used by bscore now
    UDSClient* getUDSClient();
    UdsServiceObject* getServiceObjectByName(const QString& serviceName);
    void updateDiagWidget(ServiceObject* service);
    void diagSettingIsotp();
    void connectSignalAboutChannel();

public slots:
//    void addWindowList(MdiWindow *w);
//    void delFromWindowList(MdiWindow *w);
//    void firstWindow();
//    void updateDeviceList(QStringList dl) {m_connectDialog->updateDeviceList(dl);}
//    void updateDeviceConnState(const QString &devName, bool isConnected);
//    void updateChnTypeConnState(const QList<Channel> &chnList);
//    void verifyHW(int, int);
//    void updateCurrentDevice(const QString &arg1);

signals:
//	void sigTabChanged(Vector::DBC::File *, int);

//	void opAction(subWindowAction *, int);
//    void updateBusList(const IntStringPairList &infInfoList, QString);
    void modifyWinName(QString, QString);
    void rootDevNameUpdate(const QString &);
    void showMessage(QString);
    void sigActionStart();
    void sigActionStop();
    void addMdi(QMdiSubWindow *w);
    void updateUploadProgress(double rate);
    void updatecv(QString);
    void upgradeTimeoutSig();
    void reConDev(const QString &);
    void devConnectStateChanged(bool isConnected);
    void devConfigIsotpUpdated();
};

#endif // DIALOGROOT_H
