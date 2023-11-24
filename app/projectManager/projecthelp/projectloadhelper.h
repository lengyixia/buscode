#ifndef PROJECTLOADHELPER_H
#define PROJECTLOADHELPER_H

#include <QString>
class MainWindow;

class ProjectLoadHelper
{
public:
    ProjectLoadHelper(MainWindow &mainWindow);

    void loadProject(const QString &path);

private:
    void loadWorkArea();
    void loadProjectInterface();
    void loadChannelMapping();
    void loadDbcPath();

    void loadnewtask();

private:
    MainWindow &m_mainWindow;
};

#endif // PROJECTLOADHELPER_H
