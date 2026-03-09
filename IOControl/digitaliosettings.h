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
    void on_pb_cancel_clicked();

    void on_pb_apply_clicked();

    void on_pb_save_clicked();

    void on_pb_refresh_clicked();

private:
    Ui::DigitalIoSettings *ui;
    void initPortUI();
};

#endif // DIGITALIOSETTINGS_H
