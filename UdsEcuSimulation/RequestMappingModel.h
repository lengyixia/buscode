#pragma once
#include<QAbstractTableModel>
#include<QObject>
#include<QPoint>

class RequestMappingModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum class TableColumn:char
    {
        Value,
        Description
    };
    static QMap<QString,QString> m_mapping;
    explicit RequestMappingModel(QObject *parent=nullptr);
    int rowCount(const QModelIndex &parent=QModelIndex{}) const override;
    int columnCount(const QModelIndex &parent=QModelIndex{}) const override;
    QVariant data(const QModelIndex &index,int role) const override;
    QVariant headerData(int section,Qt::Orientation orientation,int role=Qt::DisplayRole) const override;
    bool removeRows(int position,int rows,const QModelIndex &index=QModelIndex{}) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool appendRow(const QPair<QString,QString> &newPair);
    QPair<QString,QString> getData(const QModelIndex &index);

private:
    void initMapping();
    const int m_columnCount{2};


};
