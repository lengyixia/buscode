#include "fielddelegate.h"
#include "fielditem.h"
#include "fieldmodel.h"

#include <QComboBox>
#include <QSpinBox>
#include <QDebug>
#include <QLabel>

FieldDelegate::FieldDelegate(QObject *parent) : QItemDelegate(parent)
{

}

FieldDelegate::~FieldDelegate()
{

}

QWidget *FieldDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *edit = nullptr;
    FieldItem *fieldItem = static_cast<FieldItem*>(index.internalPointer());
    if (!fieldItem) return edit;
    if(index.column() != 1 || fieldItem->childCount() != 0) return edit;
    auto fieldItemType = fieldItem->getItemType();
    switch (fieldItemType)
    {
    case STRUCTURE_ELE:
    {
        auto cppSt = fieldItem->getSubElement()->subCpp;
        auto dataType = cppSt->type;
        switch (dataType)
        {
        case bool_type:
        {
            QComboBox *cbb = new QComboBox(parent);
            cbb->addItem("false");
            cbb->addItem("true");
            cbb->setCurrentText(cppSt->currntValue == 0 ? "false" : "true");
            edit = cbb;
            break;
        }
        case uint8_t_type:
        case int8_t_type:
        case uint16_t_type:
        case int16_t_type:
        case uint32_t_type:
        case int32_t_type:
        case uint64_t_type:
        case int64_t_type:
        {
            QSpinBox *spinbox = new QSpinBox(parent);
            int lowerLimit = cppSt->dataConstrs->lowerLimit, upperLimit = cppSt->dataConstrs->upperLimit;
            spinbox->setMinimum(lowerLimit);
            spinbox->setMaximum(upperLimit);
            spinbox->setValue(cppSt->currntValue);
            edit = spinbox;
            break;
        }
        case float_type:
        case double_type:
        {
            QDoubleSpinBox *spinbox = new QDoubleSpinBox(parent);
            float lowerLimit = cppSt->dataConstrs->lowerLimit, upperLimit = cppSt->dataConstrs->upperLimit;
            spinbox->setRange(lowerLimit, upperLimit);
            spinbox->setValue(cppSt->currntValue);
            edit = spinbox;
            break;
        }
        default:
            break;
        }
        break;
    }
    default:
    {
        auto cppSt = fieldItem->getCppStructure();
        auto dataType = cppSt->type;
        switch (dataType)
        {
        case bool_type:
        {
            QComboBox *cbb = new QComboBox(parent);
            cbb->addItem("false");
            cbb->addItem("true");
            cbb->setCurrentText(cppSt->currntValue == 0 ? "false" : "true");
            edit = cbb;
            break;
        }
        case uint8_t_type:
        case int8_t_type:
        case uint16_t_type:
        case int16_t_type:
        case uint32_t_type:
        case int32_t_type:
        case uint64_t_type:
        case int64_t_type:
        {
            QSpinBox *spinbox = new QSpinBox(parent);
            int lowerLimit = cppSt->dataConstrs->lowerLimit, upperLimit = cppSt->dataConstrs->upperLimit;
            spinbox->setMinimum(lowerLimit);
            spinbox->setMaximum(upperLimit);
            spinbox->setValue(cppSt->currntValue);
            edit = spinbox;
            break;
        }
        case float_type:
        case double_type:
        {
            QDoubleSpinBox *spinbox = new QDoubleSpinBox(parent);
            float lowerLimit = cppSt->dataConstrs->lowerLimit, upperLimit = cppSt->dataConstrs->upperLimit;
            spinbox->setRange(lowerLimit, upperLimit);
            spinbox->setValue(cppSt->currntValue);
            edit = spinbox;
            break;
        }
        default:
            break;
        }
    }
    }
    return edit;
}

void FieldDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index,Qt::DisplayRole);
    FieldItem *fieldItem = static_cast<FieldItem*>(index.internalPointer());
    if (!fieldItem) return;
    if(index.column() != 1 || fieldItem->childCount() != 0) return;
    auto fieldItemType = fieldItem->getItemType();
    switch (fieldItemType)
    {
    case STRUCTURE_ELE:
    {
        auto cppSt = fieldItem->getSubElement()->subCpp;
        auto dataType = cppSt->type;
        switch (dataType)
        {
        case bool_type:
        {
            QComboBox *cb = static_cast<QComboBox*>(editor);
            cb->setCurrentText(value.toInt() == 0 ? "false" : "true");
            break;
        }
        case uint8_t_type:
        case int8_t_type:
        case uint16_t_type:
        case int16_t_type:
        case uint32_t_type:
        case int32_t_type:
        case uint64_t_type:
        case int64_t_type:
        {
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(value.toInt());
            break;
        }
        case float_type:
        case double_type:
        {
            QDoubleSpinBox *spinbox = static_cast<QDoubleSpinBox*>(editor);
            spinbox->setValue(value.toFloat());
            break;
        }
        default:
            break;
        }
        break;
    }
    default:
    {
        auto cppSt = fieldItem->getCppStructure();
        auto dataType = cppSt->type;
        switch (dataType)
        {
        case bool_type:
        {
            QComboBox *cb = static_cast<QComboBox*>(editor);
            cb->setCurrentText(value.toInt() == 0 ? "false" : "true");
            break;
        }
        case uint8_t_type:
        case int8_t_type:
        case uint16_t_type:
        case int16_t_type:
        case uint32_t_type:
        case int32_t_type:
        case uint64_t_type:
        case int64_t_type:
        {
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(value.toInt());
            break;
        }
        case float_type:
        case double_type:
        {
            QDoubleSpinBox *spinbox = static_cast<QDoubleSpinBox*>(editor);
            spinbox->setValue(value.toFloat());
            break;
        }
        default:
            break;
        }
    }
    }
}

void FieldDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    FieldItem *dataItem = static_cast<FieldItem*>(index.internalPointer());
    QVariant value = static_cast<QComboBox*>(editor)->currentText();
    if(index.column() != 1 || dataItem->childCount() != 0) return QItemDelegate::setModelData(editor, model, index);
    model->setData(index, value);
}

void FieldDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
