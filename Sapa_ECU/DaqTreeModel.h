//#pragma once
//#include "DaqEvent.h"
//#include <QAbstractItemModel>
//#include <QObject>

//class DaqTreeModel : public QAbstractItemModel
//{
//    Q_OBJECT
//public:
//    DaqTreeModel(QList<ECU::DaqEvent> &daqEventList,QObject *parent = nullptr);
//    ~DaqTreeModel();

//    QVariant data(const QModelIndex &index, int role) const override;
//    //bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
//    Qt::ItemFlags flags(const QModelIndex &index) const override;
//    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
//    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
//    QModelIndex parent(const QModelIndex &index) const override;
//    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
//    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
//    void updateData();

//private:
//    ECU::ModelPara *m_rootItem{nullptr};
//    QList<ECU::DaqEvent> &m_daqEventList;
//    QStringList m_header;
//};

#pragma once
#include "DaqEvent.h"
#include <QAbstractItemModel>
#include <QObject>

class DaqTreeModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    DaqTreeModel(QList<ECU::DaqEvent> &daqEventList,QObject *parent = nullptr);
    ~DaqTreeModel();

    QVariant data(const QModelIndex &index, int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    void updateData();
    void startResetData();
    void endResetData();

private:
    ECU::DaqTreeItem *m_rootItem{nullptr};
    QList<ECU::DaqEvent> &m_daqEventList;
    QStringList m_header;
};

