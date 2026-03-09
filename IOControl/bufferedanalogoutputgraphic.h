#ifndef BUFFEREDANALOGOUTPUTGRAPHIC_H
#define BUFFEREDANALOGOUTPUTGRAPHIC_H

#include <QMainWindow>

namespace Ui {
class BufferedAnalogOutputGraphic;
}

class BufferedAnalogOutputGraphic : public QMainWindow
{
    Q_OBJECT

public:
    explicit BufferedAnalogOutputGraphic(QWidget *parent = nullptr);
    ~BufferedAnalogOutputGraphic();

private slots:
    void on_cb_range0_currentIndexChanged(int index);

    void on_cb_range1_currentIndexChanged(int index);

    void on_cb_range2_currentIndexChanged(int index);

    void on_cb_range3_currentIndexChanged(int index);

    void mouseWheelTrigger(QWheelEvent *event);

    void on_cb_mode0_currentIndexChanged(int index);

    void on_cb_mode1_currentIndexChanged(int index);

    void on_cb_mode2_currentIndexChanged(int index);

    void on_cb_mode3_currentIndexChanged(int index);

private:
    Ui::BufferedAnalogOutputGraphic *ui;
    void initCustomPlot();
};

#endif // BUFFEREDANALOGOUTPUTGRAPHIC_H
