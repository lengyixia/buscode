#ifndef CANSIGMODEL_H
#define CANSIGMODEL_H

#include <QAbstractTableModel>
#include "channel.h"
#include <QStandardItemModel>
#include "SignalDbc.h"
#include "Network.h"
class CanPeriodicMessage;

//CAN信号模型
//主要功能：存储了CAN信号的消息，搭配QTableView进行数据的显示
class CanSigModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    CanSigModel(const Channel &chn,QList<CanPeriodicMessage*> &periodicMessages,QObject *parent = nullptr);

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
    void fillHeaderModel(QStandardItemModel &headerModel);
    QMap<QString, Vector::DBC::PSignal> getDbcSignalMap(Vector::DBC::Network *network) const;

    int m_activedMsgIdx = -1;
    QStandardItemModel m_horizontalHeaderModel;
    QStandardItemModel m_verticalHeaderModel;
    Channel m_channel;
    QList<CanPeriodicMessage*> &m_periodicMessages;
};

#endif // CANSIGMODEL_H
