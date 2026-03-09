#ifndef ANALOGOUTPARMO_H
#define ANALOGOUTPARMO_H

#include <QDialog>

namespace Ui {
class AnalogoutParmo;
}

class AnalogoutParmo : public QDialog
{
    Q_OBJECT

public:
    explicit AnalogoutParmo(QWidget *parent = nullptr);
    ~AnalogoutParmo();

private slots:
    void on_cb_ch0mode_currentIndexChanged(int index);

    void on_cb_ch1mode_currentIndexChanged(int index);

private:
    Ui::AnalogoutParmo *ui;
};

#endif // ANALOGOUTPARMO_H
