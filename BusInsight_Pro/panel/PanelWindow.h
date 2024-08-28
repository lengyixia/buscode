#pragma once
#include"PanelWidgetBase.h"
#include"projectmanager.h"
//
#include<QList>
#include<QTreeWidgetItem>
#include<QMainWindow>

using namespace WizbusPorject;
namespace Ui {
class PanelWindow;
}

class PanelWidgetBase;
class PanelView;

class PanelWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit PanelWindow(msgType type,QWidget *parent = nullptr);
    ~PanelWindow();

    const QList<PanelWidgetBase *> &getAllPanelItem()const;
    PanelView* getPanelView() const;

private:
    Ui::PanelWindow *ui;
    QAction *m_runAct = nullptr;
    QAction *m_loadAct = nullptr;
    QAction *m_saveAct = nullptr;
    bool m_running = false;
    bool m_showing = true;
    bool m_sendingShowing = true;
    void initToolBar();
    void initDockWidget();

    /// @date: 2024.08.23 change by jyq
    /// @brief:控制panel界面中数据开始或结束发送
    void startFunc();
    void stopFunc();

private slots:
    void onRunActTriggered();
    void onLoadActTriggered();
    void on_action_Start_triggered();
    void on_action_Save_triggered();
    void on_action_hide_triggered();

    /// @date: 2024.08.23 change by jyq
    /// @brief:clock组件停止panel操作时，修改相应的panel界面开始结束图标
    void StopchangePicture();
    void setRunningMode(const bool mode);

    /// @date: 2024.08.23 change by jyq
    /// @brief:是否显示penel中消息界面类
    void on_actiontest_triggered();


};

