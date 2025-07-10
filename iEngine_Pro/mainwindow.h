#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSystemTrayIcon>
#include <QCloseEvent>
#include <QTableView>
#include "userclientmanager.h"
#include <QSharedMemory>
#include <QStandardItemModel>
#include <QPointer>

struct DevExpadState{
    bool isExpade;
    QMap<QString/*BusName*/,bool> BusExpadeState;
    DevExpadState():isExpade(true),BusExpadeState(){}
    explicit DevExpadState(bool b):isExpade(b){

    }
};

class CANConnManager;
class StaServer;
class AliasDialog;
class ConnectInfoDialog;

#ifdef __linux__
struct udev;
#endif

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

public slots:
    void qsaMessageReceived(const QByteArray &msg);

signals:
    void ftdi_usbDevRemoved();
    void ftdi_usbDevPlugged();

protected:
    void changeEvent(QEvent *event)override;
    void closeEvent(QCloseEvent *event)override;
    //捕获操作系统消息
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    bool nativeEvent(const QByteArray &eventType, void *message, qintptr *result)override;
#else
    bool nativeEvent(const QByteArray &eventType, void *message, long *result)override;
#endif
    void showEvent(QShowEvent* ev)override;
	
private slots:
    void errorSetAlias(const QString&);
    void tvCustomContextMenu(const QPoint &point);
    void onSystemTrayIconClicked(QSystemTrayIcon::ActivationReason reason);
    void on_actionQuit_triggered();
    void on_actionConnect_Info_triggered();
    void on_actionAbout_triggered();
    void on_actionSettings_triggered();

    void showUpdateDevRomWindow(const QString& devname,CANCon::Connect_Type ctype);

    void refreshDeviceDisplay(PDeviceChannelInfo info);
    void refreshDisplay();

    void setLocolTcpPort(int port);

    void setLogPara(int level,int dest);

    void on_actionsync_device_Time_triggered();

    void on_actionExit_triggered();

    void on_actionDevice_Ip_Info_triggered();

private:
	void initializeTrayIcon();
    void registerWinEvent();

    Ui::MainWindow *ui;
    QSystemTrayIcon *m_trayIcon=nullptr; //管理右下角系统托盘小图标
    QMenu *m_trayIconMenu=nullptr;   //右下角图标的菜单
    QMenu *m_devMenu;
    QMenu *m_contexMenu;
    QAction *m_multiFuncAction; //多功能动作
    QAction *m_enableAction;
    CANConnManager *m_connMgr;
    UserClientManager* m_userManager;
    StaServer *m_staServer;

    QStandardItemModel* model;

    AliasDialog *m_aliasDialog;
    PDeviceChannelInfo deviceInfo=nullptr;
#ifdef __WIN32__
    HANDLE hMap=nullptr;
#elif __linux__
    int hMap=-1;
#endif
    void* pMemBuffer=nullptr;
    void creatMMapWritePort(int port);
    StaServer* creatServer(int port,bool chooseOther);
    void readLogSettings();

    /// @date: 2024.06.26 change by mahg
    /// @brief:添加状态栏动态显示功能
    QTimer* statusDisTimer;
    QPointer<ConnectInfoDialog> m_dialog;

    int logLevel;
    int logDest=0;

#ifdef __linux__
    struct udev* usbwatch=nullptr;
#endif
};

#endif // MAINWINDOW_H
