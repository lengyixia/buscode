#include "fielddelegate.h"
#include "fielditem.h"
#include "fieldmodel.h"

#include <QComboBox>
#include <QLineEdit>
#include <QSpinBox>
#include <QDebug>
#include <QLabel>
#include <QMessageBox>

FieldDelegate::FieldDelegate(QObject *parent) : QItemDelegate(parent)
{}

FieldDelegate::~FieldDelegate()
{}

QWidget *FieldDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *edit=nullptr;
    FieldItem *fieldItem=static_cast<FieldItem*>(index.internalPointer());
    if (!fieldItem) return edit;
    auto fieldItemType=fieldItem->getItemType();
    switch (fieldItemType)
    {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    {
        auto cppType=fieldItem->getCppStructure();
        edit=makeEditorData(parent,cppType,fieldItem);
        break;
    }
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto cppType=fieldItem->getCppStructure();
        edit=makeEditorData(parent,cppType,fieldItem);
        break;
    }
    case VECTOR_ELE1:
    {
        int vectorSize=fieldItem->childCount();
        auto cppType=fieldItem->getCppStructure();
        QSpinBox *sp=new QSpinBox(parent);
        auto maxSize=cppType->vectorMaxSize;
        sp->setRange(0,maxSize);
        sp->setValue(vectorSize);
        edit=sp;
        break;
    }
    case STRING_ROOT:
    {
        auto cppType=fieldItem->getCppStructure();
        QLineEdit *le=new QLineEdit(parent);
        le->setText(cppType->string.data());
        edit=le;
        break;
    }
    case STRING_IN_STRUCTURE:
    {
        auto cppType=fieldItem->getCppStructure();
        QLineEdit *le=new QLineEdit(parent);
        le->setText(cppType->string.data());
        edit=le;
        break;
    }
    case STRING_IN_ARRAY:
    {
        auto cppType=fieldItem->getCppStructure();
        QLineEdit *le=new QLineEdit(parent);
        le->setText(cppType->string.data());
        edit=le;
        break;
    }
    case STRING_IN_VECTOR:
    {
        auto cppType = fieldItem->getCppStructure();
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
        auto cppType = fieldItem->getCppStructure();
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
        auto cppType = dataItem->getCppStructure();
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

void FieldDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}

QWidget *FieldDelegate::makeEditorData(QWidget *parent, std::shared_ptr<Cpp> &cpp, FieldItem *item) const
{
    QWidget *edit=nullptr;
    if(!cpp)
        return edit;
    auto compuMethod=cpp->computhed;
    if(compuMethod)
    {
        auto compuCategory=compuMethod->category;
        if(compuCategory==Linear_Type||compuCategory==Identical_Type)
        {
            auto type=cpp->type;
            if(type==type_bool)
            {
                bool phyvalue=item->getDataExt(cpp).toBool();
                QComboBox *comb=new QComboBox(parent);
                comb->addItems(QStringList()<<"False"<<"True");
                comb->setCurrentText(phyvalue==0?"False":"True");
                edit=comb;
            }
            else
            {
                QLineEdit *leEdit=new QLineEdit(parent);
                switch (type)
                {
                case type_uint8_t:
                {
                    uint8_t phyvalue=item->getDataExt(cpp).toUInt();
                    leEdit->setText(QString::number(phyvalue));
                    break;
                }
                case type_int8_t:
                {
                    int8_t tmpVal=item->getDataExt(cpp).toInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_uint16_t:
                {
                    uint16_t tmpVal=item->getDataExt(cpp).toUInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_int16_t:
                {
                    int16_t tmpVal=item->getDataExt(cpp).toInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_uint32_t:
                {
                    uint32_t tmpVal=item->getDataExt(cpp).toUInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_int32_t:
                {
                    int32_t tmpVal=item->getDataExt(cpp).toInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_uint64_t:
                {
                    uint64_t tmpVal=item->getDataExt(cpp).toULongLong();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_int64_t:
                {
                    int64_t tmpVal=item->getDataExt(cpp).toLongLong();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_float:
                {
                    float tmpVal=item->getDataExt(cpp).toFloat();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_double:
                {
                    double tmpVal = item->getDataExt(cpp).toDouble();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                // case string_type:
                // {
                //     QString tmpVal=item->getDataExt(cpp).toString();
                //     leEdit->setText(tmpVal);
                //     break;
                // }
                default:
                {
                    break;
                }
                }
                edit=leEdit;
            }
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
            case type_bool:
            {
                bool tmpVal=item->getDataExt(cpp).toBool();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case type_uint8_t:
            {
                uint8_t tmpVal=item->getDataExt(cpp).toUInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case type_int8_t:
            {
                int8_t tmpVal=item->getDataExt(cpp).toInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case type_uint16_t:
            {
                uint16_t tmpVal=item->getDataExt(cpp).toUInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case type_int16_t:
            {
                int16_t tmpVal=item->getDataExt(cpp).toInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case type_uint32_t:
            {
                uint32_t tmpVal=item->getDataExt(cpp).toUInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case type_int32_t:
            {
                int32_t tmpVal=item->getDataExt(cpp).toInt();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case type_uint64_t:
            {
                uint64_t tmpVal=item->getDataExt(cpp).toULongLong();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case type_int64_t:
            {
                int64_t tmpVal=item->getDataExt(cpp).toLongLong();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case type_float:
            {
                float tmpVal=item->getDataExt(cpp).toFloat();
                cb->setCurrentText(compuMethod->getTextableText(tmpVal).data());
                break;
            }
            case type_double:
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
            edit=cb;
        }
    }
    else
    {
        auto type=cpp->type;
        QLineEdit *leEdit=new QLineEdit(parent);
        switch (type)
        {
        case type_uint8_t:
        {
            uint8_t phyvalue=item->getDataExt(cpp).toUInt();
            leEdit->setText(QString::number(phyvalue));
            break;
        }
        case type_int8_t:
        {
            int8_t tmpVal=item->getDataExt(cpp).toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case type_uint16_t:
        {
            uint16_t tmpVal=item->getDataExt(cpp).toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case type_int16_t:
        {
            int16_t tmpVal=item->getDataExt(cpp).toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case type_uint32_t:
        {
            uint32_t tmpVal=item->getDataExt(cpp).toUInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case type_int32_t:
        {
            int32_t tmpVal=item->getDataExt(cpp).toInt();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case type_uint64_t:
        {
            uint64_t tmpVal=item->getDataExt(cpp).toULongLong();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case type_int64_t:
        {
            int64_t tmpVal=item->getDataExt(cpp).toLongLong();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case type_float:
        {
            float tmpVal=item->getDataExt(cpp).toFloat();
            leEdit->setText(QString::number(tmpVal));
            break;

        }
        case type_double:
        {
            double tmpVal = item->getDataExt(cpp).toDouble();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        // case string_type:
        // {
        //     QString tmpVal=item->getDataExt(cpp).toString();
        //     leEdit->setText(tmpVal);
        //     break;
        // }
        default:
        {
            break;
        }
        }
        edit=leEdit;
    }
    return edit;
}

void FieldDelegate::setEditorDataExt(QWidget *editor, QVariant value, std::shared_ptr<Cpp> &cpp) const
{
    auto compuMethod=cpp->computhed;
    if(compuMethod)
    {
        auto compuCategory=compuMethod->category;
        if(compuCategory==Linear_Type||compuCategory==Identical_Type)
        {
            auto type=cpp->type;
            if(type==type_bool)
            {
                bool tmpVal=value.toBool();
                QComboBox *combox=static_cast<QComboBox*>(editor);
                combox->setCurrentText(tmpVal==0?"False":"True");
            }
            else
            {
                QLineEdit *leEdit=static_cast<QLineEdit*>(editor);
                switch (type)
                {
                case type_uint8_t:
                {
                    uint8_t tmpVal=value.toUInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_int8_t:
                {
                    int8_t tmpVal=value.toInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_uint16_t:
                {
                    uint16_t tmpVal=value.toUInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_int16_t:
                {
                    int16_t tmpVal=value.toInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_uint32_t:
                {
                    uint32_t tmpVal=value.toUInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_int32_t:
                {
                    int32_t tmpVal=value.toInt();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_uint64_t:
                {
                    uint64_t tmpVal=value.toULongLong();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_int64_t:
                {
                    int64_t tmpVal=value.toLongLong();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_float:
                {
                    float tmpVal=value.toFloat();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case type_double:
                {
                    double tmpVal=value.toDouble();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                // case string_type:
                // {
                //     QString tmpVal=value.toString();
                //     leEdit->setText(tmpVal);
                //     break;
                // }
                default:
                {
                    break;
                }
                }
            }
        }
        else
        {
            auto type=cpp->type;
            QComboBox *cb=static_cast<QComboBox*>(editor);
            switch (type)
            {
            case type_bool:
            {
                cb->setCurrentText(value.toString());
                break;
            }
            case type_uint8_t:
            {
                cb->setCurrentText(value.toString());
                break;
            }
            case type_int8_t:
            {
                cb->setCurrentText(value.toString());
                break;
            }
            case type_uint16_t:
            {
                cb->setCurrentText(value.toString());
                break;
            }
            case type_int16_t:
            {
                cb->setCurrentText(value.toString());
                break;
            }
            case type_uint32_t:
            {
                cb->setCurrentText(value.toString());
                break;
            }
            case type_int32_t:
            {
                cb->setCurrentText(value.toString());
                break;
            }
            case type_uint64_t:
            {
                cb->setCurrentText(value.toString());
                break;
            }
            case type_int64_t:
            {
                cb->setCurrentText(value.toString());
                break;
            }
            case type_float:
            {
                cb->setCurrentText(value.toString());
                break;
            }
            case type_double:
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
        auto type=cpp->type;
        if(type==type_bool)
        {
            bool tmpVal=value.toBool();
            QComboBox *combox=static_cast<QComboBox*>(editor);
            combox->setCurrentText(tmpVal==0?"False":"True");
        }
        else
        {
            QLineEdit *leEdit=static_cast<QLineEdit*>(editor);
            switch (type)
            {
            case type_uint8_t:
            {
                uint8_t tmpVal=value.toUInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case type_int8_t:
            {
                int8_t tmpVal=value.toInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case type_uint16_t:
            {
                uint16_t tmpVal=value.toUInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case type_int16_t:
            {
                int16_t tmpVal=value.toInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case type_uint32_t:
            {
                uint32_t tmpVal=value.toUInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case type_int32_t:
            {
                int32_t tmpVal=value.toInt();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case type_uint64_t:
            {
                uint64_t tmpVal=value.toULongLong();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case type_int64_t:
            {
                int64_t tmpVal=value.toLongLong();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case type_float:
            {
                float tmpVal=value.toFloat();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            case type_double:
            {
                double tmpVal=value.toDouble();
                leEdit->setText(QString::number(tmpVal));
                break;
            }
            // case string_type:
            // {
            //     QString tmpVal=value.toString();
            //     leEdit->setText(tmpVal);
            //     break;
            // }
            default:
            {
                break;
            }
            }
        }
    }
}

void FieldDelegate::setModelDataExt(QWidget *editor, std::shared_ptr<Cpp> &cpp, QVariant &variant) const
{
    auto compuMethod=cpp->computhed;
    if(compuMethod)
    {
        auto compuCategory=compuMethod->category;
        if(compuCategory==Linear_Type||compuCategory==Identical_Type)
        {
            if(cpp->type==type_bool)
            {
                QComboBox *comb=static_cast<QComboBox*>(editor);
                variant=comb->currentText()=="False"?0:1;
            }
            else
            {
                QLineEdit *leEdit=static_cast<QLineEdit*>(editor);
                judgeDataRange(editor,cpp,variant,leEdit->text());
            }
        }
        else
        {
            auto type=cpp->type;
            QComboBox *cb=static_cast<QComboBox*>(editor);
            switch (type)
            {
            case type_bool:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case type_uint8_t:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case type_int8_t:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case type_uint16_t:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case type_int16_t:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case type_uint32_t:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case type_int32_t:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case type_uint64_t:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case type_int64_t:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case type_float:
            {
                variant=cb->itemData(cb->currentIndex(),Qt::UserRole + 1);
                break;
            }
            case type_double:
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
        if(cpp->type==type_bool)
        {
            QComboBox *comb=static_cast<QComboBox*>(editor);
            variant=comb->currentText()=="False"?0:1;
        }
        else
        {
            QLineEdit *leEdit=static_cast<QLineEdit*>(editor);
            judgeDataRange(editor,cpp,variant,leEdit->text());
        }
    }

}

void FieldDelegate::judgeDataRange(QWidget *editor, std::shared_ptr<Cpp> &cpp, QVariant &variant, const QString &text) const
{
    if(cpp->dataConstrs)
    {
        auto upperLimit=cpp->dataConstrs->upperLimit;
        auto lowerLimit=cpp->dataConstrs->lowerLimit;
        auto type=cpp->type;
        switch (type)
        {
        case type_bool:
        {
            bool val=text.toUInt();
            if(text.toInt()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=upperLimit;
            }
            else if(text.toInt()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=lowerLimit;
            }
            else
            {
                variant=val;
            }
            break;
        }
        case type_uint8_t:
        {
            uint8_t val=text.toUInt();
            if(text.toUInt()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=upperLimit;
            }
            else if(text.toUInt()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=lowerLimit;
            }
            else
            {
                variant=val;
            }
            break;
        }
        case type_int8_t:
        {
            int8_t val=text.toInt();
            if(text.toInt()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=upperLimit;
            }
            else if(text.toInt()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=lowerLimit;
            }
            else
            {
                variant=val;
            }
            break;
        }
        case type_uint16_t:
        {
            uint16_t val=text.toUInt();
            if(text.toUInt()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = upperLimit;
            }
            else if(text.toUInt()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant=val;
            }
            break;
        }
        case type_int16_t:
        {
            int16_t val=text.toInt();
            if(text.toInt()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=upperLimit;
            }
            else if(text.toInt()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=lowerLimit;
            }
            else
            {
                variant=val;
            }
            break;
        }
        case type_uint32_t:
        {
            uint32_t val=text.toUInt();
            if(text.toUInt()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=upperLimit;
            }
            else if(text.toUInt()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=lowerLimit;
            }
            else
            {
                variant=val;
            }
            break;
        }
        case type_int32_t:
        {
            int32_t val=text.toInt();
            if(text.toInt()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=upperLimit;
            }
            else if(text.toInt()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant = lowerLimit;
            }
            else
            {
                variant=val;
            }
            break;
        }
        case type_uint64_t:
        {
            uint64_t val=text.toULongLong();
            if(text.toULongLong()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=upperLimit;
            }
            else if(text.toULongLong()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=lowerLimit;
            }
            else
            {
                variant=val;
            }
            break;
        }
        case type_int64_t:
        {
            int64_t val=text.toLongLong();
            if(text.toLongLong()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=upperLimit;
            }
            else if(text.toLongLong()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=lowerLimit;
            }
            else
            {
                variant=val;
            }
            break;
        }
        case type_float:
        {
            float val=text.toFloat();
            if(text.toFloat()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=upperLimit;
            }
            else if(text.toFloat()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=lowerLimit;
            }
            else
            {
                variant=val;
            }
            break;
        }
        case type_double:
        {
            double val=text.toDouble();
            if(text.toDouble()>upperLimit)
            {
                QMessageBox::warning(editor,"warning","The data exceeds the upper limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=upperLimit;
            }
            else if(text.toDouble()<lowerLimit)
            {
                QMessageBox::warning(editor,"warning","The data is lower than the lower limit value."+QString("[%1, %2]").arg(lowerLimit).arg(upperLimit));
                variant=lowerLimit;
            }
            else
            {
                variant=val;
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
        case type_bool:
        {
            variant=text.toUInt();
            break;
        }
        case type_uint8_t:
        {
            variant=text.toUInt();
            break;
        }
        case type_int8_t:
        {
            variant=text.toInt();
            break;
        }
        case type_uint16_t:
        {
            variant=text.toUInt();
            break;
        }
        case type_int16_t:
        {
            variant=text.toInt();
            break;
        }
        case type_uint32_t:
        {
            variant=text.toUInt();
            break;
        }
        case type_int32_t:
        {
            variant=text.toInt();
            break;
        }
        case type_uint64_t:
        {
            variant=text.toULongLong();
            break;
        }
        case type_int64_t:
        {
            variant=text.toLongLong();
            break;
        }
        case type_float:
        {
            variant=text.toFloat();
            break;
        }
        case type_double:
        {
            variant=text.toDouble();
            break;
        }
        // case string_type:
        // {
        //     variant=text.toStdString().data();
        // }
        default:
        {
            break;
        }
        }
    }

}
