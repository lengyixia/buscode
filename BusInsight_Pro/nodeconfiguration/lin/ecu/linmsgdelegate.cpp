#include "linmsgdelegate.h"
#include "linperiodicmessage.h"
#include "projectobject.h"
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPlainTextEdit>

LinMsgDelegate::LinMsgDelegate(QList<LinPeriodicMessage *> &linPeriodicMsgs, bool isMaster,bool isCustom, QObject *parent)
    : QStyledItemDelegate(parent)
    , m_linPeriodicMsgs(linPeriodicMsgs)
    , m_isMaster(isMaster)
    , m_isCustom(isCustom)
{
}

QWidget *LinMsgDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *editor = nullptr;
    switch (LinMsgColumn(index.column()))
    {
        case LinMsgColumn::Id:
        {
            /// @date: 2024.05.30 change by jyq
            /// @brief:增加输入限制
            QLineEdit *lineEdit = new QLineEdit(parent);
            QRegularExpressionValidator *validator = new QRegularExpressionValidator(QRegularExpression("^[0-3][0-9a-fA-F]*$"), lineEdit);
            lineEdit->setValidator(validator);
            editor = lineEdit;

            //editor = new QLineEdit(parent);
            break;
        }
        case LinMsgColumn::Channel:
        {
            QComboBox *cb = new QComboBox(parent);
            QStringList chnList;
            if(m_isMaster)
            {
                int num = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::LinChannel);
                for(int i =1;i<=num;++i) chnList << QString("LIN-%1").arg(i);
            }
            else
            {
                chnList << index.sibling(index.row(),static_cast<int>(LinMsgColumn::Channel)).data().toString();
            }
            cb->addItems(chnList);
            editor = cb;
            break;
        }
        case LinMsgColumn::DataLen:
        {
            if(!m_isCustom) return nullptr;

            QComboBox *cb = new QComboBox(parent);
            for(int i =0;i<=8;++i) cb->addItem(QString::number(i));
            editor = cb;
            break;
        }
        case LinMsgColumn::Delay:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0,100000);
            sb->setSingleStep(100);
            editor = sb;
            break;
        }
        case LinMsgColumn::Times:
        {
            QSpinBox *sb = new QSpinBox(parent);
            sb->setRange(0,100000);
            sb->setSingleStep(100);
            editor = sb;
            break;
        }
        case LinMsgColumn::Bit0:
        case LinMsgColumn::Bit1:
        case LinMsgColumn::Bit2:
        case LinMsgColumn::Bit3:
        case LinMsgColumn::Bit4:
        case LinMsgColumn::Bit5:
        case LinMsgColumn::Bit6:
        case LinMsgColumn::Bit7:
        {
            QLineEdit *le = new QLineEdit(parent);
            QRegExp regExp("^[0-9a-fA-F]{1,2}$");
            le->setValidator(new QRegExpValidator(regExp, parent));
            editor = le;
            break;
        }
        case LinMsgColumn::Comment:
        {
            editor = new QPlainTextEdit(parent);
            break;
        }
        default:
        {
            return QStyledItemDelegate::createEditor(parent, option, index);
        }
    }
    return editor;
}

void LinMsgDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index,Qt::DisplayRole);
    switch (LinMsgColumn(index.column()))
    {
        case LinMsgColumn::Id:
        case LinMsgColumn::Bit0:
        case LinMsgColumn::Bit1:
        case LinMsgColumn::Bit2:
        case LinMsgColumn::Bit3:
        case LinMsgColumn::Bit4:
        case LinMsgColumn::Bit5:
        case LinMsgColumn::Bit6:
        case LinMsgColumn::Bit7:
        {
            QLineEdit *le = static_cast<QLineEdit*>(editor);
            le->setText(value.toString());
            break;
        }
        case LinMsgColumn::Channel:
        case LinMsgColumn::DataLen:
        {
            QComboBox *cb = static_cast<QComboBox*>(editor);
            int idx = cb->findText(value.toString());
            if(idx == -1) idx = 0;
            cb->setCurrentIndex(idx);
            break;
        }
        case LinMsgColumn::Delay:
        {
            QSpinBox *sb = static_cast<QSpinBox*>(editor);
            sb->setValue(value.toInt());
            break;
        }
        case LinMsgColumn::Times:
        {
            QSpinBox *sb = static_cast<QSpinBox*>(editor);
            sb->setValue(value.toInt());
            break;
        }
        case LinMsgColumn::Comment:
        {
            QPlainTextEdit *pt = static_cast<QPlainTextEdit*>(editor);
            pt->setPlainText(value.toString());
            break;
        }
        default:
        {
            QStyledItemDelegate::setEditorData(editor, index);
            break;
        }
    }
}

void LinMsgDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QVariant value;
    switch (LinMsgColumn(index.column()))
    {
        case LinMsgColumn::Id:
        case LinMsgColumn::Bit0:
        case LinMsgColumn::Bit1:
        case LinMsgColumn::Bit2:
        case LinMsgColumn::Bit3:
        case LinMsgColumn::Bit4:
        case LinMsgColumn::Bit5:
        case LinMsgColumn::Bit6:
        case LinMsgColumn::Bit7:
        {
            value = static_cast<QLineEdit*>(editor)->text();
            break;
        }
        case LinMsgColumn::Channel:
        case LinMsgColumn::DataLen:
        {
            value = static_cast<QComboBox*>(editor)->currentText();
            break;
        }
        case LinMsgColumn::Delay:
        {
            value = static_cast<QSpinBox*>(editor)->value();
            break;
        }
        case LinMsgColumn::Times:
        {
            value = static_cast<QSpinBox*>(editor)->value();
            break;
        }
        case LinMsgColumn::Comment:
        {
            value = static_cast<QPlainTextEdit*>(editor)->toPlainText();
            break;
        }
        default:
        {
            return QStyledItemDelegate::setModelData(editor, model, index);
        }
    }
    model->setData(index,value);
}

void LinMsgDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
