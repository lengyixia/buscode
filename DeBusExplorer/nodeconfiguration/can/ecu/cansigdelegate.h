#ifndef CANSIGDELEGATE_H
#define CANSIGDELEGATE_H

#include <QStyledItemDelegate>
#include <sstream>
#include <iomanip>
class CanPeriodicMessage;

//CAN信号的代理
//主要功能：配合CAN信号模型使用，方便用户操作
class CanSigDelegate : public QStyledItemDelegate
{
public:
    CanSigDelegate(QList<CanPeriodicMessage*> &periodicMessages,QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

    int getDecimalPlaces(double factor) const;

private:
    QList<CanPeriodicMessage*> &m_periodicMessages;
};

#endif // CANSIGDELEGATE_H
