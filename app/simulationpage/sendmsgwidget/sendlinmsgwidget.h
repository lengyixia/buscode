#ifndef SENDLINMSGWIDGET_H
#define SENDLINMSGWIDGET_H

#include <QWidget>
class LinPeriodicMessage;
class LinConfigurationWidget;

class SendLinMsgWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SendLinMsgWidget(QWidget *parent = nullptr);


private:
    QList<LinPeriodicMessage*> m_linperiodicMsgs;
    LinConfigurationWidget *m_configWidget = nullptr;
};

#endif // SENDLINMSGWIDGET_H
