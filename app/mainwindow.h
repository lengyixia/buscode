#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMdiSubWindow>
#include "deviceconfig.h"

#include "interfacepage.h"
#include "databasepage.h"
#include "mappingpage.h"
class QButtonGroup;
class CanReceiveThread;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void newDiagsession();

    int m_diagNameNum = 0;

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
    QMenu *m_busLoadMenu = nullptr;
    QMenu *m_logViewMenu = nullptr;
    QMenu *m_canSimMenu = nullptr;
    QMdiArea *m_mdiArea = nullptr;
    int cannums = 0;

    QDialog *m_interfaceDialog = nullptr;

    InterfacePage *interfacepage = nullptr;
    MappingPage *mappingpage = nullptr;
    DatabasePage *databasepage = nullptr;

    CanReceiveThread *m_canRecvThread = nullptr;
};
#endif // MAINWINDOW_H
