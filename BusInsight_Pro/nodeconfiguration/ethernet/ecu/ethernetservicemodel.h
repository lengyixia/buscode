#ifndef ETHERNETSERVICEMODEL_H
#define ETHERNETSERVICEMODEL_H

#include <QAbstractTableModel>
#include "channel.h"
#include <QStandardItemModel>

class EthernetPeriodicMessage;
class EthernetConfigurationWidget;

class EthernetServiceModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit EthernetServiceModel(QList<EthernetPeriodicMessage*> &periodicMessages,EthernetConfigurationWidget* pethWindow,QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void addNewRow(int row);
    QString getInstanceName(const QModelIndex& index);
    QString getFileName(const QModelIndex& index);

public slots:
    void refresh();

signals:
    void columnVisibilityChanged(int column, bool visible);

private:
    void fillHeaderModel(QStandardItemModel &headerModel);

    QStandardItemModel m_horizontalHeaderModel;
    QStandardItemModel m_verticalHeaderModel;
    QString m_chnName;
    QList<EthernetPeriodicMessage*> &m_periodicMessages;
    EthernetConfigurationWidget *p_ethernetWindow=nullptr;

};

#endif // ETHERNETSERVICEMODEL_H
