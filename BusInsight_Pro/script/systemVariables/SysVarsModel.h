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
    explicit SysVarsModel(const quint8 &filterState,QObject *parent=nullptr);
    int rowCount(const QModelIndex &parent=QModelIndex{}) const override;
    int columnCount(const QModelIndex &parent=QModelIndex{}) const override;
    QVariant data(const QModelIndex &index,int role) const override;
    QVariant headerData(int section,Qt::Orientation orientation,int role=Qt::DisplayRole) const override;
    bool removeRows(int position,int rows,const QModelIndex &index=QModelIndex{}) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool appendRow(const SysVar &variable);
    SysVar &getData(const QModelIndex &index);
    static void updataPythonSrc();
    void setFilter(const quint8 &filterState);//0:no filter;1:filter string;2:only string

private:
    void updateFilteredList();
    QList<SysVar> *m_sysVarList{nullptr};
    QList<SysVar*> m_stringSysVarList;
    QList<SysVar*> m_otherSysVarList;
    const int m_columnCount{6};
    quint8 m_filterState{0};//0:no filter;1:filter string;2:only string

};
