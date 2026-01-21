#ifndef PROJECTLOADER_H
#define PROJECTLOADER_H

class MainWindow;
#include <QSettings>


class ProjectLoader
{
public:
    ProjectLoader(const ProjectLoader&) = delete;
    ProjectLoader& operator=(const ProjectLoader&) = delete;
    static ProjectLoader& getInstance(MainWindow& mainWindow)
    {
        static ProjectLoader instance(mainWindow);
        return instance;
    }
    void loadProject(const QString proPath);

private:
    explicit ProjectLoader(MainWindow& mainWindow)
        : m_mainWindow(mainWindow)
    {

    }
    MainWindow &m_mainWindow;
    void loadVBFFiles(QSettings &settings);
    void loadUdsAndChannelParameter(QSettings &settings);
    void loadEcuParameter(QSettings &settings);
    QString m_proPath;
};

#endif // PROJECTLOADER_H
