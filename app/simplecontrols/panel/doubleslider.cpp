#include "doubleslider.h"

DoubleSlider::DoubleSlider(QWidget* parent)
    : QSlider(parent)
{
    connect(this, SIGNAL(valueChanged(int)), this, SLOT(setValue(int)));

    QSlider::setRange(0, kStepCount);
    setSingleStep(0);
}

void DoubleSlider::setValue(int Value)
{
    emit doubleValueChanged(m_doubleMinium + (double)Value * m_multiplier);
}

void DoubleSlider::setValue(double value, bool blockSignal)
{
    QSlider::blockSignals(blockSignal);
    QSlider::setValue(int((value - m_doubleMinium) / m_multiplier));

    if (!blockSignal)
            emit valueChanged(value);

    QSlider::blockSignals(false);
}

void DoubleSlider::setRange(double min, double max)
{
    m_doubleMaxium = max;
    m_doubleMinium = min;
    CaculateMultiplier();
}

void DoubleSlider::setMinimum(double min)
{
    m_doubleMinium = min;
    CaculateMultiplier();
}

double DoubleSlider::minimum() const
{
    return m_doubleMinium;
}

void DoubleSlider::setMaximum(double max)
{
    m_doubleMaxium = max;
    CaculateMultiplier();
}

double DoubleSlider::maximum() const
{
    return m_doubleMaxium;
}

double DoubleSlider::value() const
{
    int value = QSlider::value();
    return m_doubleMinium + (double)value * m_multiplier;
}

void DoubleSlider::CaculateMultiplier()
{
    m_multiplier = (m_doubleMaxium - m_doubleMinium) / kStepCount;
}
