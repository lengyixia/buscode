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
    auto fieldItemType = fieldItem->getItemType();
    switch (fieldItemType)
    {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    {
        auto cppType = fieldItem->getCppStructure();
        auto type = cppType->type;
        switch (type)
        {
        case bool_type:
        {
            bool tmpVal = fieldItem->getDataExt(cppType).toBool();
            QSpinBox *sp = new QSpinBox(parent);
            sp->setMinimum(0);
            sp->setMinimum(1);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = fieldItem->getDataExt(cppType).toUInt();
            QSpinBox *sp = new QSpinBox(parent);
            uint8_t lowerLimit = cppType->dataConstrs->lowerLimit;
            uint8_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = fieldItem->getDataExt(cppType).toInt();
            QSpinBox *sp = new QSpinBox(parent);
            int8_t lowerLimit = cppType->dataConstrs->lowerLimit;
            int8_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = fieldItem->getDataExt(cppType).toUInt();
            QSpinBox *sp = new QSpinBox(parent);
            uint16_t lowerLimit = cppType->dataConstrs->lowerLimit;
            uint16_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = fieldItem->getDataExt(cppType).toInt();
            QSpinBox *sp = new QSpinBox(parent);
            int16_t lowerLimit = cppType->dataConstrs->lowerLimit;
            int16_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = fieldItem->getDataExt(cppType).toUInt();
            QSpinBox *sp = new QSpinBox(parent);
            uint32_t lowerLimit = cppType->dataConstrs->lowerLimit;
            uint32_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = fieldItem->getDataExt(cppType).toInt();
            QSpinBox *sp = new QSpinBox(parent);
            int32_t lowerLimit = cppType->dataConstrs->lowerLimit;
            int32_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = fieldItem->getDataExt(cppType).toULongLong();
            QSpinBox *sp = new QSpinBox(parent);
            uint64_t lowerLimit = cppType->dataConstrs->lowerLimit;
            uint64_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = fieldItem->getDataExt(cppType).toLongLong();
            QSpinBox *sp = new QSpinBox(parent);
            int64_t lowerLimit = cppType->dataConstrs->lowerLimit;
            int64_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case float_type:
        {
            float tmpVal = fieldItem->getDataExt(cppType).toFloat();
            float lowerLimit = cppType->dataConstrs->lowerLimit;
            float upperLimit = cppType->dataConstrs->upperLimit;
            QDoubleSpinBox *cbSpinBox = new QDoubleSpinBox(parent);
            cbSpinBox->setMinimum(lowerLimit);
            cbSpinBox->setMaximum(upperLimit);
            cbSpinBox->setDecimals(2);
            cbSpinBox->setValue(tmpVal);
            break;

        }
        case double_type:
        {
            double tmpVal = fieldItem->getDataExt(cppType).toDouble();
            double lowerLimit = cppType->dataConstrs->lowerLimit;
            double upperLimit = cppType->dataConstrs->upperLimit;
            QDoubleSpinBox *cbSpinBox = new QDoubleSpinBox(parent);
            cbSpinBox->setMinimum(lowerLimit);
            cbSpinBox->setMaximum(upperLimit);
            cbSpinBox->setDecimals(3);
            cbSpinBox->setValue(tmpVal);
            break;
        }
        default:
        {
            break;
        }
        }
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto subEle = fieldItem->getSubElement();
        auto cppType = subEle->subCpp;
        auto type = cppType->type;
        switch (type)
        {
        case bool_type:
        {
            bool tmpVal = fieldItem->getDataExt(cppType).toBool();
            QSpinBox *sp = new QSpinBox(parent);
            sp->setMinimum(0);
            sp->setMaximum(1);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = fieldItem->getDataExt(cppType).toUInt();
            QSpinBox *sp = new QSpinBox(parent);
            uint8_t lowerLimit = cppType->dataConstrs->lowerLimit;
            uint8_t upperLimit = cppType->dataConstrs->upperLimit;
            qDebug() << lowerLimit << upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = fieldItem->getDataExt(cppType).toInt();
            QSpinBox *sp = new QSpinBox(parent);
            int8_t lowerLimit = cppType->dataConstrs->lowerLimit;
            int8_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = fieldItem->getDataExt(cppType).toUInt();
            QSpinBox *sp = new QSpinBox(parent);
            uint16_t lowerLimit = cppType->dataConstrs->lowerLimit;
            uint16_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = fieldItem->getDataExt(cppType).toInt();
            QSpinBox *sp = new QSpinBox(parent);
            int16_t lowerLimit = cppType->dataConstrs->lowerLimit;
            int16_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = fieldItem->getDataExt(cppType).toUInt();
            QSpinBox *sp = new QSpinBox(parent);
            uint32_t lowerLimit = cppType->dataConstrs->lowerLimit;
            uint32_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            qDebug() << lowerLimit << upperLimit;
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = fieldItem->getDataExt(cppType).toInt();
            QSpinBox *sp = new QSpinBox(parent);
            int32_t lowerLimit = cppType->dataConstrs->lowerLimit;
            int32_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = fieldItem->getDataExt(cppType).toULongLong();
            QSpinBox *sp = new QSpinBox(parent);
            uint64_t lowerLimit = cppType->dataConstrs->lowerLimit;
            uint64_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = fieldItem->getDataExt(cppType).toLongLong();
            QSpinBox *sp = new QSpinBox(parent);
            int64_t lowerLimit = cppType->dataConstrs->lowerLimit;
            int64_t upperLimit = cppType->dataConstrs->upperLimit;
            sp->setMinimum(lowerLimit);
            sp->setMaximum(upperLimit);
            sp->setValue(tmpVal);
            edit = sp;
            break;
        }
        case float_type:
        {
            float tmpVal = fieldItem->getDataExt(cppType).toFloat();
            float lowerLimit = cppType->dataConstrs->lowerLimit;
            float upperLimit = cppType->dataConstrs->upperLimit;
            QDoubleSpinBox *cbSpinBox = new QDoubleSpinBox(parent);
            cbSpinBox->setMinimum(lowerLimit);
            cbSpinBox->setMaximum(upperLimit);
            cbSpinBox->setDecimals(2);
            cbSpinBox->setValue(tmpVal);
            break;

        }
        case double_type:
        {
            double tmpVal = fieldItem->getDataExt(cppType).toDouble();
            double lowerLimit = cppType->dataConstrs->lowerLimit;
            double upperLimit = cppType->dataConstrs->upperLimit;
            QDoubleSpinBox *cbSpinBox = new QDoubleSpinBox(parent);
            cbSpinBox->setMinimum(lowerLimit);
            cbSpinBox->setMaximum(upperLimit);
            cbSpinBox->setDecimals(3);
            cbSpinBox->setValue(tmpVal);
            break;
        }
        default:
        {
            break;
        }
        }
        break;
    }
    case VECTOR_ELE1:
    {
        int vectorSize = fieldItem->getVectorSize();
        auto cppType = fieldItem->getCppStructure();
        QSpinBox *sp = new QSpinBox(parent);
        auto maxSize = cppType->vectorMaxSize;
        sp->setRange(0, maxSize);
        sp->setValue(vectorSize);
        edit = sp;
        break;
    }
    default:
    {
        break;
    }
    }
    return edit;
}

void FieldDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index, Qt::EditRole);
    FieldItem *fieldItem = static_cast<FieldItem*>(index.internalPointer());
    if (!fieldItem) return;
    auto fieldItemType = fieldItem->getItemType();
    switch (fieldItemType)
    {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    {
        auto cppType = fieldItem->getCppStructure();
        auto type = cppType->type;
        switch (type)
        {
        case bool_type:
        {
            bool tmpVal = value.toBool();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = value.toUInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = value.toInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = value.toUInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case int16_t_type:
        {
            uint16_t tmpVal = value.toInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = value.toUInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = value.toInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = value.toULongLong();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = value.toLongLong();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case float_type:
        {
            float tmpVal = value.toFloat();
            QDoubleSpinBox *sp = static_cast<QDoubleSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;

        }
        case double_type:
        {
            double tmpVal = value.toDouble();
            QDoubleSpinBox *sp = static_cast<QDoubleSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;;
        }
        default:
        {
            break;
        }
        }
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto subEle = fieldItem->getSubElement();
        auto cppType = subEle->subCpp;
        auto type = cppType->type;
        switch (type)
        {
        case bool_type:
        {
            bool tmpVal = value.toBool();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = value.toUInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = value.toInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = value.toUInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case int16_t_type:
        {
            uint16_t tmpVal = value.toInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = value.toUInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            qDebug() << "tmpVal" << tmpVal;
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = value.toInt();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = value.toULongLong();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = value.toLongLong();
            QSpinBox *sp = static_cast<QSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;
        }
        case float_type:
        {
            float tmpVal = value.toFloat();
            QDoubleSpinBox *sp = static_cast<QDoubleSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;

        }
        case double_type:
        {
            double tmpVal = value.toDouble();
            QDoubleSpinBox *sp = static_cast<QDoubleSpinBox*>(editor);
            sp->setValue(tmpVal);
            break;;
        }
        default:
        {
            break;
        }
        }
        break;
    }
    case VECTOR_ELE1:
    {
        QString valueStr = value.toString();
        int index = valueStr.lastIndexOf('.');
        int vectorSize = valueStr.mid(index + 1, valueStr.size()).toInt();
        auto cppType = fieldItem->getCppStructure();
        QSpinBox *sp = static_cast<QSpinBox*>(editor);
        sp->setValue(vectorSize);
        break;
    }
    default:
    {
        break;
    }
    }
}

void FieldDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    FieldItem *dataItem = static_cast<FieldItem*>(index.internalPointer());
    QVariant value;
    auto fieldItemType = dataItem->getItemType();
    switch (fieldItemType)
    {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    {
        auto cppType = dataItem->getCppStructure();
        auto type = cppType->type;
        switch (type)
        {
        case bool_type:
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
            value = sp->value();
            break;
        }
        case float_type:
        case double_type:
        {
            QDoubleSpinBox *sp = static_cast<QDoubleSpinBox*>(editor);
            value = sp->value();
            break;;
        }
        default:
        {
            break;
        }
        }
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto subEle = dataItem->getSubElement();
        auto cppType = subEle->subCpp;
        auto type = cppType->type;
        switch (type)
        {
        case bool_type:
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
            value = sp->value();
            break;
        }
        case float_type:
        case double_type:
        {
            QDoubleSpinBox *sp = static_cast<QDoubleSpinBox*>(editor);
            value = sp->value();
            break;;
        }
        default:
        {
            break;
        }
        }
        break;
    }
    case VECTOR_ELE1:
    {
        QSpinBox *sp = static_cast<QSpinBox*>(editor);
        value = sp->value();
        break;
    }
    default:
    {
        break;
    }
    }
    model->setData(index, value, Qt::EditRole);
}

void FieldDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
