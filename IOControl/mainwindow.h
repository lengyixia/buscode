#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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
    void on_tb_digitalIoput_clicked();

    void on_tb_analogInput_clicked();

    void on_tb_analogOutput_clicked();

    void on_tb_messageSettings_clicked();

    void on_tb_ioSettings_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
