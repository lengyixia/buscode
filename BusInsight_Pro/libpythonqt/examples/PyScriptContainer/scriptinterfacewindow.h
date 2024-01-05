#ifndef SCRIPTINTERFACEWINDOW_H
#define SCRIPTINTERFACEWINDOW_H

#include <QMainWindow>
#include <QKeyEvent>

class PyContainer;

namespace XNL_NAMESPACE {
class INetClient;
}
class BsCore;

namespace Ui {
class ScriptInterfaceWindow;
}

class ScriptInterfaceWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ScriptInterfaceWindow(QWidget *parent = nullptr);
    ~ScriptInterfaceWindow();

    void keyPressEvent(QKeyEvent *event);   //键盘按下事件
/*    void keyReleaseEvent(QKeyEvent *event);*/ //键盘松开事件

private slots:
    void outputPyLine(const QString &s);

    void on_pbLoad_clicked();

    void on_pbRun_clicked();

    void on_pbStop_clicked();

    void on_pbClear_clicked();

private:
    Ui::ScriptInterfaceWindow *ui;
    QString m_currPyFilePath;
    PyContainer *m_pyContainer{nullptr};

    XNL_NAMESPACE::INetClient *m_nc{nullptr};
    BsCore *m_bsCore{nullptr};
};

#endif // SCRIPTINTERFACEWINDOW_H
