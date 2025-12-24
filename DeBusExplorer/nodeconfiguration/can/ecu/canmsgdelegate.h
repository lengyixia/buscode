#ifndef CANMSGDELEGATE_H
#define CANMSGDELEGATE_H

#include <QStyledItemDelegate>
class CanPeriodicMessage;

//CAN消息的代理
//主要功能：配合CAN消息模型使用，方便用户操作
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
