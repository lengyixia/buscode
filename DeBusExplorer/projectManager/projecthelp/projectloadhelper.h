#ifndef PROJECTLOADHELPER_H
#define PROJECTLOADHELPER_H

#include <QString>
#include <QVariantMap>
class MainWindow;
class WorkMdiSubWindow;

class ProjectLoadHelper
{
public:
    ProjectLoadHelper(MainWindow &mainWindow);

public:
    bool loadProject(const QString &path);
    void makeModuleFromConfig(const QString &path);
    QString filePathToProjectName(const QString &path);

private:
    void loadWorkArea();
    void loadChannlWindow();
    void loadMappingWindow();
    void loadDatabaseWindow(const QString &proPath);
    void loadHardwareWindow();
    void loadTraceWinow();
    void loadGraphicWindow(const QString &proPath);
    void loadDataWindow(const QString &proPath);
    void loadStatisticsWindow();
    void loadLoggingWindow();
    void loadEcuWindow();
    void loadMessagesWindow();
    /// @date: 2025.06.26 change by mahg
    /// @brief:废弃不用
    // void loadCanPanelWindow();
    // void loadFxrPanelWindow();
    void loadReplayWindow();
    void loadDiagnoseWindow();
    void loadPanelWindow(const QString &proPath);
    void loadSysVar();
    void loadWorkWindowGeometry(const QVariantMap &pageMap,WorkMdiSubWindow *sub);
    // SOME/IP
    void loadSomeIpSimulationWindow(const QString &proPath);

private:
    MainWindow &m_mainWindow;
};

#endif // PROJECTLOADHELPER_H
