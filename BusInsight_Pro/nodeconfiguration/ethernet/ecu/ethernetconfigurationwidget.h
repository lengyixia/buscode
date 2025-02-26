#ifndef ETHERNETCONFIGURATIONWIDGET_H
#define ETHERNETCONFIGURATIONWIDGET_H

#include <QWidget>
#include "channel.h"

class EthernetPeriodicMessage;
class EthernetServiceModel;
class EthernetServiceDelegate;

namespace Ui {
class EthernetConfigurationWidget;
}

class EthernetConfigurationWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EthernetConfigurationWidget(const Channel &chn, QList<EthernetPeriodicMessage*> &periodicMessages, bool ethSetChn, QWidget *parent = nullptr);
    ~EthernetConfigurationWidget();

private:
    void initMsgView(const Channel &chn, QList<EthernetPeriodicMessage*> &periodicMessages);
    void initSigView(const Channel &chn, QList<EthernetPeriodicMessage*> &periodicMessages);

private:
    QList<EthernetPeriodicMessage*> &m_periodicMessages;
    EthernetServiceModel *m_msgmodel = nullptr;
    EthernetServiceDelegate *m_msgdelegate = nullptr;
    Channel m_channel;
    bool m_ethSetChannel;
    bool m_active = true;
    bool isEnable=false;
    bool m_doubleClickEnabled = true;
    Ui::EthernetConfigurationWidget *ui;

};

#endif // ETHERNETCONFIGURATIONWIDGET_H
