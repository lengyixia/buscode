#ifndef ANALOGINPUTGRAPHIC_H
#define ANALOGINPUTGRAPHIC_H

#include <QMainWindow>
#include <QMap>

class QCPAxisRect;
class QCPGraph;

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

private:
    Ui::AnalogInputGraphic *ui;
    void initCustomplot();
};

#endif // ANALOGINPUTGRAPHIC_H
