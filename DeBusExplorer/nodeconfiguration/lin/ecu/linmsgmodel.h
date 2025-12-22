#ifndef LINMSGMODEL_H
#define LINMSGMODEL_H

#include <QAbstractTableModel>
#include "channel.h"
#include <QStandardItemModel>
class LinPeriodicMessage;

class LinMsgModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    LinMsgModel(const QString &chnName,QList<LinPeriodicMessage *> &linPeriodicMsgs,bool isMaster,QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void addNewRow(int row,bool active);
    void copyRow(int row);

    QString getCurChnName(const QModelIndex& index);
    QString getCurMsgName(const QModelIndex& index);

public slots:
    void refresh();

private:
    void fillHeaderModel(QStandardItemModel &headerModel);

    QStandardItemModel m_horizontalHeaderModel;
    QStandardItemModel m_verticalHeaderModel;
    QString m_chnName;
    QList<LinPeriodicMessage*> &m_linPeriodicMsgs;
    bool m_isMaster;
};

#endif // LINMSGMODEL_H
