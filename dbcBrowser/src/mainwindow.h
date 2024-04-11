#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtWidgets>

#include "dbwindow.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    void openDbFile(const QString fileName = QString());

public slots:
    void setStatusBarText(const QString&);

protected:
    void dragEnterEvent(QDragEnterEvent *event);
    void dropEvent(QDropEvent *event);

private slots:
    void on_m_actOpen_triggered();

private:
    Ui::MainWindow *ui;

    DbWindow *createDbWindow();
    QMdiSubWindow *findDbWindow(const QString &fileName);
};

#endif // MAINWINDOW_H
