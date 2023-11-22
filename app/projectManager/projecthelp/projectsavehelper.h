#ifndef PROJECTSAVEHELPER_H
#define PROJECTSAVEHELPER_H

#include <QString>
class MainWindow;

class ProjectSaveHelper
{
public:
    ProjectSaveHelper(MainWindow &mainWindow);

    void saveProject(const QString &path);

private:
    //void saveMainWindow();
    void saveWorkArea();
    void saveProjectInterface();
    void saveChannelMapping();
    void saveDbcPath();

private:
    MainWindow &m_mainWindow;
};

#endif // PROJECTSAVEHELPER_H
