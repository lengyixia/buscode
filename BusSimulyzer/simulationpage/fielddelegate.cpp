#include "fielddelegate.h"
#include "fielditem.h"
#include <QLineEdit>


FieldDelegate::FieldDelegate(QObject *parent)
{

}

FieldDelegate::~FieldDelegate()
{

}

QWidget *FieldDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *delegateEdit{nullptr};
    FieldItem *objFieldItem{static_cast<FieldItem*>(index.internalPointer())};
    if (!objFieldItem)
        return delegateEdit;
    auto itemtype{objFieldItem->getItemType()};
    auto cppStruct{objFieldItem->getinternalCppStruct()};
    if (!cppStruct)
        return delegateEdit;
    auto compumethod{cppStruct->computhed};
    if (!compumethod)
        return delegateEdit;
    auto compuCategory{compumethod->category};
    if (compuCategory != TextTable_Type)
    {

    }
    switch (itemtype) {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto datatype{cppStruct->type};
        switch (datatype) {
        case type_bool:
        case type_uint8_t:
        case type_uint16_t:
        case type_uint32_t:
        case type_uint64_t:
        {
            QLineEdit *edit{new QLineEdit};
            edit->setText(QString::number((c_uint64_t)cppStruct->currntValue));
            delegateEdit = edit;
        }
        case type_int8_t:
        case type_int16_t:
        case type_int32_t:
        case type_int64_t:
        {
            QLineEdit *edit{new QLineEdit};
            edit->setText(QString::number((c_int64_t)cppStruct->currntValue));
            delegateEdit = edit;
        }
        case type_float:
        {
            QLineEdit *edit{new QLineEdit};
            edit->setText(QString::number((float)cppStruct->currntValue));
            delegateEdit = edit;
        }
        case type_double:
        {
            QLineEdit *edit{new QLineEdit};
            edit->setText(QString::number((double)cppStruct->currntValue));
            delegateEdit = edit;
        }
        default:
            break;
        }

    }
    }
}

void FieldDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{

}

void FieldDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{

}

void FieldDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{

}
