#ifndef SENDCANMSGWIDGET_H
#define SENDCANMSGWIDGET_H

#include <QWidget>
class CanConfigurationWidget;
class PeriodicMessage;

class SendCanMsgWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SendCanMsgWidget(QWidget *parent = nullptr);

    QList<QString> getMessageData();
    void addNewPeriodicMessage(const QList<QString> &list);

private:
    QList<PeriodicMessage*> m_periodicMessages;
    CanConfigurationWidget *m_configWidget = nullptr;
};

#endif // SENDCANMSGWIDGET_H
