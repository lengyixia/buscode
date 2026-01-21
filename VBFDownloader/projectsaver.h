#ifndef PROJECTSAVER_H
#define PROJECTSAVER_H

class MainWindow;
class ProjectSaver
{
public:
    explicit ProjectSaver(MainWindow& mainWindow);

private:
    MainWindow& m_mainWindow;
};

#endif // PROJECTSAVER_H
