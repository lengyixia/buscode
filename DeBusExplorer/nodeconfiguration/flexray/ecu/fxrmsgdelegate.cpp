#include "fxrmsgdelegate.h"
#include "fxrperiodicmessage.h"
#include "projectobject.h"
#include "appsingleton.h"

#include <QtMath>
#include <QLineEdit>
#include <QComboBox>
#include <QPlainTextEdit>

FxrMsgDelegate::FxrMsgDelegate(QList<FxrPeriodicMessage *> &fxrPeriodicMsgs, bool fromEcu, QObject *parent)
    : QStyledItemDelegate(parent)
    , m_fxrPeriodicMsgs(fxrPeriodicMsgs)
    , m_fromEcu(fromEcu)
{
}

QWidget *FxrMsgDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *editor = nullptr;
    switch (FxrMsgColumn(index.column()))
    {
        case FxrMsgColumn::Id:
        {
            editor = new QLineEdit(parent);
            break;
        }
        case FxrMsgColumn::Offset:
        {
            QComboBox *cb = new QComboBox(parent);
            for(int i =0;i<64;++i)
            {
                cb->addItem(QString::number(i));
            }
            editor = cb;
            break;
        }
        case FxrMsgColumn::Repetition:
        {
            QComboBox *cb = new QComboBox(parent);
            for(int i =0;i<7;++i)
            {
                cb->addItem(QString::number(qPow(2,i)));
            }
            editor = cb;
            break;
        }
        case FxrMsgColumn::Channel:
        {
            QComboBox *cb = new QComboBox(parent);
            QStringList chnList;
            if(m_fromEcu)
            {
                chnList << index.sibling(index.row(),static_cast<int>(FxrMsgColumn::Channel)).data().toString();
            }
            else
            {
                int num = AppSingleton<ProjectObject>::instance().getChannelNum(FLEXRAY);
                for(int i =1;i<=num;++i) chnList << QString("FlexRay-%1").arg(i);
            }
            cb->addItems(chnList);
            editor = cb;
            break;
        }
    case FxrMsgColumn::FlexrayChannel:
    {
        QComboBox *cb = new QComboBox(parent);
        QStringList fxrChnList = {"Channel_A", "Channel_B", "All_Channel"};
        cb->addItems(fxrChnList);
        editor = cb;
        break;
    }
        case FxrMsgColumn::Sync:
        {
            QComboBox *cb = new QComboBox(parent);
            cb->addItems(QStringList() << "None" << "Sync" << "Startup");
            editor = cb;
            break;
        }
//        case FxrMsgColumn::NF:
//        {
//            break;
//        }
//        case FxrMsgColumn::PP:
//        {
//            break;
//        }
        case FxrMsgColumn::DataLen:
        {
            QComboBox *cb = new QComboBox(parent);
            for(int i =0;i<=254;i+=2)
            {
                cb->addItem(QString::number(i));
            }
            editor = cb;
            break;
        }
//        case FxrMsgColumn::Enable:
//        {
//            break;
//        }
        case FxrMsgColumn::TxFlag:
        {
            QComboBox *cb = new QComboBox(parent);
            cb->addItems(QStringList() << "Event Triggered" << "Time Triggered");
            editor = cb;
            break;
        }
        case FxrMsgColumn::Bit0 ... FxrMsgColumn::Bit7:
        {
            QLineEdit *le = new QLineEdit(parent);
            QRegExp regExp("^[0-9a-fA-F]{1,2}$");
            le->setValidator(new QRegExpValidator(regExp, parent));
            editor = le;
            break;
        }
        case FxrMsgColumn::Comment:
        {
            editor = new QPlainTextEdit(parent);
            break;
        }
        default:
        {
            editor = QStyledItemDelegate::createEditor(parent, option, index);
            break;
        }
    }
    return editor;
}

void FxrMsgDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index,Qt::DisplayRole);
    switch (FxrMsgColumn(index.column()))
    {
        //QLineEdit
        case FxrMsgColumn::Id:
        case FxrMsgColumn::Bit0 ... FxrMsgColumn::Bit7:
        {
            QLineEdit *le = static_cast<QLineEdit*>(editor);
            le->setText(value.toString());
            break;
        }
        //QComboBox
        case FxrMsgColumn::Offset ... FxrMsgColumn::Sync:
        case FxrMsgColumn::DataLen:
        case FxrMsgColumn::TxFlag:
        {
            QComboBox *cb = static_cast<QComboBox*>(editor);
            int idx = cb->findText(value.toString());
            if(idx == -1) idx = 0;
            cb->setCurrentIndex(idx);
            break;
        }
        //QPlainTextEdit
        case FxrMsgColumn::Comment:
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

void FxrMsgDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QVariant value;
    switch (FxrMsgColumn(index.column()))
    {
        //QLineEdit
        case FxrMsgColumn::Id:
        case FxrMsgColumn::Bit0 ... FxrMsgColumn::Bit7:
        {
            value = static_cast<QLineEdit*>(editor)->text();
            break;
        }
        //QComboBox
        case FxrMsgColumn::Offset ... FxrMsgColumn::Sync:
        case FxrMsgColumn::DataLen:
        case FxrMsgColumn::TxFlag:
        {
            value = static_cast<QComboBox*>(editor)->currentText();
            break;
        }
        //QPlainTextEdit
        case FxrMsgColumn::Comment:
        {
            value = static_cast<QPlainTextEdit*>(editor)->toPlainText();
            break;
        }
        default:
        {
            QStyledItemDelegate::setEditorData(editor, index);
            break;
        }
    }
    model->setData(index,value);
}

void FxrMsgDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
