#ifndef ETHERNETSERVICEDELEGATE_H
#define ETHERNETSERVICEDELEGATE_H

#include <QStyledItemDelegate>

class EthernetPeriodicMessage;

class EthernetServiceDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit EthernetServiceDelegate(QList<EthernetPeriodicMessage*> &periodicMessages,QObject *parent = nullptr);

signals:

};

#endif // ETHERNETSERVICEDELEGATE_H
