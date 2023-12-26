#ifndef LINSIGDELEGATE_H
#define LINSIGDELEGATE_H

#include <QStyledItemDelegate>
class LinPeriodicMessage;

class LinSigDelegate : public QStyledItemDelegate
{
public:
    LinSigDelegate(QList<LinPeriodicMessage*> &linPeriodicMsgs,QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    QList<LinPeriodicMessage*> &m_linPeriodicMsgs;
};

#endif // LINSIGDELEGATE_H
