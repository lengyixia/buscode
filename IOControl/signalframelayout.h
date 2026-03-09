#ifndef SIGNALFRAMELAYOUT_H
#define SIGNALFRAMELAYOUT_H

#include <QWidget>

namespace Ui {
class SignalFrameLayout;
}

class SignalFrameLayout : public QWidget
{
    Q_OBJECT

public:
    explicit SignalFrameLayout(QWidget *parent = nullptr);
    ~SignalFrameLayout();
    void setRowCount(int rowCount);
    void setLayout(int startBit, int signalLength);

private slots:
    void resizeEvent(QResizeEvent *event);

private:
    Ui::SignalFrameLayout *ui;
};

#endif // SIGNALFRAMELAYOUT_H
