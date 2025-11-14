#include "canmsgdelegate.h"
#include <QDebug>
#include <QComboBox>
#include <QLineEdit>
#include <QSpinBox>
#include <QPlainTextEdit>
#include "canperiodicmessage.h"
#include "projectobject.h"
#include "appsingleton.h"
#include<QMessageBox>

static QStringList StdDataLengthList = QString("0,1,2,3,4,5,6,7,8").split(",");
static QStringList FdDataLengthList = QString("0,1,2,3,4,5,6,7,8,12,16,20,24,32,48,64").split(",");

static QString CANIdFormat = QString("^(0x|0X)?[0-9a-fA-F]{1,8}$");

CanMsgDelegate::CanMsgDelegate(QList<CanPeriodicMessage*> &periodicMessages,bool canSetChn, QObject *parent)
    : QStyledItemDelegate(parent)
    , m_periodicMessages(periodicMessages)
    , m_canSetChannel(canSetChn)
{
}

QWidget *CanMsgDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *editor = nullptr;
    CanMsgColumn canMsgCol = CanMsgColumn(index.column());
    switch (canMsgCol)
    {
        case CanMsgColumn::Name:
        case CanMsgColumn::Id:
        {
            QLineEdit *lineEdit = new QLineEdit(parent);
            QRegularExpression regex(CANIdFormat);
            QRegularExpressionValidator *validator = new QRegularExpressionValidator(regex, lineEdit);
            lineEdit->setValidator(validator);
            editor = lineEdit;
            break;
        }
        case CanMsgColumn::Channel:
        {
            QComboBox *cb = new QComboBox(parent);
            QStringList showList;
            if(m_canSetChannel)
            {
                int num = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::CanChannel);
                for(int i =1;i<=num;++i) showList << QString("CAN-%1").arg(i);
            }
            if(showList.isEmpty())
                showList << index.sibling(index.row(),static_cast<int>(CanMsgColumn::Channel)).data().toString();
            cb->addItems(showList);
            editor = cb;
            break;
        }
        case CanMsgColumn::Format:
        {
            QComboBox *cb = new QComboBox(parent);
            cb->addItems(QStringList() << "CAN STD" << "CAN FD");
            editor = cb;
            break;
        }
        case CanMsgColumn::DataLen:
        {
            QComboBox *cb = new QComboBox(parent);
            QStringList texts;
            QString format = index.sibling(index.row(),static_cast<int>(CanMsgColumn::Format)).data().toString();
            cb->addItems(format == "CAN STD" ? StdDataLengthList : FdDataLengthList);
            editor = cb;
            break;
        }
        case CanMsgColumn::Period:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0,100000);
            sb->setSingleStep(100);
            editor = sb;
            break;
        }
        case CanMsgColumn::Delay:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0,100000);
            sb->setSingleStep(100);
            editor = sb;
            break;
        }
        case CanMsgColumn::Times:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0, 100000000);
            sb->setSingleStep(1);
            editor = sb;
            break;
        }
        case CanMsgColumn::Bit0:
        case CanMsgColumn::Bit1:
        case CanMsgColumn::Bit2:
        case CanMsgColumn::Bit3:
        case CanMsgColumn::Bit4:
        case CanMsgColumn::Bit5:
        case CanMsgColumn::Bit6:
        case CanMsgColumn::Bit7:
        {
            QLineEdit *le = new QLineEdit(parent);
            QRegExp regExp("^[0-9a-fA-F]{1,2}$");
            le->setValidator(new QRegExpValidator(regExp, parent));
            editor = le;
            break;
        }
        case CanMsgColumn::Add:
        {
            editor = new QLineEdit(parent);
            break;
        }
        case CanMsgColumn::Comment:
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
    CanMsgColumn canMsgCol = CanMsgColumn(index.column());
    switch (canMsgCol)
    {
        case CanMsgColumn::Name:
        case CanMsgColumn::Id:
        case CanMsgColumn::Bit0:
        case CanMsgColumn::Bit1:
        case CanMsgColumn::Bit2:
        case CanMsgColumn::Bit3:
        case CanMsgColumn::Bit4:
        case CanMsgColumn::Bit5:
        case CanMsgColumn::Bit6:
        case CanMsgColumn::Bit7:
        {
            QLineEdit *le = static_cast<QLineEdit *>(editor);
            le->setText(value.toString());
            break;
        }
        case CanMsgColumn::Channel:
        case CanMsgColumn::Format:
        case CanMsgColumn::DataLen:
        {
            QComboBox *cb = static_cast<QComboBox *>(editor);
            int idx = cb->findText(value.toString());
            if (idx == -1) idx = 0;
            cb->setCurrentIndex(idx);
            break;
        }
        case CanMsgColumn::Period:
        case CanMsgColumn::Delay:
        case CanMsgColumn::Times:
        {
            QSpinBox *sb = static_cast<QSpinBox *>(editor);
            sb->setValue(value.toInt());
            break;
        }
        case CanMsgColumn::Comment:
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

void CanMsgDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QVariant value;
    CanMsgColumn canMsgCol = CanMsgColumn(index.column());
    switch (canMsgCol)
    {
        case CanMsgColumn::Name:
        {
            value = static_cast<QLineEdit *>(editor)->text();
            break;
        }
        case CanMsgColumn::Id:
        {
            auto idStr= static_cast<QLineEdit *>(editor)->text();
            bool ok{false};
            auto idInt{idStr.toUInt(&ok,16)};
            if(ok&&idInt<=0x1fffffff)
            {
                value=idStr;
            }
            else if(idInt>0x1fffffff)
            {
                QMessageBox::information(nullptr,tr("Out of Range"),tr("Valid CAN ID Range:0x0~0x1FFFFFFF"));
                if(idStr.left(2).toLower()=="0x")
                {
                    idStr[2]='1';
                }
                else
                {
                    idStr[0]='1';
                }
                value=idStr;
            }
            else if(!ok)
            {
                QMessageBox::information(nullptr,tr("Invalid Input"),tr("Please Enter Valid CAN ID."));
            }
            break;
        }
        case CanMsgColumn::Channel:
        {
            value = static_cast<QComboBox *>(editor)->currentText();
            break;
        }
        case CanMsgColumn::Format:
        {
            value = static_cast<QComboBox *>(editor)->currentText();
            break;
        }
        case CanMsgColumn::DataLen:
        {
            value = static_cast<QComboBox *>(editor)->currentText();
            break;
        }
        case CanMsgColumn::Period:
        {
            value = static_cast<QSpinBox *>(editor)->value();
            break;
        }
        case CanMsgColumn::Bit0:
        case CanMsgColumn::Bit1:
        case CanMsgColumn::Bit2:
        case CanMsgColumn::Bit3:
        case CanMsgColumn::Bit4:
        case CanMsgColumn::Bit5:
        case CanMsgColumn::Bit6:
        case CanMsgColumn::Bit7:
        {
            value = static_cast<QLineEdit *>(editor)->text();
            break;
        }
        case CanMsgColumn::Comment:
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

