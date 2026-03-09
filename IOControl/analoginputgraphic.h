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

    void mouseWheelTrigger(QWheelEvent *event);


private:
    Ui::AnalogInputGraphic *ui;
    QMap<QString, QCPAxisRect*> rectMap;
    QMap<QString, QCPGraph*> graphMap;
    double m_divDouble = 2;
};

#endif // ANALOGINPUTGRAPHIC_H
