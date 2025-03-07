#pragma once
#include"SystemVariable.h"
#include<QAbstractTableModel>
#include<QObject>
#include<QPoint>

class SystemVariablesModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum class TableColumn:char
    {
        Variable=0,
        DataType,
        InitialValue,
        Min,
        Max,
        Location
    };
    explicit SystemVariablesModel(QObject *parent=nullptr);
    int rowCount(const QModelIndex &parent=QModelIndex{}) const override;
    int columnCount(const QModelIndex &parent=QModelIndex{}) const override;
    QVariant data(const QModelIndex &index,int role) const override;
    //bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    QVariant headerData(int section,Qt::Orientation orientation,int role=Qt::DisplayRole) const override;
    //bool insertRows(int position,int rows,const QModelIndex &index=QModelIndex{}) override;
    bool removeRows(int position,int rows,const QModelIndex &index=QModelIndex{}) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool appendRow(const SystemVariable &variable);
    SystemVariable &getData(const QModelIndex &index);

private:
    QList<SystemVariable> *m_systemVariableList{nullptr};
    const int m_columnCount{6};

};
