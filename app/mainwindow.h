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

class QButtonGroup;
class CanReceiveThread;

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

private:

};

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void newDiagsession();

    int m_diagNameNum = 0;
    template <typename T> void createWorkWidnow(QWidget *parent,MyMdiArea *area,QMenu *menu,QToolButton *btn);

private slots:
    void onTopBtnsClicked(int idx);
    void onLeftBtnsClicked(int idx);

    void newTraceWindow();
    void newGraphicWindow();
    void newDataWindow();
    void newBusLoadWindow();
    void newLogViewWindow();
    void newCanSimWindow();

    void on_m_devbtn_clicked();
    void on_m_interface_clicked();
    void on_mapping_clicked();
    void on_loaddatabase_clicked();
    void getCANnum(int num);
    void on_m_addPagebtn_clicked();

    void closeTab(const int& index);
//    void subWindowAct(QMdiSubWindow* subWindow);

    void on_actionMessage_Sender_triggered();

private:
    Ui::MainWindow *ui;
    QList<QMenu*> m_menuList;
    QButtonGroup *m_topBtnGroup = nullptr;
    QButtonGroup *m_leftBtnGroup = nullptr;
    DeviceConfig *m_devConfig = nullptr;

    QMenu* m_diagMenu=nullptr;
    QMenu *m_traceMenu = nullptr;
    QMenu *m_graphicMenu = nullptr;
    QMenu *m_dataMenu = nullptr;
    QMenu *m_canSimMenu = nullptr;
    QMenu *m_busLoadMenu = nullptr;
    QMenu *m_logViewMenu = nullptr;
    MyMdiArea *m_mdiArea = nullptr;
    MyMdiArea *m_mdiArea1 = nullptr;
    int cannums = 0;

     QDialog *m_interfaceDialog = nullptr;

    InterfacePage *interfacepage = nullptr;
    MappingPage *mappingpage = nullptr;
    DatabasePage *databasepage = nullptr;

    QMdiSubWindow *m_interfacemdiwindow = nullptr;
    QMdiSubWindow *m_mappingmdiwindow = nullptr;
    QMdiSubWindow *m_loaddatamdiwindow = nullptr;

    QPushButton *m_addPagebtn;
    int curTabIndex = 0;
    QMap<QString,QWidget> map;

    CanReceiveThread *m_canRecvThread = nullptr;
    MsgSenderDialog *m_msgsend = nullptr;
};
#endif // MAINWINDOW_H
