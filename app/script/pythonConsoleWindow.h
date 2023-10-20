#ifndef PYTHONCONSOLEWINDOW_H
#define PYTHONCONSOLEWINDOW_H

#include <QMainWindow>
#include "PythonQt.h"
/// @date: 2023.08.30 change by name
/// @brief:
namespace Ui {
class pythonConsoleWindow;
}

class PythonQtScriptingConsole;

class pythonConsoleWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit pythonConsoleWindow(PythonQtScriptingConsole *console, QWidget *parent = nullptr);
    ~pythonConsoleWindow();


private slots:
    void on_actionClear_triggered();

private:
    PythonQtScriptingConsole *m_console;
    Ui::pythonConsoleWindow *ui;

};

#endif // PYTHONCONSOLEWINDOW_H
