#ifndef ANALOGINPUTGRAPHICINSTANT_H
#define ANALOGINPUTGRAPHICINSTANT_H

#include <QMainWindow>
#include "Debus_Types.h"

class QCPAxisRect;
class QCPGraph;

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
    void updataGraphData(c_uint64_t timeStamp, const QList<DeBusDevice::tagAIValue> &value);

private:
    Ui::AnalogInputGraphicInstant *ui;
    bool m_runningState = false;
    QList<QCPGraph*> m_graphList;
    QList<QCPAxisRect*> m_axisRectList;
    c_uint64_t m_lastX;
    void initCustomPlot();
    void displayLatestData(c_uint64_t currentX);
};

#endif // ANALOGINPUTGRAPHICINSTANT_H
