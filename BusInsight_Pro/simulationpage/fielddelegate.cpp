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
            if(type==bool_type)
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
                case uint8_t_type:
                {
                    uint8_t phyvalue=item->getDataExt(cpp).toUInt();
                    leEdit->setText(QString::number(phyvalue));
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
                    double tmpVal = item->getDataExt(cpp).toDouble();
                    leEdit->setText(QString::number(tmpVal));
                    break;
                }
                case string_type:
                {
                    QString tmpVal=item->getDataExt(cpp).toString();
                    leEdit->setText(tmpVal);
                    break;
                }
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
            edit=cb;
        }
    }
    else
    {
        auto type=cpp->type;
        QLineEdit *leEdit=new QLineEdit(parent);
        switch (type)
        {
        case uint8_t_type:
        {
            uint8_t phyvalue=item->getDataExt(cpp).toUInt();
            leEdit->setText(QString::number(phyvalue));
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
            double tmpVal = item->getDataExt(cpp).toDouble();
            leEdit->setText(QString::number(tmpVal));
            break;
        }
        case string_type:
        {
            QString tmpVal=item->getDataExt(cpp).toString();
            leEdit->setText(tmpVal);
            break;
        }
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
            if(type==bool_type)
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
                case string_type:
                {
                    QString tmpVal=value.toString();
                    leEdit->setText(tmpVal);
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
        auto type=cpp->type;
        if(type==bool_type)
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
            case string_type:
            {
                QString tmpVal=value.toString();
                leEdit->setText(tmpVal);
                break;
            }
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
            if(cpp->type==bool_type)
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
        if(cpp->type==bool_type)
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
        case bool_type:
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
        case uint8_t_type:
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
        case int8_t_type:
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
        case uint16_t_type:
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
        case int16_t_type:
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
        case uint32_t_type:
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
        case int32_t_type:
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
        case uint64_t_type:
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
        case int64_t_type:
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
        case float_type:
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
        case double_type:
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
        case string_type:
        {
            variant=text.toStdString().data();
        }
        default:
        {
            break;
        }
        }
    }

}
