#pragma once
#include"PanelScene.h"
#include"panelWidget/PanelWidgetBase.h"
#include<QMainWindow>
#include<QTreeWidgetItem>

namespace Ui {
class PanelWindow;
}

class PanelWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit PanelWindow(QWidget *parent = nullptr);
    ~PanelWindow();

private:
    Ui::PanelWindow *ui;
    QAction *m_runAct = nullptr;
    QAction *m_loadAct = nullptr;
    QAction *m_saveAct = nullptr;
    PanelScene *scene = nullptr;
    //PanelWidgetBase base;

    void initToolBar();
    void initDockWidget();

private slots:
    void onRunActTriggered();
    void onLoadActTriggered();
    void on_action_Show_triggered();
    void on_treeWidget_itemPressed(QTreeWidgetItem *item, int column);
    void on_treeWidget_pressed(const QModelIndex &index);
    void on_actionClearAll_triggered();
};

