#ifndef ANALOGINPUT_H
#define ANALOGINPUT_H

#include <QDialog>

namespace Ui {
class AnalogInput;
}

class AnalogInput : public QDialog
{
    Q_OBJECT

public:
    explicit AnalogInput(QWidget *parent = nullptr);
    ~AnalogInput();

private slots:
    void on_rb_bufferMode_toggled(bool checked);

    void on_rb_instantMode_toggled(bool checked);

    void on_pb_apply_clicked();

    void on_pb_cancel_clicked();

private:
    Ui::AnalogInput *ui;
};

#endif // ANALOGINPUT_H
