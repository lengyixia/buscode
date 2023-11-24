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
    void loadChannlWindow();
    void loadMappingWindow();
    void loadDatabaseWindow();
    void loadHardwareWindow();
    void loadTraceWinow();
    void loadGraphicWindow();
    void loadDataWindow();
    void loadStatisticsWindow();
    void loadLoggingWindow();
    void loadEcuWindow();
    void loadMessagesWindow();
    void loadPanelWindow();
    void loadReplayWindow();
    void loadNewTaskWindow();

private:
    MainWindow &m_mainWindow;
};

#endif // PROJECTLOADHELPER_H
