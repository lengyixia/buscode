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
    QWidget *delegateEdit{nullptr};
    MethodItem *methodItem{static_cast<MethodItem*>(index.internalPointer())};
    if (!methodItem) return delegateEdit;
    auto cppStruct{methodItem->getinternalCppStruct()};
    if (!cppStruct)
        return delegateEdit;
    auto itemtype{methodItem->getItemtype()};
    switch (itemtype) {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto compumethod{cppStruct->computhed};
        auto datatype{cppStruct->type};
        if (!compumethod || compumethod->category != TextTable_Type)
        {
            switch (datatype) {
            case type_bool:
            case type_uint8_t:
            case type_uint16_t:
            case type_uint32_t:
            case type_uint64_t:
            {
                QLineEdit *edit{new QLineEdit(parent)};
                edit->setText(QString::number((c_uint64_t)cppStruct->getPhyValue().getValueNum()));
                delegateEdit = edit;
                break;
            }
            case type_int8_t:
            case type_int16_t:
            case type_int32_t:
            case type_int64_t:
            {
                QLineEdit *edit{new QLineEdit(parent)};
                edit->setText(QString::number((c_int64_t)cppStruct->getPhyValue().getValueNum()));
                delegateEdit = edit;
                break;
            }
            case type_float:
            {
                QLineEdit *edit{new QLineEdit(parent)};
                edit->setText(QString::number((float)cppStruct->getPhyValue().getValueNum()));
                delegateEdit = edit;
                break;
            }
            case type_double:
            {
                QLineEdit *edit{new QLineEdit(parent)};
                edit->setText(QString::number((double)cppStruct->getPhyValue().getValueNum()));
                delegateEdit = edit;
                break;
            }
            case type_string:
            {
                QLineEdit *edit{new QLineEdit(parent)};
                edit->setText(cppStruct->getPhyValue().getValueString().data());
                delegateEdit = edit;
                break;
            }
            default:
                break;
            }
        }
        else
        {
            QComboBox *combox{new QComboBox(parent)};
            auto availvalues{compumethod->table->compuScales};
            int index{0};
            for (const auto &value: availvalues)
            {
                combox->addItem(compumethod->getTextableText(value.LowerLimit.value).data(), index++);
            }
            auto datatype{cppStruct->type};
            switch (datatype) {
            case type_none:
                break;
            default:
            {
                combox->setCurrentText(compumethod->getTextableText(cppStruct->getPhyValue().getValueNum()).data());
                delegateEdit = combox;
                break;
            }
            }
        }
        break;
    }
    case VECTOR_ELE1:
    {
        int sizeinReal{methodItem->childCount()};
        QSpinBox *spinbox{new QSpinBox(parent)};
        auto maxsizeinArxml{cppStruct->vectorMaxSize};
        spinbox->setRange(0, maxsizeinArxml);
        spinbox->setValue(sizeinReal);
        delegateEdit = spinbox;
        break;
    }
    case STRING_ROOT:
    case STRING_IN_ARRAY:
    case STRING_IN_VECTOR:
    case STRING_IN_STRUCTURE:
    {
        QLineEdit *lineedit{new QLineEdit(parent)};
        lineedit->setText(cppStruct->getPhyValue().getValueString().data());
        delegateEdit = lineedit;
        break;
    }
    default:
        break;
    }
    return delegateEdit;
}

void MethodDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value{index.model()->data(index, Qt::EditRole)};
    MethodItem *methodItem{static_cast<MethodItem*>(index.internalPointer())};
    if (!methodItem) return;
    auto cppStruct{methodItem->getinternalCppStruct()};
    auto itemtype{methodItem->getItemtype()};
    switch (itemtype) {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto compuMethod{cppStruct->computhed};
        auto datatype{cppStruct->type};
        if (!compuMethod || compuMethod->category != TextTable_Type)
        {
            switch (datatype) {
            case type_bool:
            case type_uint8_t:
            case type_uint16_t:
            case type_uint32_t:
            case type_uint64_t:
            {
                QLineEdit *edit{static_cast<QLineEdit *>(editor)};
                edit->setText(QString::number(value.toULongLong()));
                break;
            }
            case type_int8_t:
            case type_int16_t:
            case type_int32_t:
            case type_int64_t:
            {
                QLineEdit *edit{static_cast<QLineEdit *>(editor)};
                edit->setText(QString::number(value.toLongLong()));
                break;
            }
            case type_float:
            {
                QLineEdit *edit{static_cast<QLineEdit *>(editor)};
                edit->setText(QString::number(value.toFloat()));
                break;
            }
            case type_double:
            {
                QLineEdit *edit{static_cast<QLineEdit *>(editor)};
                edit->setText(QString::number(value.toDouble()));
                break;
            }
            case type_string:
            {
                QLineEdit *edit{static_cast<QLineEdit *>(editor)};
                edit->setText(value.toString());
                break;
            }
            default:
                break;
            }
        }
        else
        {
            auto datatype{cppStruct->type};
            switch (datatype) {
            case type_none:
                break;
            default:
            {
                QComboBox *combox{static_cast<QComboBox *>(editor)};
                combox->setCurrentText(value.toString());
                break;
            }
            }
        }
        break;
    }
    case VECTOR_ELE1:
    {
        QSpinBox *spinbox{static_cast<QSpinBox *>(editor)};
        spinbox->setValue(value.toUInt());
        break;
    }
    case STRING_ROOT:
    case STRING_IN_ARRAY:
    case STRING_IN_VECTOR:
    case STRING_IN_STRUCTURE:
    {
        QLineEdit *edit{static_cast<QLineEdit *>(editor)};
        edit->setText(value.toString());
        break;
    }
    default:
        break;
    }
}

void MethodDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QVariant variant;
    MethodItem *fieldItem{static_cast<MethodItem *>(index.internalPointer())};
    if (!fieldItem) return;
    auto cppStruct{fieldItem->getinternalCppStruct()};
    auto itemtype{fieldItem->getItemtype()};
    switch (itemtype) {
    case TYPEREFERENCE_ROOT:
    case TYPEREFERENCE_IN_ARRAY:
    case TYPEREFERENCE_IN_VECTOR:
    case TYPEREFERENCE_IN_STRUCTURE:
    {
        auto compuMethod{cppStruct->computhed};
        auto datatype{cppStruct->type};
        if (!compuMethod || compuMethod->category != TextTable_Type)
        {
            switch (datatype) {
            case type_bool:
            case type_uint8_t:
            case type_uint16_t:
            case type_uint32_t:
            case type_uint64_t:
            {
                QLineEdit *edit{static_cast<QLineEdit *>(editor)};
                variant = edit->text().toULongLong();
                break;
            }
            case type_int8_t:
            case type_int16_t:
            case type_int32_t:
            case type_int64_t:
            {
                QLineEdit *edit{static_cast<QLineEdit *>(editor)};
                variant = edit->text().toLongLong();
                break;
            }
            case type_float:
            {
                QLineEdit *edit{static_cast<QLineEdit *>(editor)};
                variant = edit->text().toFloat();
                break;
            }
            case type_double:
            {
                QLineEdit *edit{static_cast<QLineEdit *>(editor)};
                variant = edit->text().toDouble();
                break;
            }
            case type_string:
            {
                QLineEdit *edit{static_cast<QLineEdit *>(editor)};
                variant = edit->text();
                break;
            }
            default:
                break;
            }
        }
        else
        {
            auto datatype{cppStruct->type};
            switch (datatype) {
            case type_none:
                break;
            default:
            {
                QComboBox *combox{static_cast<QComboBox *>(editor)};
                variant = combox->itemData(combox->currentIndex());
                break;
            }
            }
        }
        break;
    }
    case VECTOR_ELE1:
    {
        QSpinBox *spinbox{static_cast<QSpinBox *>(editor)};
        variant = spinbox->value();
        break;
    }
    case STRING_ROOT:
    case STRING_IN_ARRAY:
    case STRING_IN_VECTOR:
    case STRING_IN_STRUCTURE:
    {
        QLineEdit *edit{static_cast<QLineEdit *>(editor)};
        variant = edit->text();
        break;
    }
    default:
        break;
    }
    model->setData(index, variant);
}

void MethodDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}

