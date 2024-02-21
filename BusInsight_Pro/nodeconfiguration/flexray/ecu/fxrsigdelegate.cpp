#include "fxrsigdelegate.h"
#include "fxrperiodicmessage.h"
#include "fxrsigmodel.h"
#include "databasemanager.h"

#include <QLineEdit>
#include <QComboBox>

FxrSigDelegate::FxrSigDelegate(QList<FxrPeriodicMessage *> &fxrPeriodicMsgs, QObject *parent)
    : QStyledItemDelegate(parent)
    , m_fxrPeriodicMsgs(fxrPeriodicMsgs)
{
}

QWidget *FxrSigDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    auto model = static_cast<const FxrSigModel*>(index.model());
    if(!model) return nullptr;
    int msgIdx = model->getActivedMsgIdx();
    if(msgIdx<0 || msgIdx>=m_fxrPeriodicMsgs.size()) return nullptr;

    auto fxrMsg = static_cast<FxrPeriodicMessage*>(m_fxrPeriodicMsgs[msgIdx]);
    QString chnName = fxrMsg->getChnName();
    FibexFrameKey key(fxrMsg->getId(),fxrMsg->getOffset(),fxrMsg->getRepetition());
    auto fbFrame = AppSingleton<DataBaseManager>::instance().getFbFrame(chnName,key);
    if(!fbFrame) return nullptr;

    auto sigMap = fbFrame->m_signals;
    if(sigMap.count()<index.row()) return nullptr;
    auto it = sigMap.cbegin() + index.row();

    QWidget *editor = nullptr;
    switch (FxrSigColumn(index.column()))
    {
        case FxrSigColumn::RawValue:
        {
            QLineEdit *lineEdit = new QLineEdit(parent);
            QDoubleValidator *validator = new QDoubleValidator(
                it.value()->minimumRawValue(),
                it.value()->maximumRawValue(),
                2,
                editor);
            validator->setNotation(QDoubleValidator::StandardNotation);
            lineEdit->setValidator(validator);
            editor = lineEdit;
            break;
        }
        case FxrSigColumn::PhyValue:
        {
            QStringList dl = it.value()->getValueDescriptionTextAll();
            if(dl.isEmpty())
            {
                QLineEdit *lineEdit = new QLineEdit(parent);
                QDoubleValidator *validator = new QDoubleValidator(
                            it.value()->minimumPhyValue(),
                            it.value()->maximumPhyValue(),
                            2,
                            editor);
                validator->setNotation(QDoubleValidator::StandardNotation);
                lineEdit->setValidator(validator);
                editor = lineEdit;
            }
            else
            {
                QComboBox *cb = new QComboBox(parent);
                for(const QString &s : dl)
                {
                    cb->addItem(s);
                }
                editor = cb;
            }
            break;
        }
        default:
        {
            return QStyledItemDelegate::createEditor(parent, option, index);
        }
    }
    return editor;
}

void FxrSigDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString value = index.model()->data(index,Qt::DisplayRole).toString();
    switch (FxrSigColumn(index.column()))
    {
        case FxrSigColumn::RawValue:
        {
            QLineEdit *le = static_cast<QLineEdit*>(editor);
            le->setText(value);
            break;
        }
        case FxrSigColumn::PhyValue:
        {
            if(QLineEdit *le = qobject_cast<QLineEdit*>(editor))
            {
                le->setText(value);
            }
            else
            {
                QComboBox *cb = qobject_cast<QComboBox *>(editor);
                cb->setCurrentText(value);
            }
            break;
        }
        default:
        {
            return QStyledItemDelegate::setEditorData(editor, index);
        }
    }
}

void FxrSigDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QVariant value;
    switch (FxrSigColumn(index.column()))
    {
        case FxrSigColumn::RawValue:
        {
            value = static_cast<QLineEdit*>(editor)->text();
            break;
        }
        case FxrSigColumn::PhyValue:
        {
            if(QLineEdit *le = qobject_cast<QLineEdit*>(editor))
            {
                value = le->text();
            }
            else
            {
                QComboBox *cb = qobject_cast<QComboBox *>(editor);
                value = cb->currentText();
            }
            break;
        }
        default:
        {
            return QStyledItemDelegate::setModelData(editor,model,index);
        }
    }
    model->setData(index, value);
}

void FxrSigDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
