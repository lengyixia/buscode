#ifndef CANSIGMODEL_H
#define CANSIGMODEL_H

#include <QAbstractTableModel>
#include "channel.h"
#include <QStandardItemModel>
#include "databasemanager.h"
class PeriodicMessage;

class CanSigModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum class CanSigCol {
        Name,RawValue,PhyValue,Unit,Commont,Dec,PhyStep,
        Inc,Enable,WfType,Define
    };
    CanSigModel(const Channel &chn,QList<PeriodicMessage*> &periodicMessages,QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void setActivedMsgIdx(int idx);

private:
    void fillHeaderModel(QStandardItemModel &headerModel);
    QMap<QString,Vector::DBC::Signal> getDbcSignalRef(Vector::DBC::Network *network) const;

    int m_activedMsgIdx = -1;
    QStandardItemModel m_horizontalHeaderModel;
    QStandardItemModel m_verticalHeaderModel;
    Channel m_channel;
    QList<PeriodicMessage*> &m_periodicMessages;
};

#endif // CANSIGMODEL_H
