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
    const int curRow = index.row();
    const int curCol = index.column();

    if(fbFrame->m_signals.size()<=curRow) return nullptr;
    auto values = fbFrame->m_signals.values();
    std::sort(values.begin(),values.end(),[](ASAM::FIBEX::FBSignal *lhs,ASAM::FIBEX::FBSignal *rhs){
        return lhs->name() < rhs->name();
    });
    auto fbSig = values[curRow];

    QWidget *editor = nullptr;
    switch (FxrSigColumn(curCol))
    {
        case FxrSigColumn::RawValue:
        {
            QLineEdit *lineEdit = new QLineEdit(parent);
            QDoubleValidator *validator = new QDoubleValidator(
                fbSig->minimumRawValue(),
                fbSig->maximumRawValue(),
                2,
                editor);
            validator->setNotation(QDoubleValidator::StandardNotation);
            lineEdit->setValidator(validator);
            editor = lineEdit;
            break;
        }
        case FxrSigColumn::PhyValue:
        {
            QStringList dl = fbSig->getValueDescriptionTextAll();
            if(dl.isEmpty())
            {
                QLineEdit *lineEdit = new QLineEdit(parent);
                QDoubleValidator *validator = new QDoubleValidator(
                            fbSig->minimumPhyValue(),
                            fbSig->maximumPhyValue(),
                            2,
                            editor);
                validator->setNotation(QDoubleValidator::StandardNotation);
                lineEdit->setValidator(validator);
                editor = lineEdit;
            }
            else
            {
                QComboBox *cb = new QComboBox(parent);
                qDebug()<<"creator";
                for(const QString &s : dl)
                {
                    cb->addItem(s);
                }
                editor = cb;
//                QComboBox *cb = new QComboBox(parent);
//                qDebug()<<"creator";
//                for(const QString &s : dl)
//                {
//                    cb->addItem(s);
//                }

//                editor = cb;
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
                value=value.insert(value.indexOf(']')+1,' ');//从界面获取的字符串在]后差个空格导致setCurrentText失败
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
