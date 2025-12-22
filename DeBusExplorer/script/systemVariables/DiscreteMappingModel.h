#pragma once
#include"SysVar.h"
#include<QAbstractTableModel>
#include<QObject>
#include<QPoint>
#include<QPair>
#include<QList>

class DiscreteMappingModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum class TableColumn:char
    {
        Name=0,
        Value
    };
    explicit DiscreteMappingModel(QList<QPair<QString,double>> &discreteMapping,QObject *parent=nullptr);
    int rowCount(const QModelIndex &parent=QModelIndex{}) const override;
    int columnCount(const QModelIndex &parent=QModelIndex{}) const override;
    QVariant data(const QModelIndex &index,int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    QVariant headerData(int section,Qt::Orientation orientation,int role=Qt::DisplayRole) const override;
    bool removeRows(int position,int rows,const QModelIndex &index=QModelIndex{}) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool appendRow(const QString &name,const double &value);


private:
    QList<QPair<QString,double>> *m_discreteMapping{nullptr};

};
