#ifndef MAINWINDOW_H
#define MAINWINDOW_H

class PyContainer;

#include <QMainWindow>

class ScriptInterfaceWindow;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionScripting_Interface_triggered();

private:
    Ui::MainWindow *ui;
    PyContainer *m_pyContainer{nullptr};;
    QSharedPointer<PyContainer> m_pyContainerPtr;
    ScriptInterfaceWindow *m_scriptInterfaceWindow{nullptr};;
};

#endif // MAINWINDOW_H
