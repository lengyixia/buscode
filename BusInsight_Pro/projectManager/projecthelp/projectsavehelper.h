#ifndef PROJECTSAVEHELPER_H
#define PROJECTSAVEHELPER_H

#include <QString>
#include <QObject>
#include <QMenu>

#include <QList>
#include "mainwindow.h"
#include "diagnosewindow.h"

class TracePage;
class GraphicWidget;
class DataWindow;
class CanStatisticsWidget;
class LinStatisticsWidget;
class LogViewWidget;
class SimulationPage;
class SendCanMsgWidget;
class SendLinMsgWidget;
class SendFxrMsgWidget;
class ReplayCanWidget;
class CanPanelWidget;
class FxrPanelWidget;
class DiagnosticWindow;


class ProjectSaveHelper
{
public:
//    ProjectSaveHelper(MainWindow &mainWindow);

    bool newProject();
    void saveProject(const QString &path);

    void setMainwindow(MainWindow &mainWindow);
    MainWindow *getMainwindow();
    QList<GraphicWidget*> getGraphicList();
    QList<DataWindow*> getDataWindowList();
    QList<SendCanMsgWidget* >getCanMsgWidgetList();
    QList<SendFxrMsgWidget* >getFxrMsgWidgetList();
    QList<SimulationPage* >getSimulationPageList();
    QList<TracePage* >getTracePageList();
    int getCanStatWindowNum() { return m_canStatisticsList.size();}
    int getLinStatWindowNum() { return m_linStatisticsList.size();}

    template<typename T>
    void keepWorkWidget(T *w)
    {
        addWidget(w);
        QObject::connect(w,&QObject::destroyed,[this,w](){
             removeWidget(w);
        });
    }
private:
    //将创建的QMdiSubWindow中的widget都进行保存
    void addWidget(TracePage *w);
    void addWidget(GraphicWidget *w);
    void addWidget(DataWindow *w);
    void addWidget(CanStatisticsWidget *w);
    void addWidget(LinStatisticsWidget *w);
    void addWidget(LogViewWidget *w);
    void addWidget(SimulationPage *w);
    void addWidget(SendCanMsgWidget *w);
    void addWidget(SendLinMsgWidget *w);
    void addWidget(SendFxrMsgWidget *w);
    void addWidget(CanPanelWidget *w);
    void addWidget(FxrPanelWidget *w);
    void addWidget(ReplayCanWidget *w);
    void addWidget(DiagnoseWindow *w);

    void removeWidget(TracePage *w);
    void removeWidget(GraphicWidget *w);
    void removeWidget(DataWindow *w);
    void removeWidget(CanStatisticsWidget *w);
    void removeWidget(LinStatisticsWidget *w);
    void removeWidget(LogViewWidget *w);
    void removeWidget(SimulationPage *w);
    void removeWidget(SendCanMsgWidget *w);
    void removeWidget(SendLinMsgWidget *w);
    void removeWidget(SendFxrMsgWidget *w);
    void removeWidget(CanPanelWidget *w);
    void removeWidget(FxrPanelWidget *w);
    void removeWidget(ReplayCanWidget *w);
    void removeWidget(DiagnoseWindow *w);

private:
    //void saveMainWindow();
    void saveWorkArea();
    void saveChannlWindow();
    void saveMappingWindow();
    void saveDatabaseWindow();
    void saveHardwareWindow();
    void saveTraceWinow();
    void saveGraphicWindow();
    void saveDataWindow();
    void saveStatisticsWindow();
    void saveLoggingWindow();
    void saveEcuWindow();
    void saveMessagesWindow();
    void saveCanPanelWindow();
    void saveFxrPanelWindow();
    void saveReplayWindow();
    void saveDiagnoseWindow();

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
    QList<LogViewWidget*> m_loggingList;
    QList<SimulationPage*> m_ecuList;
    QList<SendCanMsgWidget*> m_sendCanMsgList;
    QList<SendLinMsgWidget*> m_sendLinMsgList;
    QList<SendFxrMsgWidget*> m_sendFxrMsgList;
    QList<CanPanelWidget*> m_canPanelList;
    QList<FxrPanelWidget*> m_fxrPanelList;
    QList<ReplayCanWidget*> m_replayList;
    QList<DiagnoseWindow*> m_diagnoseList;
};

#endif // PROJECTSAVEHELPER_H
