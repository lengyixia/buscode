#ifndef ANALOGINPUTGRAPHICINSTANT_H
#define ANALOGINPUTGRAPHICINSTANT_H

#include <QMainWindow>

namespace Ui {
class AnalogInputGraphicInstant;
}

class AnalogInputGraphicInstant : public QMainWindow
{
    Q_OBJECT

public:
    explicit AnalogInputGraphicInstant(QWidget *parent = nullptr);
    ~AnalogInputGraphicInstant();

private slots:
    void on_pb_control_clicked();

private:
    Ui::AnalogInputGraphicInstant *ui;
    bool m_runningState = false;
};

#endif // ANALOGINPUTGRAPHICINSTANT_H
