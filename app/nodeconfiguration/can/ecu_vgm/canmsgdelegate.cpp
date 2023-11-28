#include "canmsgdelegate.h"
#include <QDebug>
#include <QComboBox>
#include <QLineEdit>
#include <QSpinBox>
#include <QPlainTextEdit>
#include "periodicmessage.h"
#include "projectobject.h"

static QStringList StdDataLengthList = QString("0,1,2,3,4,5,6,7,8").split(",");
static QStringList FdDataLengthList = QString("0,1,2,3,4,5,6,7,8,12,16,20,24,32,48,64").split(",");

CanMsgDelegate::CanMsgDelegate(QList<PeriodicMessage *> &periodicMessages, QObject *parent)
    : QStyledItemDelegate(parent)
    , m_periodicMessages(periodicMessages)
{
}

QWidget *CanMsgDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *editor = nullptr;
    switch (index.column())
    {
        case CanPeriodicMessage::Name:
        case CanPeriodicMessage::Id:
        {
            editor = new QLineEdit(parent);
            break;
        }
        case CanPeriodicMessage::Chn:
        {
            QComboBox *cb = new QComboBox(parent);
            QStringList showList;
            if(m_canSetChn)
            {
                int num = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::CanChannel);
                for(int i =1;i<=num;++i) showList << QString("CAN-%1").arg(i);
            }
            if(showList.isEmpty())
                showList << index.sibling(index.row(),CanPeriodicMessage::Chn).data().toString();
            cb->addItems(showList);
            editor = cb;
            break;
        }
        case CanPeriodicMessage::Format:
        {
            QComboBox *cb = new QComboBox(parent);
            cb->addItems(QStringList() << "CAN STD" << "CAN FD");
            editor = cb;
            break;
        }
        case CanPeriodicMessage::DataLen:
        {
            QComboBox *cb = new QComboBox(parent);
            QStringList texts;
            QString format = index.sibling(index.row(),CanPeriodicMessage::Format).data().toString();
            cb->addItems(format == "CAN STD" ? StdDataLengthList : FdDataLengthList);
            editor = cb;
            break;
        }
        case CanPeriodicMessage::Period:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0,100000);
            sb->setSingleStep(100);
            editor = sb;
            break;
        }
        case CanPeriodicMessage::Delay:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0,100000);
            sb->setSingleStep(100);
            editor = sb;
            break;
        }
        case CanPeriodicMessage::Times:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0, 100000000);
            sb->setSingleStep(1);
            editor = sb;
            break;
        }
        case CanPeriodicMessage::Bit0:
        case CanPeriodicMessage::Bit1:
        case CanPeriodicMessage::Bit2:
        case CanPeriodicMessage::Bit3:
        case CanPeriodicMessage::Bit4:
        case CanPeriodicMessage::Bit5:
        case CanPeriodicMessage::Bit6:
        case CanPeriodicMessage::Bit7:
        {
            QLineEdit *le = new QLineEdit(parent);
            QRegExp regExp("^[0-9a-fA-F]{1,2}$");
            le->setValidator(new QRegExpValidator(regExp, parent));
            editor = le;
            break;
        }
        case CanPeriodicMessage::Add:
        {
            editor = new QLineEdit(parent);
            break;
        }
        case CanPeriodicMessage::Comment:
        {
            editor = new QPlainTextEdit(parent);
            break;
        }
        default:
            return QStyledItemDelegate::createEditor(parent, option, index);
    }

    return editor;
}

void CanMsgDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index,Qt::DisplayRole);
    switch (index.column())
    {
        case CanPeriodicMessage::Name:
        case CanPeriodicMessage::Id:
        case CanPeriodicMessage::Bit0:
        case CanPeriodicMessage::Bit1:
        case CanPeriodicMessage::Bit2:
        case CanPeriodicMessage::Bit3:
        case CanPeriodicMessage::Bit4:
        case CanPeriodicMessage::Bit5:
        case CanPeriodicMessage::Bit6:
        case CanPeriodicMessage::Bit7:
        {
            QLineEdit *le = static_cast<QLineEdit *>(editor);
            le->setText(value.toString());
            break;
        }
        case CanPeriodicMessage::Chn:
        case CanPeriodicMessage::Format:
        case CanPeriodicMessage::DataLen:
        {
            QComboBox *cb = static_cast<QComboBox *>(editor);
            int idx = cb->findText(value.toString());
            if (idx == -1) idx = 0;
            cb->setCurrentIndex(idx);
            break;
        }
        case CanPeriodicMessage::Period:
        case CanPeriodicMessage::Delay:
        case CanPeriodicMessage::Times:
        {
            QSpinBox *sb = static_cast<QSpinBox *>(editor);
            sb->setValue(value.toInt());
            break;
        }
        default:
        {
            QStyledItemDelegate::setEditorData(editor, index);
            break;
        }
    }
}

void CanMsgDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QVariant value;
    switch (index.column())
    {
        case CanPeriodicMessage::Name:
        {
            value = static_cast<QLineEdit *>(editor)->text();
            break;
        }
        case CanPeriodicMessage::Id:
        {
            value = static_cast<QLineEdit *>(editor)->text();
            break;
        }
        case CanPeriodicMessage::Chn:
        {
            value = static_cast<QComboBox *>(editor)->currentText();
            break;
        }
        case CanPeriodicMessage::Format:
        {
            value = static_cast<QComboBox *>(editor)->currentText();
            break;
        }
        case CanPeriodicMessage::DataLen:
        {
            value = static_cast<QComboBox *>(editor)->currentText();
            break;
        }
        case CanPeriodicMessage::Period:
        {
            value = static_cast<QSpinBox *>(editor)->value();
            break;
        }
        case CanPeriodicMessage::Bit0:
        case CanPeriodicMessage::Bit1:
        case CanPeriodicMessage::Bit2:
        case CanPeriodicMessage::Bit3:
        case CanPeriodicMessage::Bit4:
        case CanPeriodicMessage::Bit5:
        case CanPeriodicMessage::Bit6:
        case CanPeriodicMessage::Bit7:
        {
            value = static_cast<QLineEdit *>(editor)->text();
            break;
        }
        case CanPeriodicMessage::Comment:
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

void CanMsgDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}

void CanMsgDelegate::setCanSetChannel(bool can)
{
    m_canSetChn = can;
}

//void CanMsgDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
//{
//    QStyledItemDelegate::paint(painter, option, index);
//}

//bool CanMsgDelegate::editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index)
//{

//}
