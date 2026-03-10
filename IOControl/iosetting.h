#ifndef IOSETTING_H
#define IOSETTING_H

#include <QDialog>

namespace Ui {
class IOSetting;
}

class IOSetting : public QDialog
{
    Q_OBJECT

public:
    explicit IOSetting(QWidget *parent = nullptr);
    ~IOSetting();

private slots:
    void on_pb_calibration_clicked();

    void on_pb_refresh_clicked();

    void on_pb_Apply_clicked();

private:
    Ui::IOSetting *ui;
    void queryIODevice();
};

#endif // IOSETTING_H
