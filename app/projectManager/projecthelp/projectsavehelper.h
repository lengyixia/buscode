#ifndef PROJECTSAVEHELPER_H
#define PROJECTSAVEHELPER_H

#include <QString>

#include <diagnosticwindow.h>
#include <ServiceTreeItem.h>
#include "appsingleton.h"

#include <QList>
class MainWindow;
class TracePage;
class GraphicPage;
class DataWindow;
class BusLoadPage;
class LogViewWidget;
class CanSimulationPage;
class LinSimulationPage;
class SendCanMsgWidget;
class ReplayCanWidget;
class CanPanelWidget;
class DiagnosticWindow;


class ProjectSaveHelper
{
public:
//    ProjectSaveHelper(MainWindow &mainWindow);

    void newProject();
    void saveProject(const QString &path);

    //将创建的QMdiSubWindow中的widget都进行保存
    void addWidget(TracePage *w);
    void addWidget(GraphicPage *w);
    void addWidget(DataWindow *w);
    void addWidget(BusLoadPage *w);
    void addWidget(LogViewWidget *w);
    void addWidget(CanSimulationPage *w);
    void addWidget(LinSimulationPage *w);
    void addWidget(SendCanMsgWidget *w);
    void addWidget(CanPanelWidget *w);
    void addWidget(ReplayCanWidget *w);
    void addWidget(DiagnosticWindow *w);

    void removeWidget(TracePage *w);
    void removeWidget(GraphicPage *w);
    void removeWidget(DataWindow *w);
    void removeWidget(BusLoadPage *w);
    void removeWidget(LogViewWidget *w);
    void removeWidget(CanSimulationPage *w);
    void removeWidget(LinSimulationPage *w);
    void removeWidget(SendCanMsgWidget *w);
    void removeWidget(CanPanelWidget *w);
    void removeWidget(ReplayCanWidget *w);
    void removeWidget(DiagnosticWindow *w);

    void setMainwindow(MainWindow &mainWindow);
    MainWindow *getMainwindow();
    QList<GraphicPage*> getGraphicList();
    QList<DataWindow*> getDataWindowList();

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
    void saveReplayWindow();
    void saveNewTaskWindow();

private:
    MainWindow *m_mainWindow = nullptr;

private:
    void clearToolBtnAction(QPushButton *btn);
    void closeDialog(QDialog *d);
    //名字以界面看到的文字命名
    QList<TracePage*> m_traceList;
    QList<GraphicPage*> m_graphicList;
    QList<DataWindow*> m_dataList;
    QList<BusLoadPage*> m_statisticsList;
    QList<LogViewWidget*> m_loggingList;
    QList<CanSimulationPage*> m_canEcuList;
    QList<LinSimulationPage*> m_linEcuList;
    QList<SendCanMsgWidget*> m_messagesList;
    QList<CanPanelWidget*> m_canPanelList;
    QList<ReplayCanWidget*> m_replayList;
    QList<DiagnosticWindow*> m_newtaskList;

    QList<ServiceTreeItem *> pGroupItemList;
    GroupServiceObject *groupService;
    quint8 serviceId;
    quint32 requestId;
    quint32 responseId;
    QByteArray rawData;
};

#endif // PROJECTSAVEHELPER_H
