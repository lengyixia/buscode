#include "methoddelegate.h"
#include "methoditem.h"

#include <QComboBox>
#include <QSpinBox>
#include <QLineEdit>
#include <QMessageBox>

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
    if (!methodItem) return edit;
    auto methodItemType = methodItem->getItemType();
    switch (methodItemType)
    {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    {
        auto cppType = methodItem->getCppPtr();
        edit = makeEditorData(parent, cppType, methodItem);
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto cppType = methodItem->getCppPtr();
        edit = makeEditorData(parent, cppType, methodItem);
        break;
    }
    case VECTOR_ELE1:
    {
        int vectorSize = methodItem->childCount();
        auto cppType = methodItem->getCppPtr();
        QSpinBox *sp = new QSpinBox(parent);
        auto maxSize = cppType->vectorMaxSize;
        sp->setRange(0, maxSize);
        sp->setValue(vectorSize);
        edit = sp;
        break;
    }
    case STRING_ROOT:
    {
        auto cppType = methodItem->getCppPtr();
        QLineEdit *le = new QLineEdit(parent);
        le->setText(cppType->string.data());
        edit = le;
        break;
    }
    case STRING_IN_STRUCTURE:
    {
        auto cppType = methodItem->getCppPtr();
        QLineEdit *le = new QLineEdit(parent);
        le->setText(cppType->string.data());
        edit = le;
        break;
    }
    case STRING_IN_ARRAY:
    {
        auto cppType = methodItem->getCppPtr();
        QLineEdit *le = new QLineEdit(parent);
        le->setText(cppType->string.data());
        edit = le;
        break;
    }
    case STRING_IN_VECTOR:
    {
        auto cppType = methodItem->getCppPtr();
        QLineEdit *le = new QLineEdit(parent);
        le->setText(cppType->string.data());
        edit = le;
        break;
    }
    default:
    {
        break;
    }
    }
    return edit;
}

void MethodDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index, Qt::EditRole);
    MethodItem *methodItem = static_cast<MethodItem*>(index.internalPointer());
    if (!methodItem) return;
    auto methodItemType = methodItem->getItemType();
    switch (methodItemType)
    {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    {
        auto cppType = methodItem->getCppPtr();
        setEditorDataExt(editor, value, cppType);
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto cppType = methodItem->getCppPtr();
        setEditorDataExt(editor, value, cppType);
        break;
    }
    case VECTOR_ELE1:
    {
        QString valueStr = value.toString();
        int index = valueStr.lastIndexOf('.');
        int vectorSize = valueStr.mid(index + 1, valueStr.size()).toInt();
        auto cppType = methodItem->getCppPtr();
        QSpinBox *sp = static_cast<QSpinBox*>(editor);
        sp->setValue(vectorSize);
        break;
    }
    case STRING_ROOT:
    case STRING_IN_VECTOR:
    case STRING_IN_ARRAY:
    case STRING_IN_STRUCTURE:
    {
        QString valueStr = value.toString();
        QLineEdit *le = static_cast<QLineEdit*>(editor);
        le->setText(valueStr);
        break;
    }
    default:
    {
        break;
    }
    }
}

void MethodDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    MethodItem *dataItem = static_cast<MethodItem*>(index.internalPointer());
    QVariant value;
    auto fieldItemType = dataItem->getItemType();
    switch (fieldItemType)
    {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    {
        auto cppType = dataItem->getCppPtr();
        setModelDataExt(editor, cppType, value);
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto cppType = dataItem->getCppPtr();
        setModelDataExt(editor, cppType, value);
        break;
    }
    case VECTOR_ELE1:
    {
        QSpinBox *sp = static_cast<QSpinBox*>(editor);
        value = sp->value();
        break;
    }
    case STRING_ROOT:
    case STRING_IN_ARRAY:
    case STRING_IN_VECTOR:
    case STRING_IN_STRUCTURE:
    {
        QLineEdit *le = static_cast<QLineEdit*>(editor);
        value = le->text();
        break;
    }
    default:
    {
        break;
    }
    }
    model->setData(index, value, Qt::EditRole);
}

void MethodDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}

QWidget *MethodDelegate::makeEditorData(QWidget *parent, std::shared_ptr<Cpp> &cpp, MethodItem *item) const
{
    QWidget *edit=nullptr;
    auto compuMethod=cpp->computhed;
    if(!compuMethod)
    {
        QLineEdit *leEdit=new QLineEdit(parent);
        auto type=cpp->type;
        switch(type)
        {
        case bool_type:
        {
            bool tmpVal=item->getDataExt(cpp).toBool();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal=item->getDataExt(cpp).toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal=item->getDataExt(cpp).toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal=item->getDataExt(cpp).toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal=item->getDataExt(cpp).toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal=item->getDataExt(cpp).toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal=item->getDataExt(cpp).toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal=item->getDataExt(cpp).toULongLong();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal=item->getDataExt(cpp).toLongLong();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case float_type:
        {
            float tmpVal=item->getDataExt(cpp).toFloat();
            leEdit->setText(QString::number(tmpVal));
            break;

        }
        case double_type:
        {
            double tmpVal=item->getDataExt(cpp).toDouble();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        default:
        {
            break;
        }
        }
        edit=leEdit;
    }
    else
    {
        auto compuCategory=compuMethod->category;
        if(compuCategory==Linear_Type||compuCategory == Identical_Type)
        {
            QLineEdit *leEdit=new QLineEdit(parent);
            auto type=cpp->type;
            switch (type)
            {
            case bool_type:
            {
                bool tmpVal=item->getDataExt(cpp).toBool();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case uint8_t_type:
            {
                uint8_t tmpVal=item->getDataExt(cpp).toUInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case int8_t_type:
            {
                int8_t tmpVal=item->getDataExt(cpp).toInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case uint16_t_type:
            {
                uint16_t tmpVal=item->getDataExt(cpp).toUInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case int16_t_type:
            {
                int16_t tmpVal=item->getDataExt(cpp).toInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case uint32_t_type:
            {
                uint32_t tmpVal=item->getDataExt(cpp).toUInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case int32_t_type:
            {
                int32_t tmpVal=item->getDataExt(cpp).toInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case uint64_t_type:
            {
                uint64_t tmpVal=item->getDataExt(cpp).toULongLong();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case int64_t_type:
            {
                int64_t tmpVal=item->getDataExt(cpp).toLongLong();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case float_type:
            {
                float tmpVal=item->getDataExt(cpp).toFloat();
                leEdit->setText(QString::number(tmpVal));
                break;

            }
            case double_type:
            {
                double tmpVal=item->getDataExt(cpp).toDouble();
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
            QComboBox *cb=new QComboBox(parent);
            auto avails=compuMethod->table->compuScales;
            int index=0;
            for(auto &val:avails)
            {
                cb->addItem(compuMethod->getTextableText(val.LowerLimit.value).data());
                cb->setItemData(index++,val.LowerLimit.value,Qt::UserRole + 1);
            }
            auto type=cpp->type;
            switch (type)
            {
            case bool_type:
            {
                bool tmpVal=item->getDataExt(cpp).toBool();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case uint8_t_type:
            {
                uint8_t tmpVal=item->getDataExt(cpp).toUInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case int8_t_type:
            {
                int8_t tmpVal=item->getDataExt(cpp).toInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case uint16_t_type:
            {
                uint16_t tmpVal=item->getDataExt(cpp).toUInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case int16_t_type:
            {
                int16_t tmpVal=item->getDataExt(cpp).toInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case uint32_t_type:
            {
                uint32_t tmpVal=item->getDataExt(cpp).toUInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case int32_t_type:
            {
                int32_t tmpVal=item->getDataExt(cpp).toInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case uint64_t_type:
            {
                uint64_t tmpVal=item->getDataExt(cpp).toULongLong();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case int64_t_type:
            {
                int64_t tmpVal=item->getDataExt(cpp).toLongLong();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case float_type:
            {
                float tmpVal=item->getDataExt(cpp).toFloat();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case double_type:
            {
                double tmpVal=item->getDataExt(cpp).toDouble();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            default:
            {
                break;
            }
            }
            edit = cb;
        }
    }
    return edit;
}

void MethodDelegate::setEditorDataExt(QWidget *editor, QVariant value, std::shared_ptr<Cpp> &cpp) const
{
    auto compuMethod=cpp->computhed;
    if(compuMethod)
    {
        auto compuCategory=compuMethod->category;
        if(compuCategory==Linear_Type||compuCategory==Identical_Type)
        {
            auto type=cpp->type;
            QLineEdit *leEdit=static_cast<QLineEdit*>(editor);
            switch (type)
            {
            case bool_type:
            {
                bool tmpVal=value.toBool();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case uint8_t_type:
            {
                uint8_t tmpVal=value.toUInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case int8_t_type:
            {
                int8_t tmpVal=value.toInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case uint16_t_type:
            {
                uint16_t tmpVal=value.toUInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case int16_t_type:
            {
                int16_t tmpVal=value.toInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case uint32_t_type:
            {
                uint32_t tmpVal=value.toUInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case int32_t_type:
            {
                int32_t tmpVal=value.toInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case uint64_t_type:
            {
                uint64_t tmpVal=value.toULongLong();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case int64_t_type:
            {
                int64_t tmpVal=value.toLongLong();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case float_type:
            {
                float tmpVal=value.toFloat();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case double_type:
            {
                double tmpVal=value.toDouble();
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
            auto type=cpp->type;
            QComboBox *cb=static_cast<QComboBox*>(editor);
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
    else
    {
        auto type = cpp->type;
        QLineEdit *leEdit=static_cast<QLineEdit*>(editor);
        switch (type)
        {
        case bool_type:
        {
            bool tmpVal=value.toBool();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal=value.toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal=value.toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal=value.toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal=value.toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal=value.toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal=value.toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal=value.toULongLong();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal=value.toLongLong();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case float_type:
        {
            float tmpVal=value.toFloat();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case double_type:
        {
            double tmpVal=value.toDouble();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        default:
        {
            break;
        }
        }
    }

}

void MethodDelegate::setModelDataExt(QWidget *editor, std::shared_ptr<Cpp> &cpp, QVariant &variant) const
{
    auto compuMethod=cpp->computhed;
    if(compuMethod)
    {
        auto compuCategory=compuMethod->category;
        if(compuCategory==Linear_Type||compuCategory==Identical_Type)
        {
            QLineEdit *leEdit=static_cast<QLineEdit*>(editor);
            judgeDataRange(editor,cpp,variant,leEdit->text());
        }
        else
        {
            auto type=cpp->type;
            QComboBox *cb=static_cast<QComboBox*>(editor);
            switch(type)
            {
            case bool_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case uint8_t_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case int8_t_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case uint16_t_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case int16_t_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case uint32_t_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case int32_t_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case uint64_t_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case int64_t_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case float_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case double_type:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            default:
            {
                break;
            }
            }
        }
    }
    else
    {
        QLineEdit *leEdit=static_cast<QLineEdit*>(editor);
        judgeDataRange(editor,cpp,variant,leEdit->text());
    }
}

void MethodDelegate::judgeDataRange(QWidget *editor, std::shared_ptr<Cpp> &cpp, QVariant &variant, const QString &text) const
{
    if(cpp->dataConstrs)
    {
        auto upperLimit = cpp->dataConstrs->upperLimit;
        auto lowerLimit = cpp->dataConstrs->lowerLimit;
        auto type = cpp->type;
        switch (type)
        {
        case bool_type:
        {
            bool val = text.toUInt();
            if(text.toInt() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toInt() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
            variant = val;
            break;
        }
        case uint8_t_type:
        {
            uint8_t val = text.toUInt();
            if(text.toUInt() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toUInt() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
            break;
        }
        case int8_t_type:
        {
            int8_t val = text.toInt();
            if(text.toInt() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toInt() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
            break;
        }
        case uint16_t_type:
        {
            uint16_t val = text.toUInt();
            if(text.toUInt() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toUInt() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
            break;
        }
        case int16_t_type:
        {
            int16_t val = text.toInt();
            if(text.toInt() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toInt() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
            break;
        }
        case uint32_t_type:
        {
            uint32_t val = text.toUInt();
            if(text.toUInt() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toUInt() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
            break;
        }
        case int32_t_type:
        {
            int32_t val = text.toInt();
            if(text.toInt() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toInt() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
            break;
        }
        case uint64_t_type:
        {
            uint64_t val = text.toULongLong();
            if(text.toULongLong() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toULongLong() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
            break;
        }
        case int64_t_type:
        {
            int64_t val = text.toLongLong();
            if(text.toLongLong() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toLongLong() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
            break;
        }
        case float_type:
        {
            float val = text.toFloat();
            if(text.toFloat() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toFloat() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
            break;
        }
        case double_type:
        {
            double val = text.toDouble();
            if(text.toDouble() > upperLimit)
            {
                QMessageBox::warning(editor, "warning", "The data exceeds the upper limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toDouble() < lowerLimit)
            {
                QMessageBox::warning(editor, "warning", "The data is lower than the lower limit value." + QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant = val;
            }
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
        switch (type)
        {
        case bool_type:
        {
            variant=text.toUInt();
            break;
        }
        case uint8_t_type:
        {
            variant=text.toUInt();
            break;
        }
        case int8_t_type:
        {
            variant=text.toInt();
            break;
        }
        case uint16_t_type:
        {
            variant=text.toUInt();
            break;
        }
        case int16_t_type:
        {
            variant=text.toInt();
            break;
        }
        case uint32_t_type:
        {
            variant=text.toUInt();
            break;
        }
        case int32_t_type:
        {
            variant=text.toInt();
            break;
        }
        case uint64_t_type:
        {
            variant=text.toULongLong();
            break;
        }
        case int64_t_type:
        {
            variant=text.toLongLong();
            break;
        }
        case float_type:
        {
            variant=text.toFloat();
            break;
        }
        case double_type:
        {
            variant=text.toDouble();
            break;
        }
        default:
        {
            break;
        }
        }
    }
}

