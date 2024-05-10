#include "CheckBoxDelegate.h"
#include <QCheckBox>

CheckBoxDelegate::CheckBoxDelegate(QObject *parent):QStyledItemDelegate(parent)
{
}

QWidget *CheckBoxDelegate::createEditor(QWidget *parent,
                                        const QStyleOptionViewItem &option,
                                        const QModelIndex &index) const
{
    QCheckBox *editor = new QCheckBox(parent);
    return editor;
}

void CheckBoxDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    auto data{index.model()->data(index, Qt::EditRole).toBool()};
    auto checkBox{static_cast<QCheckBox*>(editor)};
    if(data)
    {
       checkBox->setCheckState(Qt::Checked);
    }
    else
    {
        checkBox->setCheckState(Qt::Unchecked);
    }
}

void CheckBoxDelegate::setModelData(QWidget *editor,
                                    QAbstractItemModel *model,
                                    const QModelIndex &index) const
{
    auto checkBox{static_cast<QCheckBox*>(editor)};
    if(checkBox->checkState()==Qt::Checked)
    {
       model->setData(index, true, Qt::EditRole);
    }
    else
    {
        model->setData(index, false, Qt::EditRole);
    }

}

void CheckBoxDelegate::updateEditorGeometry(QWidget *editor,
                                            const QStyleOptionViewItem &option,
                                            const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}

