#ifndef LINSIGMODEL_H
#define LINSIGMODEL_H

#include <QAbstractTableModel>
#include <QStandardItemModel>
class LinPeriodicMessage;

class LinSigModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    LinSigModel(const QString &chnName,QList<LinPeriodicMessage*> &linPeriodicMsgs,QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    void setActivedMsgIdx(int idx);
    int getActivedMsgIdx() const;
    int getCurrentIdxBySigName(const QString &sigName);

    void setChnName(const QString& name){m_chnName=name;}

private:
    void fillHeaderModel(QStandardItemModel &headerModel);

    int m_activedMsgIdx = -1;
    QStandardItemModel m_horizontalHeaderModel;
    QStandardItemModel m_verticalHeaderModel;
    QString m_chnName;
    QList<LinPeriodicMessage*> &m_linPeriodicMsgs;
};

#endif // LINSIGMODEL_H
