#pragma once
#include "PanelWidgetBase.h"
#include <QObject>

class LightDisplay : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit LightDisplay(QWidget *parent = nullptr);
    ~LightDisplay(){};

private:
    static int sm_widgetCount;

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void setText(const QString &text) override;
    void addPropToEditor() override;
    void setTextColor(const QColor &textColor) override;
signals:
    void signalNameChanged(QString SignalName);
    void removeItem();
};

