#ifndef ETHERNETCONFIGURATIONWIDGET_H
#define ETHERNETCONFIGURATIONWIDGET_H

#include <QWidget>
#include "channel.h"

class EthernetPeriodicMessage;
class EthernetServiceModel;
class EthernetServiceDelegate;
class EthernetPropertiesModel;
class EthernetPropertiesDelegate;

namespace Ui {
class EthernetConfigurationWidget;
}

class EthernetConfigurationWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EthernetConfigurationWidget(const Channel &chn, QList<EthernetPeriodicMessage*> &periodicMessages, QWidget *parent = nullptr);
    ~EthernetConfigurationWidget();

private slots:
    void on_msgTableView_doubleClicked(const QModelIndex &index);

    void on_msgTableView_clicked(const QModelIndex &index);

    void on_copyBtn_clicked();

    void on_addBtn_clicked();

    void on_delBtn_clicked();

    void on_enableBtn_clicked();

    void on_disableBtn_clicked();

    void on_findBtn_clicked();

private:
    void initMsgView(const Channel &chn, QList<EthernetPeriodicMessage*> &periodicMessages);
    void initPtView(const Channel &chn, QList<EthernetPeriodicMessage*> &periodicMessages);
    void setSericeFromDb();

private:
    QList<EthernetPeriodicMessage*> &m_periodicMessages;
    EthernetServiceModel *m_msgmodel = nullptr;
    EthernetServiceDelegate *m_msgdelegate = nullptr;
    EthernetPropertiesModel *m_PtModel = nullptr;
    EthernetPropertiesDelegate *m_PtDelegate = nullptr;
    Channel m_channel;
    bool m_active = true;
    bool isEnable=false;
    bool m_doubleClickEnabled = true;
    Ui::EthernetConfigurationWidget *ui;

};

#endif // ETHERNETCONFIGURATIONWIDGET_H
