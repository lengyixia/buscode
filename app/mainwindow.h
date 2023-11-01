#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMdiSubWindow>
#include "deviceconfig.h"
class QButtonGroup;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void newDiagsession();
    int m_diagNameNum = 0;

private slots:
    void onTopBtnsClicked(int idx);
    void onLeftBtnsClicked(int idx);
    void on_m_devbtn_clicked();

private:
    Ui::MainWindow *ui;
    QList<QMenu*> m_menuList;
    QButtonGroup *m_topBtnGroup = nullptr;
    QButtonGroup *m_leftBtnGroup = nullptr;
    DeviceConfig *m_devConfig = nullptr;

    QMenu* m_diagMenu=nullptr;
    QMdiArea *m_mdiArea = nullptr;
    int cannums = 0;
};
#endif // MAINWINDOW_H
