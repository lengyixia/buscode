#ifndef PROJECTSAVER_H
#define PROJECTSAVER_H

#include <QString>
#include <QSettings>

class MainWindow;
class ProjectSaver
{
public:
    explicit ProjectSaver(MainWindow& mainWindow);

private:
    MainWindow& m_mainWindow;
    void saveVBFFiles(QSettings &settings);
    void saveUdsAndChannelParameter(QSettings &settings);
    QString m_proPath;
};

#endif // PROJECTSAVER_H
