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

    QWidget *makeEditorData(QWidget *parent, std::shared_ptr<Cpp> &cpp,  MethodItem *item) const;
    void setEditorDataExt(QWidget *editor, QVariant value, std::shared_ptr<Cpp> &cpp) const;
    void setModelDataExt(QWidget *editor, std::shared_ptr<Cpp> &cpp, QVariant &variant) const;
    void judgeDataRange(QWidget *editor, std::shared_ptr<Cpp> &cpp, QVariant &variant, const QString &text) const;
signals:

};

#endif // METHODDELEGATE_H
