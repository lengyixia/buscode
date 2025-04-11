#include "fielddelegate.h"
#include "fielditem.h"
#include "fieldmodel.h"

#include <QComboBox>
#include <QLineEdit>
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
        edit = makeEditorData(parent, cppType, fieldItem);
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto subEle = fieldItem->getSubElement();
        auto cppType = subEle->subCpp;
        edit = makeEditorData(parent, cppType, fieldItem);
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
        setEditorDataExt(editor, value, cppType);
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto subEle = fieldItem->getSubElement();
        auto cppType = subEle->subCpp;
        setEditorDataExt(editor, value, cppType);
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
        setModelDataExt(editor, cppType, value);
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto subEle = dataItem->getSubElement();
        auto cppType = subEle->subCpp;
        setModelDataExt(editor, cppType, value);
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

QWidget *FieldDelegate::makeEditorData(QWidget *parent, std::shared_ptr<Cpp> &cpp, FieldItem *item) const
{
    QWidget *edit = nullptr;
    auto compuMethod = cpp->computhed;
    if(compuMethod == nullptr) return nullptr;
    auto compuCategory = compuMethod->category;
    if(compuCategory == Linear_Type || compuCategory == Identical_Type)
    {
        QLineEdit *leEdit = new QLineEdit(parent);
        auto type = cpp->type;
        switch (type)
        {
        case bool_type:
        {
            bool tmpVal = item->getDataExt(cpp).toBool();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = item->getDataExt(cpp).toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = item->getDataExt(cpp).toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = item->getDataExt(cpp).toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = item->getDataExt(cpp).toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = item->getDataExt(cpp).toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = item->getDataExt(cpp).toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = item->getDataExt(cpp).toULongLong();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = item->getDataExt(cpp).toLongLong();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case float_type:
        {
            float tmpVal = item->getDataExt(cpp).toFloat();
            leEdit->setText(QString::number(tmpVal));
            break;

        }
        case double_type:
        {
            double tmpVal = item->getDataExt(cpp).toDouble();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        default:
        {
            break;
        }
        }
        edit = leEdit;
    }
    else
    {
        QComboBox *cb = new QComboBox(parent);
        auto avails = compuMethod->table->compuScales;
        int index = 0;
        for(auto &val : avails)
        {
            cb->addItem(compuMethod->rawToPhyString(val.LowerLimit.value).data());
            cb->setItemData(index++, val.LowerLimit.value, Qt::UserRole + 1);
        }
        auto type = cpp->type;
        switch (type)
        {
        case bool_type:
        {
            bool tmpVal = item->getDataExt(cpp).toBool();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = item->getDataExt(cpp).toUInt();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = item->getDataExt(cpp).toInt();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = item->getDataExt(cpp).toUInt();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = item->getDataExt(cpp).toInt();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = item->getDataExt(cpp).toUInt();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = item->getDataExt(cpp).toInt();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = item->getDataExt(cpp).toULongLong();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = item->getDataExt(cpp).toLongLong();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;
        }
        case float_type:
        {
            float tmpVal = item->getDataExt(cpp).toFloat();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;

        }
        case double_type:
        {
            double tmpVal = item->getDataExt(cpp).toDouble();
            cb->setCurrentText(compuMethod->rawToPhyString(tmpVal).data());
            break;
        }
        default:
        {
            break;
        }
        }
        edit = cb;
    }
    return edit;
}

void FieldDelegate::setEditorDataExt(QWidget *editor, QVariant value, std::shared_ptr<Cpp> &cpp) const
{
    auto compuMethod = cpp->computhed;
    if(compuMethod == nullptr) return;
    auto compuCategory = compuMethod->category;
    if(compuCategory == Linear_Type || compuCategory == Identical_Type)
    {
        auto type = cpp->type;
        QLineEdit *leEdit = static_cast<QLineEdit*>(editor);
        switch (type)
        {
        case bool_type:
        {
            bool tmpVal = value.toBool();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = value.toUInt();
            if(tmpVal > cpp->dataConstrs->upperLimit)
            {
                tmpVal = cpp->dataConstrs->upperLimit;
            }
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = value.toInt();
            if(tmpVal > cpp->dataConstrs->upperLimit)
            {
                tmpVal = cpp->dataConstrs->upperLimit;
            }
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = value.toUInt();
            if(tmpVal > cpp->dataConstrs->upperLimit)
            {
                tmpVal = cpp->dataConstrs->upperLimit;
            }
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = value.toInt();
            if(tmpVal > cpp->dataConstrs->upperLimit)
            {
                tmpVal = cpp->dataConstrs->upperLimit;
            }
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = value.toUInt();
            if(tmpVal > cpp->dataConstrs->upperLimit)
            {
                tmpVal = cpp->dataConstrs->upperLimit;
            }
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = value.toInt();
            if(tmpVal > cpp->dataConstrs->upperLimit)
            {
                tmpVal = cpp->dataConstrs->upperLimit;
            }
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = value.toULongLong();
            if(tmpVal > cpp->dataConstrs->upperLimit)
            {
                tmpVal = cpp->dataConstrs->upperLimit;
            }
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = value.toLongLong();
            if(tmpVal > cpp->dataConstrs->upperLimit)
            {
                tmpVal = cpp->dataConstrs->upperLimit;
            }
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case float_type:
        {
            float tmpVal = value.toFloat();
            if(tmpVal > cpp->dataConstrs->upperLimit)
            {
                tmpVal = cpp->dataConstrs->upperLimit;
            }
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case double_type:
        {
            double tmpVal = value.toDouble();
            if(tmpVal > cpp->dataConstrs->upperLimit)
            {
                tmpVal = cpp->dataConstrs->upperLimit;
            }
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        default:
        {
            break;
        }
        }
    }
    else
    {
        auto type = cpp->type;
        QComboBox *cb = static_cast<QComboBox*>(editor);
        switch (type)
        {
        case bool_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        case uint8_t_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        case int8_t_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        case uint16_t_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        case int16_t_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        case uint32_t_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        case int32_t_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        case uint64_t_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        case int64_t_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        case float_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        case double_type:
        {
            cb->setCurrentText(value.toString());
            break;
        }
        default:
        {
            break;
        }
        }
    }
}

void FieldDelegate::setModelDataExt(QWidget *editor, std::shared_ptr<Cpp> &cpp, QVariant &variant) const
{
    auto compuMethod = cpp->computhed;
    if(compuMethod == nullptr) return;
    auto compuCategory = compuMethod->category;
    if(compuCategory == Linear_Type || compuCategory == Identical_Type)
    {
        auto type = cpp->type;
        QLineEdit *leEdit = static_cast<QLineEdit*>(editor);
        switch (type)
        {
        case bool_type:
        {
            variant = leEdit->text().toInt();
            break;
        }
        case uint8_t_type:
        {
            variant = leEdit->text().toUInt();
            break;
        }
        case int8_t_type:
        {
            variant = leEdit->text().toInt();
            break;
        }
        case uint16_t_type:
        {
            variant = leEdit->text().toUInt();
            break;
        }
        case int16_t_type:
        {
            variant = leEdit->text().toInt();
            break;
        }
        case uint32_t_type:
        {
            variant = leEdit->text().toUInt();
            break;
        }
        case int32_t_type:
        {
            variant = leEdit->text().toInt();
            break;
        }
        case uint64_t_type:
        {
            variant = leEdit->text().toULongLong();
            break;
        }
        case int64_t_type:
        {
            variant = leEdit->text().toLongLong();
            break;
        }
        case float_type:
        {
            variant = leEdit->text().toFloat();
            break;
        }
        case double_type:
        {
            variant = leEdit->text().toDouble();
            break;
        }
        default:
        {
            break;
        }
        }
    }
    else
    {
        auto type = cpp->type;
        QComboBox *cb = static_cast<QComboBox*>(editor);
        switch (type)
        {
        case bool_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        case uint8_t_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        case int8_t_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        case uint16_t_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        case int16_t_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        case uint32_t_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        case int32_t_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        case uint64_t_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        case int64_t_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        case float_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        case double_type:
        {
            variant = cb->itemData(cb->currentIndex(), Qt::UserRole + 1);
            break;
        }
        default:
        {
            break;
        }
        }
    }
}
