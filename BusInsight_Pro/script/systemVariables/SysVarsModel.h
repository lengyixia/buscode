#pragma once
#include"SysVar.h"
#include<QAbstractTableModel>
#include<QObject>
#include<QPoint>

class SysVarsModel : public QAbstractTableModel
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
    explicit SysVarsModel(QObject *parent=nullptr);
    int rowCount(const QModelIndex &parent=QModelIndex{}) const override;
    int columnCount(const QModelIndex &parent=QModelIndex{}) const override;
    QVariant data(const QModelIndex &index,int role) const override;
    QVariant headerData(int section,Qt::Orientation orientation,int role=Qt::DisplayRole) const override;
    bool removeRows(int position,int rows,const QModelIndex &index=QModelIndex{}) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool appendRow(const SysVar &variable);
    SysVar &getData(const QModelIndex &index);
    void updataPythonSrc();


private:
    QList<SysVar> *m_sysVarList{nullptr};
    const int m_columnCount{6};

};
