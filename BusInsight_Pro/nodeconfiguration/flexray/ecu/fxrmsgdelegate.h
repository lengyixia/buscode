#ifndef FXRMSGDELEGATE_H
#define FXRMSGDELEGATE_H

#include <QStyledItemDelegate>
class FxrPeriodicMessage;

class FxrMsgDelegate : public QStyledItemDelegate
{
public:
    FxrMsgDelegate(QList<FxrPeriodicMessage*> &fxrPeriodicMsgs,bool canSetChn,QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    QList<FxrPeriodicMessage*> &m_fxrPeriodicMsgs;
    bool m_canSetChannel;
};

#endif // FXRMSGDELEGATE_H
