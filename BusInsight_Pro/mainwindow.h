#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMdiSubWindow>
#include <QMdiArea>

#include "deviceconfig.h"

#include "interfacepage.h"
#include "databasepage.h"
#include "mappingpage.h"
#include <QToolButton>
#include "msgsenderdialog.h"
#include "carconfigdialog.h"
#include "carconfigwindow.h"
#include "sscreenconfigdialog.h"
#include "Log2CsvConvertor/log2csv.h"
#include <QProxyStyle>
#include "updatedialog.h"
#include <QSharedPointer>
#include "pythonConsoleWindow.h"
#include "pythonIDE.h"

class QButtonGroup;
class CanReceiveThread;
class LinReceiveThread;
class ProjectSaveHelper;
class ProjectLoadHelper;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MyMdiArea:public QMdiArea
{
    Q_OBJECT
public:
    MyMdiArea(QWidget* parent=nullptr);
    QList<QWidget*> subWidgetList;
    QList<QWidget*> m_funcitonsession;
    QMap<QWidget*,QWidget*> submap;
    QMap<int,QMap<QWidget*,QWidget*>> subfunction;
    int functionNum = 0;
//    void paintEvent(QPaintEvent *e);//重写方法
//    ~MyMdiArea();

private:

};


class Myproxystyle: public QProxyStyle
{
public:
    Myproxystyle(const QString &titleName = "");
    void drawComplexControl(QStyle::ComplexControl cc,const QStyleOptionComplex *opt,QPainter *p, const QWidget *w) const override;

private:
    QString m_titleName;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
    friend class ProjectSaveHelper;
    friend class ProjectLoadHelper;
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void slotPopMenu(const QPoint &pos);
    QMenu *m_menu = nullptr;

    QMdiSubWindow * newDiagsession(QString titleName = "Diagnostic Window");

    bool isOpenPro = false;

    void quickCreateGraphic();
    void quickCreateData();
    void initbutton();
    pythonIDE *mgetSapyIDE() const;
    pythonConsoleWindow *mconsoleWindow() const;

protected:
    void closeEvent(QCloseEvent *event);
    void resizeEvent(QResizeEvent *event);

private:
    void initAllWinNum();
    int m_diagNameNum = 1;
    int m_tabNum = 2;
    int m_traceNum = 1;
    int m_graphicNum = 1;
    int m_dataNum = 1;
    int m_busloadNum = 1;
    int m_logviewNum = 1;
    int m_ecuNum = 1;
    int m_sendmsgNum = 1;
    int m_replyNum = 1;
    int m_panelNum = 1;

private:
    QString getProtocolName(const QStringList &protocolList);
    QPair<QString,bool> getNewWindowName(const QString &windowTypeName,int curWindowCount);
    QMdiSubWindow *createWorkWidnow(QMenu *menu,QWidget *widget,const QString &windowName,int &curWindowCount);
    void initProjectHelper();
    void addPage(int idx,const QString &name);
    void setRecentProjectAction();
    void loadRecentOpenProject();
    void saveRecentOpenProject();
    void keyPressEvent(QKeyEvent *event);

    bool saveProject();
    bool saveAsProject();

public slots:
    void newDefaultDiagsession();

private slots:
    void onLeftBtnsClicked(int idx);
    void openRecentProject(QAction *action);

    void newTraceWindow();
    void newGraphicWindow();
    void newDataWindow();
    void newBusLoadWindow();
    void newLogViewWindow();
    void newCanEcuWindow();
    void newLinEcuWindow();
    void newCanMsgWindow();
    void newLinMsgWindow();
    void newReplayWindow();
    void newPanelWindow();

    void on_interfaceBtn_clicked();
    void on_mappingBtn_clicked();
    void on_loadDatabaseBtn_clicked();
    void on_hardwareBtn_clicked();

    void getCANnum(int num);
    void getLINnum(int num);
    void onAddPagebtnClicked();

    void closeTab(const int& index);
//    void subWindowAct(QMdiSubWindow* subWindow);

    void on_actionMessage_Sender_triggered();
    void on_actionCar_Config_Window_triggered();
    void on_actionOn_board_Application_triggered();


    void on_cascadeSubWindow_clicked();
    void on_tileSubWindow_clicked();
    void slotDel();

    void showCustomMenu();

    void on_projectStartBtn_clicked();

//    void on_projectStopBtn_clicked();

    void on_actionNew_Project_triggered();
    void on_actionOpen_Project_triggered();
    void on_actionSave_triggered();
    void on_actionSave_As_triggered();
    void on_actionExport_Project_triggered();
    void on_actionImport_Project_triggered();
    void on_actionExit_triggered();

    void on_actionLog2Csv_triggered();

    void on_actionabout_triggered();

    void on_actionLIN_LDF_Browser_triggered();

    void on_actionCAN_Db_Browser_triggered();

    void creatUpgradeWindow();

    void  noticefyNewVersion();


    void on_actionchinese_triggered();
    void on_actionEnglish_triggered();

    void on_actionNew_Version_triggered();

    void on_sapyide_clicked();
    void on_pythonWBtn_clicked();

    void on_newtask_clicked();
    void on_traceWBtn_clicked();
    void on_graphicWBtn_clicked();
    void on_dataWBtn_clicked();
    void on_busloadWBtn_clicked();
    void on_logviewWBtn_clicked();
    void on_ecuWBtn_clicked();
    void on_sendMsgWBtn_clicked();
    void on_replayWBtn_clicked();
    void on_panelWBtn_clicked();

private:
    Ui::MainWindow *ui;
    QButtonGroup *m_windowgroup = nullptr;
    QButtonGroup *m_leftBtnGroup = nullptr;
    DeviceConfig *m_devConfig = nullptr;
    CarConfigWindow *m_carconfig = nullptr;
    SScreenConfigDialog *m_sscreenConfigDialog = nullptr;
    Log2Csv *m_Log2Csv = nullptr;

    QMenu* m_diagMenu=nullptr;
    QMenu *m_traceMenu = nullptr;
    QMenu *m_graphicMenu = nullptr;
    QMenu *m_dataMenu = nullptr;
    QMenu *m_canSimMenu = nullptr;
    QMenu *m_busLoadMenu = nullptr;
    QMenu *m_logViewMenu = nullptr;
    QMenu *m_ecuMenu = nullptr;
    QMenu *m_sendMsgMenu = nullptr;
    QMenu *m_replayMenu = nullptr;
    QMenu *m_panelMenu = nullptr;
    MyMdiArea *m_mdiArea = nullptr;
    MyMdiArea *m_mdiArea1 = nullptr;
    QMenu* m_windowbtn=nullptr;
    int cannums = 0;
    int linnums = 0;

    QDialog *m_interfaceDialog = nullptr;

    InterfacePage *interfacepage = nullptr;
    MappingPage *mappingpage = nullptr;
    DatabasePage *databasepage = nullptr;

    QMdiSubWindow *m_interfacemdiwindow = nullptr;
    QMdiSubWindow *m_mappingmdiwindow = nullptr;
    QMdiSubWindow *m_loaddatamdiwindow = nullptr;

    QPushButton *m_addPagebtn;
    QMap<QString,QWidget> map;

    QThread *m_canSendThread = nullptr;
    CanReceiveThread *m_canRecvThread = nullptr;
    LinReceiveThread *m_linRecvThread = nullptr;
    MsgSenderDialog *m_msgsend = nullptr;

    QMenu *m_pMyMenu;

    pythonConsoleWindow *consoleWindow = nullptr;
    pythonIDE *msapyIDE = nullptr;

    //项目保存与加载
   // ProjectSaveHelper *m_projectSaveHelper = nullptr;

    ProjectLoadHelper *m_projectLoadHelper = nullptr;

    //
    UpdateDialog* upgrade=nullptr;

    QSettings *settings = NULL;

    QLabel* logoLabel=nullptr;


};
#endif // MAINWINDOW_H
