#ifndef FXRMSGMODEL_H
#define FXRMSGMODEL_H

#include "channel.h"

#include <QAbstractTableModel>
#include <QStandardItemModel>
class FxrPeriodicMessage;

class FxrMsgModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    FxrMsgModel(const QString &chnName,QList<FxrPeriodicMessage *> &fxrPeriodicMsgs,bool fromEcu,QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void addNewRow(int row,bool active);
    void copyRow(int row);

    QString getMsgChnName(const QModelIndex& index);
    QString getCurMsgName(const QModelIndex& index);
public slots:
    void refresh();

private:
    void fillHeaderModel(QStandardItemModel &headerModel);

    QStandardItemModel m_horizontalHeaderModel;
    QStandardItemModel m_verticalHeaderModel;
    QString m_chnName;
    QList<FxrPeriodicMessage*> &m_fxrPeriodicMsgs;
    bool m_fromEcu;
};

#endif // FXRMSGMODEL_H
