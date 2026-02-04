#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMdiSubWindow>
#include <QMdiArea>

#include "deviceconfig.h"
#include <QSettings>
#include "databasepage.h"
#include "mappingpage.h"
#include <QToolButton>
#include "msgsenderdialog.h"
#include "carconfigwindow.h"
#include "canE2eSetting/cane2e.h"
#include "PWMSetting/iopwm.h"

#include <QProxyStyle>
#include "updatedialog.h"
#include <QSharedPointer>
#include <QProcess>
/****
 * 新主页面，版本1.7.0
 *
 *
 */
class QButtonGroup;
class WorkMdiSubWindow;
class ProjectSaveHelper;
class ProjectLoadHelper;
class Log2Csv;
class SysVarTableDialog;
class pythonIDE;
class pythonConsoleWindow;
class CustomAction;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
    friend class ProjectSaveHelper;
    friend class ProjectLoadHelper;
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void slotPopMenu(const QPoint &pos);
    bool isOpenPro = false;

    void quickCreateGraphic();
    void quickCreateData();
    void quickCrateTrace();
    void quickShowDbWindow();
    void initbutton();
    pythonIDE *mgetSapyIDE() const;
    pythonConsoleWindow *mconsoleWindow() const;
    void openPorject(const QString &projectFileFullName);
    QTabWidget* getTabWidget()const;

protected:
    void closeEvent(QCloseEvent *event)override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void initAllWinNum();
    int m_diagNum = 1;
    int m_tabNum = 1;
    int m_traceNum = 1;
    int m_graphicNum = 1;
    int m_dataNum = 1;
    int m_busloadNum = 1;
    int m_logviewNum = 1;
    int m_ecuNum = 1;
    int m_sendMsgNum = 1;
    int m_replyNum = 1;
    int m_panelNum = 1;

private:
    QString getProtocolName(const QStringList &protocolList);
    WorkMdiSubWindow *createWorkWidnow(QMenu *menu,QWidget *widget,const QString &windowName,int &curWindowCount,const QSize &size = QSize(1000,700));
    void initProjectHelper();
    void addPage(int idx,const QString &name);
    void setRecentProjectAction();
    void loadRecentOpenProject();
    void saveRecentOpenProject();
    void keyPressEvent(QKeyEvent *event)override;

    bool saveProject();
    bool saveAsProject(const bool &isSaveAs=true);
    void hideToolBar(const bool& hide);
    void setLangToChinese();
    void setLangToEnglish();
    bool eventFilter(QObject *obj, QEvent *event)override;
    QToolButton *getShortCutToolButton(const QString &iconPath, const QString &text);
    void addShortCut(const QStringList shortCutList);
public slots:
    void newDefaultDiagsession();
    static void getLineNumbers(int& cannum,int& linnum);
    void initShortCuts();

private slots:
    void onLeftBtnsClicked(int idx);
    void openRecentProject(QAction *action);
    void newTraceWindow();
    void newGraphicWindow();
    void newDataWindow();
    void newCanStatisticWindow();
    void newLinStatisticWindow();
    void newEthStatisticWindow();
    void newLogViewWindow();
    void newCanEcuWindow();
    void newLinEcuWindow();
    void newFlexRayEcuWindow();
    void newEcuWindowByScript(const QString &windowType,QString &result);//windowType=CAN LIN FR
    void newMessageWindowByScript(const QString &windowType,QString &result);//windowType=CAN LIN FR
    void onAddEcuNodeByScript(const QString &simulationWindowName,
                                 const QString &channelName,
                                 const QString &nodeName,
                                 const QString &linNodeType,
                                 QString &result);//linNodeType slave or schedule
    void onAddSendMessageByScript(const QString &messgeWindowName,
                                 const QString &channelName,
                                 const QString &messageName,
                                 QString &result);//linNodeType slave or schedule
    void newEthernetWindow();
    void newCanMsgWindow();
    void newLinMsgWindow();
    void newFxrMsgWindow();
    void newReplayWindow();
    void newPanelDesigner();
    void on_mappingBtn_clicked();
    void on_loadDatabaseBtn_clicked();
    void on_hardwareBtn_clicked();
    void setCANnum(int num);
    void setLINnum(int num);
    void setFRnum(int num);
    void onAddPagebtnClicked();
    void closeTab(const int& index);
    void on_DeviceDataView_clicked();
    void slotDel();
    void reName();
    void showCustomMenu();
    void on_newProject_clicked();
    void on_openProject_clicked();
    void openProject();
    void exportProject();
    void on_logToCsvBt_clicked();
    void on_AboutInfoBt_clicked();
    void on_linDbBrowserBt_clicked();
    void on_canDbBrowserBt_clicked();
    void creatUpgradeWindow();
    void noticefyNewVersion();

    void on_checkVersionBt_clicked();
    void on_sapyide_clicked();
    void on_pythonWBtn_clicked();
    void on_diagnoseTask_clicked();
    void diagnoseTask_shortCut_clicked();
    void on_traceWBtn_clicked();
    void traceWBtn_shortCut_clicked();
    void on_graphicWBtn_clicked();
    void graphicWBtn_shortCut_clicked();
    void on_dataWBtn_clicked();
    void on_busloadWBtn_clicked();
    void busloadWBtn_shortCut_clicked();
    void on_logviewWBtn_clicked();
    void logviewWBtn_shortCut_clicked();
    void on_ecuWBtn_clicked();
    void ecuWBtn_shortCut_clicked();
    void on_sendMsgWBtn_clicked();
    void sendMsgWBtn_shortCut_clicked();
    void on_replayWBtn_clicked();
    void replayWBtn_shortCut_clicked();
    void on_panelWBtn_clicked();
    void panelWBtn_shortCut_clicked();
    void on_tileorcas_clicked(bool checked);
    void on_carConfigBt_clicked();
    void on_IOController_clicked();

    void on_saveproject_clicked();
    void on_languageBt_clicked();

    void on_openDemoBt_clicked();
	void on_toolButtonHideToolBar_clicked();
    void on_toolButtonUdsEcuSimulation_clicked();

    void on_systemVariablesBt_clicked();

    void on_addShortCut_clicked();

    void on_openIengine_clicked();

    void on_udsDownloader_clicked();

private:
    Ui::MainWindow *ui;
    QButtonGroup *m_leftBtnGroup = nullptr;
    DeviceConfig *m_devConfig = nullptr;
    CarConfigWindow *m_carconfig = nullptr;
    CanE2e *m_e2eSetting = nullptr;
    IOPWM *iocontrol = nullptr;

    Log2Csv *m_Log2Csv = nullptr;

    QMenu* m_diagMenu=nullptr;
    QMenu *m_traceMenu = nullptr;
    QMenu *m_graphicMenu = nullptr;
    QMenu *m_dataMenu = nullptr;
    QMenu *m_canSimMenu = nullptr;
    QMenu *m_statisticsMenu = nullptr;
    QMenu *m_logViewMenu = nullptr;
    QMenu *m_ecuMenu = nullptr;
    QMenu *m_sendMsgMenu = nullptr;
    QMenu *m_replayMenu = nullptr;
    QMenu *m_panelMenu = nullptr;
    QMenu* m_windowbtn=nullptr;
    QMenu* m_openProjectMenu = nullptr;
    QMenu *m_openRecent = nullptr;
    QMenu *m_saveMenu = nullptr;
    static int cannums;
    static int linnums;
    static int frnums;

    QDialog *m_interfaceDialog = nullptr;

    MappingPage *mappingpage = nullptr;
    DatabasePage *databasepage = nullptr;

    QMdiSubWindow *m_interfacemdiwindow = nullptr;
    QMdiSubWindow *m_mappingmdiwindow = nullptr;
    QMdiSubWindow *m_loaddatamdiwindow = nullptr;

    QPushButton *m_addPagebtn;
    QMenu *m_tabMenu = nullptr;
    QMdiArea *m_curMdiArea = nullptr;
    int m_clickedTabIdx;

    QThread *m_canSendThread = nullptr;
    MsgSenderDialog *m_msgsend = nullptr;

    QMenu *m_pMyMenu;

    pythonConsoleWindow *consoleWindow = nullptr;
    pythonIDE *msapyIDE = nullptr;

    ProjectLoadHelper *m_projectLoadHelper = nullptr;
    //
    UpdateDialog* upgrade=nullptr;

    QSettings *settings = NULL;
    QString curProPath;  //存储当前项目路径
    SysVarTableDialog* m_sysVarTableDialog{nullptr};
    QProcess* m_udsEcuSimulationProcess{nullptr};
    QMap<QString, QToolButton*> m_shortCutMap;
    QString lastPath;
};
#endif // MAINWINDOW_H
