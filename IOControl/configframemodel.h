#ifndef CONFIGFRAMEMODEL_H
#define CONFIGFRAMEMODEL_H

#include <QAbstractTableModel>
#include <QList>
#include "configframe.h"

class ConfigFrameModel: public QAbstractTableModel
{
public:
    explicit ConfigFrameModel(QList<ConfigFrame*> &configFrames, QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    void appendNewRow(int row);
    int removeFrame(int row);

private:
    QList<ConfigFrame*> &m_configFrames;
    QList<QString> m_horizontalHeaders = {"MessageName", "ID", "Type", "Brs", "Dlc", "Length"};
};

#endif // CONFIGFRAMEMODEL_H
