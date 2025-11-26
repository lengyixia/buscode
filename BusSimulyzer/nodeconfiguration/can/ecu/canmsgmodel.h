#ifndef CANMSGMODEL_H
#define CANMSGMODEL_H

#include <QAbstractTableModel>
#include "channel.h"
#include <QStandardItemModel>
class CanPeriodicMessage;

//CAN消息模型
//主要功能：存储了CAN消息发送中可以修改的字段，搭配QTableView进行数据的显示
class CanMsgModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    CanMsgModel(const QString &chnName,QList<CanPeriodicMessage*> &periodicMessages,QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void addNewRow(int row,bool active,bool isenable);
    void copyRow(int row,const QModelIndex &parent = QModelIndex());

    QString getCurChnName(const QModelIndex& index);
    QString getCurMsgName(const QModelIndex& index);

public slots:
    void refresh();

private:
    void fillHeaderModel(QStandardItemModel &headerModel);

    QStandardItemModel m_horizontalHeaderModel;
    QStandardItemModel m_verticalHeaderModel;
    QString m_chnName;
    QList<CanPeriodicMessage*> &m_periodicMessages;
};

#endif // CANMSGMODEL_H
