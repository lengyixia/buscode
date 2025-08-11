#pragma once
#include"PanelWidgetBase.h"
#include"projectmanager.h"
//
#include<QList>
#include<QTreeWidgetItem>
#include<QMainWindow>
#include "systemVariables/SysVarTableDialog.h"


using namespace WizbusPorject;
namespace Ui {
class PanelWindow;
}

class PanelWidgetBase;
class PanelView;
class QToolButton;

class PanelViewInfo
{
public:
    bool operator==(const PanelViewInfo& other) const;
    QString m_viewName;
    PanelView *mp_panelView{nullptr};
};

class PanelWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit PanelWindow(QWidget *parent = nullptr);
    ~PanelWindow();

    const QList<PanelViewInfo> &getPanelViewInfoList()const;
    PanelView* getPanelView() const;
    PanelView* appendPanelView(const QString &viewName);
    void cleanContent();//for load project
    int getTabSeriaNumber() const;
    void setTabSerialNumber(const int &tabSerialNumber);
    void setUserModeEnabled(const bool &designerMode);
    static QStringList sm_componentNameList;
    // radioButton按钮互斥使用
    static void establishSignalControlAssociation(QString sigName, PanelWidgetBase* panelWidget);
    static void destroySignalControlAssociation(QString sigName, PanelWidgetBase* panelWidget);
    static QList<PanelWidgetBase*> getSignalControlAssociation(QString sigName);

private:
    Ui::PanelWindow *ui;
    QAction *m_runAct = nullptr;
    QAction *m_loadAct = nullptr;
    QAction *m_saveAct = nullptr;
    bool m_running = false;
    bool m_showing = true;
    bool m_sendingShowing = true;
    void initToolBar();
    //dockwidget related
    void initDockWidget();
    void addCustomComponent(const QString &name,const ItemType &type);

    /// @date: 2024.08.23 change by jyq
    /// @brief:控制panel界面中数据开始或结束发送
    void startFunc();
    void stopFunc();

    //main tabwidget related
    void initTabwidget();
    void addTabWidgetPage(int idx,const QString &name);
    bool isTheWorkNameExist(const QString &name);
    void renameTab();
    void deleteTab();
    void deleteTabWidgetPage(int index,const QString &toBeDeletedViewName);
    int m_tabSeriaNumber{0};
    QList<PanelViewInfo> m_viewInfoList;
    PanelViewInfo *mp_currentViewInfo{nullptr};
    QMenu *m_tabMenu{nullptr};
    int m_tabPressedIndex{-1};
    bool m_isUserMode{false};
    QToolButton *mp_addTabButton{nullptr};
    QPointer<SysVarTableDialog> m_sysVarTableDialog{nullptr};
    // radioButton按钮互斥使用
    static QMap<QString, QList<PanelWidgetBase*>> m_ControlAssociatedWithSignal;

public slots:
    void onLoadCustomComponent();

private slots:
    void onRunActTriggered();
    void onLoadActTriggered();
    void on_action_Start_triggered();
    void on_action_Save_triggered();
    void on_action_hide_toggled(bool arg1);

    /// @date: 2024.08.23 change by jyq
    /// @brief:clock组件停止panel操作时，修改相应的panel界面开始结束图标
    void StopchangePicture();
    void setRunningMode(const bool mode);
    void setUserMode(const bool mode);

    /// @date: 2024.08.23 change by jyq
    /// @brief:是否显示penel中消息界面类
    void on_actiontest_triggered();
    void onTabCustomContextMenuRequested(const QPoint &pos);
    void on_tabWidget_main_currentChanged(int index);
    //void on_action_userMode_toggled(bool arg1);
    void on_treeWidget_customContextMenuRequested(const QPoint &pos);
    void on_action_userMode_triggered();
    void on_actionSystem_Variable_triggered();
};

