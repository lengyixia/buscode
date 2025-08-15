#ifndef ETHERNETSERVICEDELEGATE_H
#define ETHERNETSERVICEDELEGATE_H

#include <QStyledItemDelegate>
#include "ethernetperiodicmessage.h"

class EthernetServiceDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit EthernetServiceDelegate(QList<EthernetPeriodicMessage*> &periodicMessages,QObject *parent = nullptr);
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
signals:

};

#endif // ETHERNETSERVICEDELEGATE_H
