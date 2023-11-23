#ifndef PROJECTSAVEHELPER_H
#define PROJECTSAVEHELPER_H

#include <QString>
#include <diagnosticwindow.h>


class MainWindow;
class DiagnosticWindow;

class ProjectSaveHelper
{
public:
    ProjectSaveHelper(MainWindow &mainWindow);

    void saveProject(const QString &path);
    void saveDynamicSession(DiagnosticWindow *);

private:
    //void saveMainWindow();
    void saveWorkArea();
    void saveProjectInterface();
    void saveChannelMapping();
    void saveDbcPath();


private:
    MainWindow &m_mainWindow;

    QList<DiagnosticWindow *> m_diagnostic;

};

#endif // PROJECTSAVEHELPER_H
