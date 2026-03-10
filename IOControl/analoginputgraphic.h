#ifndef ANALOGINPUTGRAPHIC_H
#define ANALOGINPUTGRAPHIC_H

#include <QMainWindow>
#include <QMap>

class QCPAxisRect;
class QCPGraph;
#include "Debus_Types.h"

namespace Ui {
class AnalogInputGraphic;
}

class AnalogInputGraphic : public QMainWindow
{
    Q_OBJECT

public:
    explicit AnalogInputGraphic(QWidget *parent = nullptr);
    ~AnalogInputGraphic();

private slots:

    void on_cb_range0_currentIndexChanged(int index);

    void on_cb_range1_currentIndexChanged(int index);

    void on_cb_range2_currentIndexChanged(int index);

    void on_cb_range3_currentIndexChanged(int index);

    void on_cb_range4_currentIndexChanged(int index);

    void on_cb_range5_currentIndexChanged(int index);

    void on_cb_range6_currentIndexChanged(int index);

    void on_cb_range7_currentIndexChanged(int index);

    void on_pb_control_clicked();

    void updataGraphData(c_uint64_t timeStamp, const QList<DeBusDevice::tagAIValue> &value);

private:
    Ui::AnalogInputGraphic *ui;
    void initCustomplot();
    void displayLatestData(c_uint64_t currentX);
    QList<QCPGraph*> m_graphList;
    QList<QCPAxisRect*> m_axisRectList;
    c_uint64_t m_lastX;
};

#endif // ANALOGINPUTGRAPHIC_H
