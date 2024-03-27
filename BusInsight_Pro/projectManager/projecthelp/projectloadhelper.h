#ifndef PROJECTLOADHELPER_H
#define PROJECTLOADHELPER_H

#include <QString>
class MainWindow;

class ProjectLoadHelper
{
public:
    ProjectLoadHelper(MainWindow &mainWindow);

public:
    void loadProject(const QString &path);
    QString filePathToProjectName(const QString &path);

private:
    void loadWorkArea();
    void loadChannlWindow();
    void loadMappingWindow();
    void loadDatabaseWindow(const QString &proPath);
    void loadHardwareWindow();
    void loadTraceWinow();
    void loadGraphicWindow();
    void loadDataWindow();
    void loadStatisticsWindow();
    void loadLoggingWindow();
    void loadEcuWindow();
    void loadMessagesWindow();
    void loadCanPanelWindow();
    void loadFxrPanelWindow();
    void loadReplayWindow();
    void loadDiagnoseWindow();

private:
    MainWindow &m_mainWindow;
};

#endif // PROJECTLOADHELPER_H
