#ifndef THERMOMETER_H
#define THERMOMETER_H

#include <QWidget>

namespace Ui {
class Thermometer;
}

class Thermometer : public QWidget
{
    Q_OBJECT

public:
    explicit Thermometer(QWidget *parent = nullptr);
    ~Thermometer();

private:
    Ui::Thermometer *ui;
};

#endif // THERMOMETER_H
