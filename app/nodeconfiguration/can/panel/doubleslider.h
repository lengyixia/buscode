#ifndef DOUBLESLIDER_H
#define DOUBLESLIDER_H

#include <QSlider>

static const double kStepCount = 1000.0;

class DoubleSlider : public QSlider
{
    Q_OBJECT

public:
    DoubleSlider(QWidget * parent = nullptr);

    void setRange(double min, double max);
    void setMinimum(double Min);
    double minimum() const;
    void setMaximum(double Max);
    double maximum() const;
    double value() const;
    void CaculateMultiplier();

public slots:
    void setValue(int value);
    void setValue(double value, bool blockSignal = true);

signals:
    void doubleValueChanged(double Value);

private:
    double m_multiplier = 1.0;
    double m_doubleMaxium = 0;
    double m_doubleMinium = 0;
};

#endif // DOUBLESLIDER_H
