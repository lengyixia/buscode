#ifndef ETHERNETPROPERTIESMODEL_H
#define ETHERNETPROPERTIESMODEL_H

#include <QAbstractTableModel>
#include "channel.h"
#include <QStandardItemModel>

class EthernetPeriodicMessage;


class EthernetPropertiesModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit EthernetPropertiesModel(const Channel &chn, QList<EthernetPeriodicMessage*> &periodicMessages, QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void setActivedMsgIdx(int idx);
    int getActivedMsgIdx() const;
    int getCurrentIdxBySigName(const QString &sigName);
    void setChannel(const Channel& ch);

private:
    void fillHeaderModel(QStandardItemModel &headerModel);;
    int m_activedMsgIdx = -1;
    QStandardItemModel m_horizontalHeaderModel;
    QStandardItemModel m_verticalHeaderModel;
    Channel m_channel;
    QList<EthernetPeriodicMessage*> &m_periodicMessages;
signals:

};

#endif // ETHERNETPROPERTIESMODEL_H
