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
    QWidget* makeEditorData(QWidget *parent, std::shared_ptr<Cpp> &cpp, FieldItem *item) const;
    void setEditorDataExt(QWidget *editor, QVariant value, std::shared_ptr<Cpp> &cpp) const;
    void setModelDataExt(QWidget *editor, std::shared_ptr<Cpp> &cpp, QVariant &variant) const;
    void judgeDataRange(QWidget *editor, std::shared_ptr<Cpp> &cpp, QVariant &variant, const QString &text) const;
};

#endif // FIELDDELEGATE_H
