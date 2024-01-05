#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>

namespace Ui {
class SettingsDialog;
}

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(int tcpport,int udpport,int loglevel,int logdest,QWidget *parent = 0);
    ~SettingsDialog();

private slots:
    void on_buttonBox_accepted();
    void on_buttonBox_rejected();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

signals:

    void userTcpPort(int port);
    void setUdpPort(int port);

    void logConfigChanged(int,int);

private:
    void saveSettings();

    Ui::SettingsDialog *ui;
};

#endif // SETTINGSDIALOG_H
