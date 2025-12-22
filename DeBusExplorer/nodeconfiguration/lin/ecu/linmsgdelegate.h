#ifndef LINMSGDELEGATE_H
#define LINMSGDELEGATE_H

#include <QStyledItemDelegate>
class LinPeriodicMessage;

class LinMsgDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    LinMsgDelegate(QList<LinPeriodicMessage*> &linPeriodicMsgs,bool isMaster,bool isCustom,QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    QList<LinPeriodicMessage*> &m_linPeriodicMsgs;
    bool m_isMaster;
    bool m_isCustom;
};

#endif // LINMSGDELEGATE_H
