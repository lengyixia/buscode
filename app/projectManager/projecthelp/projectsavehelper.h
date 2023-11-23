#ifndef PROJECTSAVEHELPER_H
#define PROJECTSAVEHELPER_H

#include <QString>

#include <diagnosticwindow.h>


#include <QList>
class MainWindow;
class TracePage;
class GraphicPage;
class DataWindow;
class BusLoadPage;
class LogViewWidget;
class SimulationPage;
class SendCanMsgWidget;
class ReplayCanWidget;
class PanelDialog;

class DiagnosticWindow;

class ProjectSaveHelper
{
public:
    ProjectSaveHelper(MainWindow &mainWindow);

    void newProject();
    void saveProject(const QString &path);
    void saveDynamicSession(DiagnosticWindow *);

    //将创建的QMdiSubWindow中的widget都进行保存
    void addWidget(TracePage *w);
    void addWidget(GraphicPage *w);
    void addWidget(DataWindow *w);
    void addWidget(BusLoadPage *w);
    void addWidget(LogViewWidget *w);
    void addWidget(SimulationPage *w);
    void addWidget(SendCanMsgWidget *w);
    void addWidget(ReplayCanWidget *w);
    void addWidget(PanelDialog *w);
    void addWidget(DiagnosticWindow *w);

private:
    //void saveMainWindow();
    void saveWorkArea();
    void saveProjectInterface();
    void saveChannelMapping();
    void saveDbcPath();


private:
    MainWindow &m_mainWindow;

    QList<DiagnosticWindow *> m_diagnostic;

private:
    void clearToolBtnAction(QToolButton *btn);
    void closeDialog(QDialog *d);
    QList<TracePage*> m_traceList;
    QList<GraphicPage*> m_graphicList;
    QList<SendCanMsgWidget*> m_sendCanMsgList;

};

#endif // PROJECTSAVEHELPER_H
