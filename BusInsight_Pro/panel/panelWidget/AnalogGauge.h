#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class AnalogGauge;
}

class AnalogGauge : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit AnalogGauge(QWidget *parent = nullptr);
    ~AnalogGauge();

private:
    Ui::AnalogGauge *ui;

protected:
    void mousePressEvent(QMouseEvent *event) override;
};

