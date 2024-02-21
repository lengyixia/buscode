#ifndef FXRSIGMODEL_H
#define FXRSIGMODEL_H

#include <QAbstractTableModel>
#include <QStandardItemModel>
class FxrPeriodicMessage;

class FxrSigModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    FxrSigModel(const QString &chnName,QList<FxrPeriodicMessage*> &fxrPeriodicMsgs,QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void setActivedMsgIdx(int idx);
    int getActivedMsgIdx() const;

private:
    void fillHeaderModel(QStandardItemModel &headerModel);

    int m_activedMsgIdx;
    QStandardItemModel m_horizontalHeaderModel;
    QStandardItemModel m_verticalHeaderModel;
    QString m_chnName;
    QList<FxrPeriodicMessage*> &m_fxrPeriodicMsgs;
};

#endif // FXRSIGMODEL_H
