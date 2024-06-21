#pragma once
#include "PanelWidgetBase.h"
#include <QObject>

class LightDisplay : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QString SignalName READ getSignalName WRITE setSignalName NOTIFY signalNameChanged)
    QString m_SignalName;

public:
LightDisplay();
QString getSignalName() const
{
    return m_SignalName;
}
public slots:

void mousePressEvent(QMouseEvent *event);

void setSignalName(QString SignalName)
{
    if (m_SignalName == SignalName)
        return;

    m_SignalName = SignalName;
    emit signalNameChanged(m_SignalName);
}
signals:
void signalNameChanged(QString SignalName);
};

