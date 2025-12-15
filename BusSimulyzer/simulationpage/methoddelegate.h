#ifndef METHODDELEGATE_H
#define METHODDELEGATE_H

#include <QItemDelegate>
class MethodItem;
class Cpp;

class MethodDelegate : public QItemDelegate
{
    Q_OBJECT
public:
    explicit MethodDelegate(QObject *parent = nullptr);
    ~MethodDelegate();

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;


signals:

};

#endif // METHODDELEGATE_H
