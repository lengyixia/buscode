#ifndef ETHERNETCONFIGURATIONWIDGET_H
#define ETHERNETCONFIGURATIONWIDGET_H

#include <QWidget>
#include "channel.h"

class EthernetPeriodicMessage;
class EthernetServiceModel;
class EthernetServiceDelegate;
class EthernetPropertiesModel;
class EthernetPropertiesDelegate;
class FieldModel;
class FieldDelegate;

namespace Ui {
class EthernetConfigurationWidget;
}

class EthernetConfigurationWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EthernetConfigurationWidget(QList<EthernetPeriodicMessage*> &m_periodicMessages, QWidget *parent = nullptr);
    ~EthernetConfigurationWidget();
    bool addMessage(const QString&, const QString &);
    void delMessage(const QString&, const QString &);
    bool switchToServer(const QString &fileName,const QString &instanceName);
    bool switchToClient(const QString &fileName,const QString &instanceName);

private slots:
    void on_msgTableView_clicked(const QModelIndex &index);

private:
    void initMsgView();
    void initPtView();
    void setSericeFromDb();
    bool configInstanceByArxml(const QString &fileName, const QString &instanceName);
    void removeInstanceByArxml(const QString &fileName, const QString &instanceName);

private:
    EthernetServiceModel *m_msgmodel = nullptr;
    EthernetServiceDelegate *m_msgdelegate = nullptr;
    FieldModel *m_PtModel = nullptr;
    FieldDelegate *m_PtDelegate = nullptr;
    bool m_active = true;
    bool isEnable=false;
    bool m_doubleClickEnabled = true;
    QList<EthernetPeriodicMessage*> &m_periodicMessages;
    Ui::EthernetConfigurationWidget *ui;

};

#endif // ETHERNETCONFIGURATIONWIDGET_H
