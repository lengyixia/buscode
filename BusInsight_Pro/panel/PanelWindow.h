#pragma once
#include "PanelScene.h"
//#include "panelWidget/PanelWidgetBase.h"
#include <QMainWindow>
#include "PanelWidgetBase.h"
#include <QTreeWidgetItem>
#include "projectmanager.h"
#include <QList>


using namespace WizbusPorject;
namespace Ui {
class PanelWindow;
}

class PanelWidgetBase;
class DropableGraphicsView;

class PanelWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit PanelWindow(QWidget *parent = nullptr);
    ~PanelWindow();

    const QList<PanelWidgetBase *> &getAllPanelItem()const;
    DropableGraphicsView* getPanelView() const;

private:
    Ui::PanelWindow *ui;
    QAction *m_runAct = nullptr;
    QAction *m_loadAct = nullptr;
    QAction *m_saveAct = nullptr;
    PanelScene *scene = nullptr;
    bool m_running = false;
    bool m_showing = true;
    bool m_sendingShowing = true;
    void initToolBar();
    void initDockWidget();
    void startFunc();
    void stopFunc();

private slots:
    void onRunActTriggered();
    void onLoadActTriggered();
    void on_action_Show_triggered();
    void on_action_Start_triggered();
    void on_action_Save_triggered();
    void on_action_hide_triggered();
    void on_action_Start_toggled(bool arg1);
    void on_action_Start_changed();
    void StopchangePicture();
    void setRunningMode(const bool mode);
    void on_actiontest_triggered();
};

