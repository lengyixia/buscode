#ifndef PROJECTSAVER_H
#define PROJECTSAVER_H

#include <QString>
#include <QSettings>

class MainWindow;
class ProjectSaver
{
public:
    explicit ProjectSaver(MainWindow& mainWindow);
    void saveProject(const QString &savePath);

private:
    MainWindow& m_mainWindow;
    void saveVBFFiles(QSettings &settings);
    void saveUdsAndChannelParameter(QSettings &settings);
    void saveEcuParameter(QSettings &settings);
    void savePeriodicMessage(QSettings &settings);
    void saveFlushConfig(QSettings &settings);
};

#endif // PROJECTSAVER_H
