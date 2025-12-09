#ifndef FIELDDELEGATE_H
#define FIELDDELEGATE_H

#include <QItemDelegate>

struct Cpp;
class FieldItem;

class FieldDelegate : public QItemDelegate
{
    Q_OBJECT
public:
    explicit FieldDelegate(QObject *parent = nullptr);
   ~FieldDelegate() override;

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
};

#endif // FIELDDELEGATE_H
