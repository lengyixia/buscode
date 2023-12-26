#ifndef CANSIGDELEGATE_H
#define CANSIGDELEGATE_H

#include <QStyledItemDelegate>
class PeriodicMessage;

class CanSigDelegate : public QStyledItemDelegate
{
public:
    CanSigDelegate(QList<PeriodicMessage*> &periodicMessages,QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    QList<PeriodicMessage*> &m_periodicMessages;
};

#endif // CANSIGDELEGATE_H
