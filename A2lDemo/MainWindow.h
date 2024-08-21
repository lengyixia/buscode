#pragma once
#include"a2ltreemodel.h"
#include <QMainWindow>
#include<QPointer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE
class A2LFILE;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_action_open_triggered();

private:
    void writeOutput(const QString & showContent);
    void openProject(const QString & fullFileName);
    void readSubset();
    void initConnect();

    Ui::MainWindow *ui;
    A2LFILE *mp_a2lFile{nullptr};
    A2lTreeModel *mp_a2lTreeModel{nullptr};

protected:

};
