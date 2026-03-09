#ifndef DIGITALIOSETTINGS_H
#define DIGITALIOSETTINGS_H

#include <QDialog>
#include <QToolButton>


namespace Ui {
class DigitalIoSettings;
}

class DigitalIoSettings : public QDialog
{
    Q_OBJECT

public:
    explicit DigitalIoSettings(QWidget *parent = nullptr);
    ~DigitalIoSettings();

private slots:
    void on_rb_normalOutput_toggled(bool checked);

    void on_rb_pwmOutput_toggled(bool checked);

    void on_pb_cancel_clicked();

    void on_pb_apply_clicked();

    void on_pb_save_clicked();

private:
    Ui::DigitalIoSettings *ui;
};

#endif // DIGITALIOSETTINGS_H
