#ifndef PROJECTLOADER_H
#define PROJECTLOADER_H

class MainWindow;
#include <QSettings>


class ProjectLoader
{
public:
    explicit ProjectLoader(MainWindow& mainWindow);
    void loadProject(const QString proPath);
    QString getLoadedProjectPath();
private:
    MainWindow &m_mainWindow;
    void loadVBFFiles(QSettings &settings);
    void loadUdsAndChannelParameter(QSettings &settings);
    void loadEcuParameter(QSettings &settings);
    void loadPeriodicMessage(QSettings &settings);
    void loadFlushConfig(QSettings &settings);
    // 程序打开默认新项目时为空，点击save弹窗让用户选择要保存的路径，之后判断该字段不为空就直接保存上次设定的路径
    QString m_proPath;
};

#endif // PROJECTLOADER_H
