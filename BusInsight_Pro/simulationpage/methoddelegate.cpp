#include "methoddelegate.h"
#include "methoditem.h"

#include <QComboBox>

MethodDelegate::MethodDelegate(QObject *parent) : QItemDelegate(parent)
{

}

MethodDelegate::~MethodDelegate()
{

}

QWidget *MethodDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *edit = nullptr;
    MethodItem *methodItem = static_cast<MethodItem*>(index.internalPointer());
    if(!methodItem) return edit;
    if(index.column() != 1 || methodItem->childCount() != 0) return edit;
    QComboBox *cmb = new QComboBox(parent);
    if(methodItem->getCppPtr() != nullptr)
    {
        auto cpp = methodItem->getCppPtr();
        int min = cpp->dataConstrs->lowerLimit, max = cpp->dataConstrs->upperLimit;
        for(int i = min; i <= max; i++)
        {
            cmb->addItem(QString::number(i));
        }
    }
    else if(methodItem->getArgumentDataPtr() != nullptr)
    {
        auto arg = methodItem->getArgumentDataPtr();
        auto cpp = arg->cpp;
        int min = cpp->dataConstrs->lowerLimit, max = cpp->dataConstrs->upperLimit;
        for(int i = min; i <= max; i++)
        {
            cmb->addItem(QString::number(i));
        }
    }
    cmb->setCurrentText(index.model()->data(index,Qt::DisplayRole).toString());
    edit = cmb;
    return edit;

}

void MethodDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index,Qt::DisplayRole);
    MethodItem *methodItem = static_cast<MethodItem*>(index.internalPointer());
    if(index.column() != 1 || methodItem->childCount() != 0) return;
    QComboBox *cb = static_cast<QComboBox*>(editor);
    if(!cb) return;
    cb->setCurrentText(value.toString());
}

void MethodDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{

}

void MethodDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
