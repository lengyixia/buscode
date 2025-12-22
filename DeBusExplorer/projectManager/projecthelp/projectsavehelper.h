#ifndef PROJECTSAVEHELPER_H
#define PROJECTSAVEHELPER_H
#include <QString>
#include <QObject>
#include <QMenu>
#include <QList>
#include "projectmanager.h"
#include "diagnosewindow.h"
#include "workwindowmanager.h"


class TracePage;
class GraphicWidget;
class DataWindow;
class CanStatisticsWidget;
class LinStatisticsWidget;
class EthStatisticsWidget;
class LogViewWidget;
class SimulationPage;
class SendCanMsgWidget;
class SendLinMsgWidget;
class SendFxrMsgWidget;
class SendEthernetMsgWidget;
class ReplayCanWidget;
class CanPanelWidget;
class FxrPanelWidget;
class DiagnosticWindow;
class AttriArray;
class PanelWindow;
class SomeipServerClientSettingWindow;
class MainWindow;

class ProjectSaveHelper
{
public:
    bool checkSaveProject();
    void saveProject(const QString &path,bool isExport,const bool &isSaveAs=true);

    void setMainwindow(MainWindow &mainWindow);
    MainWindow *getMainwindow();
    void switchTabPage(QMdiArea *curArea,QMdiArea *gotoArea);
    void removeWorkArea(QMdiArea *area);
    void deleteAllWorkWidget();
    void addWorkWindowInfo(int idx,QWidget *w,bool isMax,const QRect &rect);
    QList<GraphicWidget*> getGraphicList();
    QList<DataWindow*> getDataWindowList();
    QList<SendCanMsgWidget* >getCanMsgWidgetList();
    QList<SendLinMsgWidget* >getLinMsgWidgetList();
    QList<SendFxrMsgWidget* >getFxrMsgWidgetList();
    QList<SimulationPage* >getSimulationPageList();
    QList<TracePage* >getTracePageList();
    QList<SomeipServerClientSettingWindow*> getSomeipSimulationList();
    int getCanStatWindowNum() { return m_canStatisticsList.size();}
    int getLinStatWindowNum() { return m_linStatisticsList.size();}
    int getEthStatWindowNum() { return m_ethStatisticsList.size();}
    static QString getCurSavePath();
    template<typename T>
    void keepWorkWidget(T *w)
    {
        addWidget(w);
        m_workWindowManager.addWidget(w);
        QObject::connect(w,&QObject::destroyed,[this,w](){
             removeWidget(w);
             m_workWindowManager.removeWidget(w);
        });
    }

    void addSignalToGraphic(QWidget* src,const QString &winName,const QString& frameName,const QString &signalName, const QString &chnname);
    void addSignalToDataWin(QWidget* src,const QString &winName,const QString& frameName,const QString &signalName, const QString &chnname);


private:
    //将创建的QMdiSubWindow中的widget都进行保存
    void addWidget(TracePage *w);
    void addWidget(GraphicWidget *w);
    void addWidget(DataWindow *w);
    void addWidget(CanStatisticsWidget *w);
    void addWidget(LinStatisticsWidget *w);
    void addWidget(EthStatisticsWidget *w);
    void addWidget(LogViewWidget *w);
    void addWidget(SimulationPage *w);
    void addWidget(SendCanMsgWidget *w);
    void addWidget(SendLinMsgWidget *w);
    void addWidget(SendFxrMsgWidget *w);
    void addWidget(SendEthernetMsgWidget *w);
    void addWidget(ReplayCanWidget *w);
    void addWidget(DiagnoseWindow *w);
    void addWidget(PanelWindow *w);
    void addWidget(SomeipServerClientSettingWindow *w);

    void removeWidget(TracePage *w);
    void removeWidget(GraphicWidget *w);
    void removeWidget(DataWindow *w);
    void removeWidget(CanStatisticsWidget *w);
    void removeWidget(LinStatisticsWidget *w);
    void removeWidget(EthStatisticsWidget *w);
    void removeWidget(LogViewWidget *w);
    void removeWidget(SimulationPage *w);
    void removeWidget(SendCanMsgWidget *w);
    void removeWidget(SendLinMsgWidget *w);
    void removeWidget(SendFxrMsgWidget *w);
    void removeWidget(SendEthernetMsgWidget *w);
    void removeWidget(ReplayCanWidget *w);
    void removeWidget(DiagnoseWindow *w);
    void removeWidget(PanelWindow *w);
    void removeWidget(SomeipServerClientSettingWindow *w);

private:
    void initWorkAreaList();
    void saveWorkArea();
    void saveChannlWindow();
    void saveMappingWindow();
    void saveDatabaseWindow(const QString &path, bool isExport);
    void saveHardwareWindow();
    void saveTraceWinow();
    void saveGraphicWindow(const QString &path, bool isExport);
    void saveDataWindow(const QString &path, bool isExport);
    void saveStatisticsWindow();
    void saveLoggingWindow();
    void saveEcuWindow();
    void saveMessagesWindow();
    // void saveCanPanelWindow();
    // void saveFxrPanelWindow();
    void saveReplayWindow();
    void saveDiagnoseWindow();

    /// @date: 2024.07.03 change by mahg
    /// @brief:新pannel界面保存功能
    void savePanelWindow(const QString &path, bool isExport);
    void saveSysVar();
    // SOME/IP
    /// @date: 2025.05.08 change by wtf
    /// @brief: someip仿真界面保存功能
    void saveSomeIpSimulationWindow(const QString &path, bool isExport);


    void saveWorkWindowGeometry(WizbusPorject::PAttriArray &array,QWidget *w);

private:
    void clearToolBtnAction(QMenu *menu);
    void closeDialog(QDialog *d);
    bool confirmCloseProject();

private:
    MainWindow *m_mainWindow = nullptr;
    //名字以界面看到的文字命名
    QList<TracePage*> m_traceList;
    QList<GraphicWidget*> m_graphicList;
    QList<DataWindow*> m_dataList;
    QList<CanStatisticsWidget*> m_canStatisticsList;
    QList<LinStatisticsWidget*> m_linStatisticsList;
    QList<EthStatisticsWidget*> m_ethStatisticsList;

    QList<LogViewWidget*> m_loggingList;
    QList<SimulationPage*> m_ecuList;
    QList<SendCanMsgWidget*> m_sendCanMsgList;
    QList<SendLinMsgWidget*> m_sendLinMsgList;
    QList<SendFxrMsgWidget*> m_sendFxrMsgList;
    QList<SendEthernetMsgWidget*> m_sendEthMsgList;
    QList<ReplayCanWidget*> m_replayList;
    QList<DiagnoseWindow*> m_diagnoseList;
    QList<PanelWindow*> m_panelList;
    QList<SomeipServerClientSettingWindow*> m_someipList;

    WorkWindowManager m_workWindowManager;
    QList<QMdiArea*> m_workAreaList;    //按界面顺序存储area

    static QString savePath;
};

#endif // PROJECTSAVEHELPER_H
