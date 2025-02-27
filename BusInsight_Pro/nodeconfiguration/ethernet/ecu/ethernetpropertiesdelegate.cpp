#include "ethernetpropertiesdelegate.h"
#include "ethernetpropertiesmodel.h"
#include "ethernetperiodicmessage.h"
#include <QLineEdit>


EthernetPropertiesDelegate::EthernetPropertiesDelegate(QList<EthernetPeriodicMessage *> &periodicMessages, QObject *parent)
: QStyledItemDelegate(parent)
, m_periodicMessages(periodicMessages)
{

}

QWidget *EthernetPropertiesDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    const EthernetPropertiesModel *model = static_cast<const EthernetPropertiesModel*>(index.model());
    if(!model) return nullptr;
    auto msgIdx = model->getActivedMsgIdx();
    if(msgIdx < 0 || msgIdx >= m_periodicMessages.size()) return nullptr;
    EthernetPeriodicMessage *msgdata = m_periodicMessages[msgIdx];
    // 通过SDK根据channel、ServiceId获取Service实例，判断当前index的行是否大于属性数，如果大于就返回nullptr
    QWidget *editor = nullptr;
    EthernetPropertiesColumn ethSigCol = EthernetPropertiesColumn(index.column());
    switch (ethSigCol)
    {
    case EthernetPropertiesColumn::RawValue:
    {
        QLineEdit *leEdit = new QLineEdit(parent);
        QDoubleValidator *validator = new QDoubleValidator(
                    0, 10, 2, editor
                    );
        validator->setNotation(QDoubleValidator::StandardNotation);
        leEdit->setValidator(validator);
    }
    case EthernetPropertiesColumn::PhyValue:
    {
        QLineEdit *leEdit = new QLineEdit(parent);
        QDoubleValidator *validator = new QDoubleValidator(
                    0, 10, 2, editor
                    );
        validator->setNotation(QDoubleValidator::StandardNotation);
        leEdit->setValidator(validator);
        editor = leEdit;
        break;
    }
    case EthernetPropertiesColumn::PhyDescription:
    {
        QLineEdit *leEdit = new QLineEdit(parent);
        QDoubleValidator *validator = new QDoubleValidator(
                    0, 10, 2, editor
                    );
        validator->setNotation(QDoubleValidator::StandardNotation);
        leEdit->setValidator(validator);
        editor = leEdit;
        break;
    }
    default:
        return QStyledItemDelegate::createEditor(parent, option, index);
    }
    return editor;
}

void EthernetPropertiesDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index,Qt::DisplayRole);
    EthernetPropertiesColumn ethPtCol = EthernetPropertiesColumn(index.column());
    switch (ethPtCol)
    {
    case EthernetPropertiesColumn::RawValue:
    {
        QLineEdit *leEdit = static_cast<QLineEdit*>(editor);
        leEdit->setText(value.toString());
        return;
    }
    case EthernetPropertiesColumn::PhyValue:
    {
        QLineEdit *leEdit = static_cast<QLineEdit*>(editor);
        leEdit->setText(value.toString());
        return;
    }
    case EthernetPropertiesColumn::PhyDescription:
    {
        QLineEdit *leEdit = static_cast<QLineEdit*>(editor);
        leEdit->setText(value.toString());
        return;
    }
    default:
    {
        QStyledItemDelegate::setEditorData(editor, index);
        return;
    }
    }
}

void EthernetPropertiesDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QVariant value;
    EthernetPropertiesColumn ethPtCol = EthernetPropertiesColumn(index.column());
    switch (ethPtCol)
    {
    case EthernetPropertiesColumn::PhyValue:
    {
        value = static_cast<QLineEdit*>(editor)->text();
        break;
    }
    case EthernetPropertiesColumn::RawValue:
    {
        value = static_cast<QLineEdit*>(editor)->text();
        break;
    }
    default:
    {
        return QStyledItemDelegate::setModelData(editor, model, index);
    }
    model->setData(index, value);
    }
}

void EthernetPropertiesDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
