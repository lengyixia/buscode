#ifndef BUSYINDICATOR_H
#define BUSYINDICATOR_H

#include <QWidget>

namespace Ui {
class BusyIndicator;
}

class BusyIndicator : public QWidget
{
    Q_OBJECT

public:
    explicit BusyIndicator(const QString& display,QWidget *parent = nullptr);
    ~BusyIndicator();

private:
    Ui::BusyIndicator *ui;
};

#endif // BUSYINDICATOR_H
