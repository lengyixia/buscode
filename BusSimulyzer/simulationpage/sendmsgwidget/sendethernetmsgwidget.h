#ifndef SENDETHERNETMSGWIDGET_H
#define SENDETHERNETMSGWIDGET_H

#include <QWidget>
class EthernetConfigurationWidget;
class EthernetPeriodicMessage;

class SendEthernetMsgWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SendEthernetMsgWidget(QWidget *parent = nullptr);
    QList<QString> getMessageData();
    void addNewPeriodicMessage(const QList<QString> &list);


private:
    QList<EthernetPeriodicMessage*> m_periodicMessages;
    EthernetConfigurationWidget *m_configWidget = nullptr;

};

#endif // SENDETHERNETMSGWIDGET_H
