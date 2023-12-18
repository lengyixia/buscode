#include "pythonConsoleWindow.h"
#include "ui_pythonConsoleWindow.h"
#include "gui/PythonQtScriptingConsole.h"
#include <QHBoxLayout>
/// @date: 2023.08.30 change by name
/// @brief:
pythonConsoleWindow::pythonConsoleWindow(PythonQtScriptingConsole *console, QWidget *parent) :
    QMainWindow(parent),
    m_console(console),
    ui(new Ui::pythonConsoleWindow)
{
    ui->setupUi(this);

    /// @date: 2023.04.23 change by laiyh
    /// @brief:设定固定的字体大小
    QFont font;
    font.setFamily("等线");
    font.setPointSize(9);
    qApp->setFont(font);

    QHBoxLayout *hlayout = new QHBoxLayout();
    hlayout->addWidget(m_console);
    this->centralWidget()->setLayout(hlayout);
}

pythonConsoleWindow::~pythonConsoleWindow()
{
    delete ui;
}

void pythonConsoleWindow::on_actionClear_triggered()
{
    m_console->clear();
}

