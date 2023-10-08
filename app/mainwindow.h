#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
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

private slots:
    void onTopBtnsClicked(int idx);
    void onLeftBtnsClicked(int idx);

private:
    Ui::MainWindow *ui;
    QList<QMenu*> m_menuList;
    QButtonGroup *m_topBtnGroup = nullptr;
    QButtonGroup *m_leftBtnGroup = nullptr;
};
#endif // MAINWINDOW_H
