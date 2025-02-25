#include "ethernetservicedelegate.h"

#include "ethernetperiodicmessage.h"
#include <QLineEdit>
#include <QComboBox>
#include <QPlainTextEdit>
#include <QSpinBox>

static QString ServiceIdFormat = QString("0x[0-9A-Fa-f]{4}");

EthernetServiceDelegate::EthernetServiceDelegate(QList<EthernetPeriodicMessage*> &periodicMessages, bool canSetChn, QObject *parent)
    : QStyledItemDelegate(parent),
      m_periodicMessages(periodicMessages),
      m_canSetChannel(canSetChn)
{

}

QWidget *EthernetServiceDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *editor = nullptr;
    EthernetServiceColumn canMsgCol = EthernetServiceColumn(index.column());
    switch (canMsgCol)
    {
        case EthernetServiceColumn::Name:
        case EthernetServiceColumn::Id:
        {
            QLineEdit *lineEdit = new QLineEdit(parent);
            // 是否要对格式进行规划
            QRegularExpression regex(ServiceIdFormat);
            QRegularExpressionValidator *validator = new QRegularExpressionValidator(regex, lineEdit);
            lineEdit->setValidator(validator);
            editor = lineEdit;
            break;
        }
        case EthernetServiceColumn::Channel:
        {
            QComboBox *cb = new QComboBox(parent);
            QStringList showList;
            if(m_canSetChannel)
            {
                int num = 3;
                for(int i =1;i<=num;++i) showList << QString("Ethernet-%1").arg(i);
            }
            if(showList.isEmpty())
                showList << index.sibling(index.row(),static_cast<int>(EthernetServiceColumn::Channel)).data().toString();
            cb->addItems(showList);
            editor = cb;
            break;
        }
        case EthernetServiceColumn::WorkMode:
        {
            QComboBox *cb = new QComboBox(parent);
            cb->addItems(QStringList() << "Client" << "Service");
            editor = cb;
            break;
        }
        case EthernetServiceColumn::Vlan:
        {
            QComboBox *cb = new QComboBox(parent);
            cb->addItems(QStringList() << "Vlan1" << "Vlan2");
            editor = cb;
            break;
        }
        case EthernetServiceColumn::DestinationIp:
        {
            QLineEdit *leEdit = new QLineEdit(parent);
            // 是否要加过滤器？
            editor = leEdit;
            break;
        }
        case EthernetServiceColumn::DestinationPort:
        {
            QLineEdit *leEdit = new QLineEdit(parent);
            // 是否要加过滤器？
            editor = leEdit;
            break;
        }
        case EthernetServiceColumn::TriggerMode:
        {
            QComboBox *cb = new QComboBox(parent);
            cb->addItems(QStringList() << "Method" << "Event");
            editor = cb;
            break;
        }
        case EthernetServiceColumn::Methods:
        {
            QComboBox *cb = new QComboBox(parent);
            cb->addItems(QStringList() << "Method1" << "Method2");
            editor = cb;
            break;
        }
        case EthernetServiceColumn::Events:
        {
            QComboBox *cb = new QComboBox(parent);
            cb->addItems(QStringList() << "Event1" << "Event2");
            editor = cb;
            break;
        }
        case EthernetServiceColumn::Enable:
        {
            QComboBox *cb = new QComboBox(parent);
            cb->addItems(QStringList() << "Event1" << "Event2");
            editor = cb;
            break;
        }
        case EthernetServiceColumn::Period:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0,100000);
            sb->setSingleStep(100);
            editor = sb;
            break;
        }
        case EthernetServiceColumn::Delay:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0,100000);
            sb->setSingleStep(100);
            editor = sb;
            break;
        }
        case EthernetServiceColumn::Times:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0, 100000000);
            sb->setSingleStep(1);
            editor = sb;
            break;
        }
        case EthernetServiceColumn::Comment:
        {
            editor = new QPlainTextEdit(parent);
            break;
        }
        default:
            return QStyledItemDelegate::createEditor(parent, option, index);
    }

    return editor;
}

void EthernetServiceDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index,Qt::DisplayRole);
    EthernetServiceColumn canMsgCol = EthernetServiceColumn(index.column());
    switch (canMsgCol)
    {
        case EthernetServiceColumn::Name:
        case EthernetServiceColumn::Id:
        case EthernetServiceColumn::Bit0:
        case EthernetServiceColumn::Bit1:
        case EthernetServiceColumn::Bit2:
        case EthernetServiceColumn::Bit3:
        case EthernetServiceColumn::Bit4:
        case EthernetServiceColumn::Bit5:
        case EthernetServiceColumn::Bit6:
        case EthernetServiceColumn::Bit7:
        {
            QLineEdit *le = static_cast<QLineEdit *>(editor);
            le->setText(value.toString());
            break;
        }
        case EthernetServiceColumn::Channel:
        case EthernetServiceColumn::WorkMode:
        case EthernetServiceColumn::DataLen:
        {
            QComboBox *cb = static_cast<QComboBox *>(editor);
            int idx = cb->findText(value.toString());
            if (idx == -1) idx = 0;
            cb->setCurrentIndex(idx);
            break;
        }
        case EthernetServiceColumn::Period:
        case EthernetServiceColumn::Delay:
        case EthernetServiceColumn::Times:
        {
            QSpinBox *sb = static_cast<QSpinBox *>(editor);
            sb->setValue(value.toInt());
            break;
        }
        case EthernetServiceColumn::Comment:
        {
            QPlainTextEdit *pte = static_cast<QPlainTextEdit*>(editor);
            pte->setPlainText(value.toString());
            break;
        }
        default:
        {
            QStyledItemDelegate::setEditorData(editor, index);
            break;
        }
    }
}

void EthernetServiceDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QVariant value;
    EthernetServiceColumn canMsgCol = EthernetServiceColumn(index.column());
    switch (canMsgCol)
    {
        case EthernetServiceColumn::Name:
        {
            value = static_cast<QLineEdit *>(editor)->text();
            break;
        }
        case EthernetServiceColumn::Id:
        {

        }
        case EthernetServiceColumn::Channel:
        {
            value = static_cast<QComboBox *>(editor)->currentText();
            break;
        }
        case EthernetServiceColumn::WorkMode:
        {
            value = static_cast<QComboBox *>(editor)->currentText();
            break;
        }
        case EthernetServiceColumn::DataLen:
        {
            value = static_cast<QComboBox *>(editor)->currentText();
            break;
        }
        case EthernetServiceColumn::Period:
        {
            value = static_cast<QSpinBox *>(editor)->value();
            break;
        }
        case EthernetServiceColumn::Bit0:
        case EthernetServiceColumn::Bit1:
        case EthernetServiceColumn::Bit2:
        case EthernetServiceColumn::Bit3:
        case EthernetServiceColumn::Bit4:
        case EthernetServiceColumn::Bit5:
        case EthernetServiceColumn::Bit6:
        case EthernetServiceColumn::Bit7:
        {
            value = static_cast<QLineEdit *>(editor)->text();
            break;
        }
        case EthernetServiceColumn::Comment:
        {
            value = static_cast<QPlainTextEdit *>(editor)->toPlainText();
            break;
        }
        default:
        {
            return QStyledItemDelegate::setModelData(editor, model, index);
        }
    }
    model->setData(index, value);
}

void EthernetServiceDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}

