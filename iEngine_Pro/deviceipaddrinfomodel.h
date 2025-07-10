#ifndef DEVICEIPADDRINFOMODEL_H
#define DEVICEIPADDRINFOMODEL_H

#include <QAbstractTableModel>
#include <GlobalDefine.h>

class DeviceIpAddrInfoModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit DeviceIpAddrInfoModel(QObject *parent = nullptr);

    // Header:
    QVariant headerData(int section,
                        Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    void updateModelData(QList<QPair<QString,DeviceIpAddrInfo>>& data);

private:
    QStringList colunmHeadData;
    QList<QPair<QString,DeviceIpAddrInfo>> modelData;
};

#endif // DEVICEIPADDRINFOMODEL_H
