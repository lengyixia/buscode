#ifndef CANMSGDELEGATE_H
#define CANMSGDELEGATE_H

#include <QStyledItemDelegate>
class CanPeriodicMessage;

class CanMsgDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    CanMsgDelegate(QList<CanPeriodicMessage*> &periodicMessages,bool canSetChn,QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    //void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    //bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index) override;

private:
    QList<CanPeriodicMessage*> &m_periodicMessages;
    bool m_canSetChannel = false;
};

#endif // CANMSGDELEGATE_H
