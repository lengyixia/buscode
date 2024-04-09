#ifndef DELTAMODEL_H
#define DELTAMODEL_H

#include <QAbstractTableModel>

#include "libqtdbc/inc/DBC.h"

class DeltaModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit DeltaModel(QObject *parent = 0);
    void setNetwork(Vector::DBC::Network *network) {m_pNetwork = network;}
    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

private:
    Vector::DBC::Network *m_pNetwork;
};


#endif // DELTAMODEL_H
