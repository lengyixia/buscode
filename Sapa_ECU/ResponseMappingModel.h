#pragma once
#include<QAbstractTableModel>
#include<QObject>
#include<QPoint>
#include<QPointer>
#include<QTableWidgetItem>

class ResponseMappingModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum class TableColumn:char
    {
        Value,
        Description
    };
    static const QMap<int,QPair<QString,QString>> m_responseList;
    static const QMultiMap<QString,QPair<QString,QString>> m_mapping;
    explicit ResponseMappingModel(QObject *parent=nullptr);
    int rowCount(const QModelIndex &parent=QModelIndex{}) const override;
    int columnCount(const QModelIndex &parent=QModelIndex{}) const override;
    QVariant data(const QModelIndex &index,int role) const override;
    QVariant headerData(int section,Qt::Orientation orientation,int role=Qt::DisplayRole) const override;
    bool removeRows(int position,int rows,const QModelIndex &index=QModelIndex{}) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool appendRow(const QPair<QString,QString> &newPair);
    QPair<QString,QString> getData(const QModelIndex &index);
    void setRequestDataItem(const QTableWidgetItem * requestDataItem);

private:
    //void initMapping();
    const int m_columnCount{2};

    QList<QPair<QString,QString>> m_mappingResultList;
    const QTableWidgetItem * m_requestDataItem{nullptr};


};
