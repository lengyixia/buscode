#ifndef ACTIVEMESSAGEMODEL_H
#define ACTIVEMESSAGEMODEL_H

class ActivePeriodicMessage;

#include <QList>
#include <QAbstractTableModel>

enum ColumnType
{
    Enable, Delay, Period, FrameType, EnableBrs, MsgID, Length, Data
};

class ActiveMessageModel: public QAbstractTableModel
{
public:
    ActiveMessageModel(QList<ActivePeriodicMessage*> &activeMessageList, QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    void addNewRow(int row);

private:
    QList<ActivePeriodicMessage*> m_activeMessageList;
};

#endif // ACTIVEMESSAGEMODEL_H
