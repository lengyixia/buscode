#ifndef PROJECTLOADER_H
#define PROJECTLOADER_H

class MainWindow;
#include <QSettings>


class ProjectLoader
{
public:
    explicit ProjectLoader(MainWindow& mainWindow)
        : m_mainWindow(mainWindow)
    {

    }
    void loadProject(const QString proPath);
    void setProjectPath(const QString &proPath);
    QString getProjectPath();

private:
    MainWindow &m_mainWindow;
    void loadVBFFiles(QSettings &settings);
    void loadUdsAndChannelParameter(QSettings &settings);
    void loadEcuParameter(QSettings &settings);
    QString m_proPath;
};

#endif // PROJECTLOADER_H
