#ifndef SIGNALSETTINGS_H
#define SIGNALSETTINGS_H

#include <QDialog>

namespace Ui {
class SignalSettings;
}

class SignalSettings : public QDialog
{
    Q_OBJECT

public:
    explicit SignalSettings(QWidget *parent = nullptr);
    ~SignalSettings();

private slots:
    void on_tb_addSignal_clicked();

    void on_tb_setSignal_clicked();

    void on_tb_deleteSignal_clicked();

private:
    Ui::SignalSettings *ui;
};

#endif // SIGNALSETTINGS_H
