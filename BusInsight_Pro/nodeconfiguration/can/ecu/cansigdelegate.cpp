#include "cansigdelegate.h"
#include "canperiodicmessage.h"
#include "cansigmodel.h"
#include <QDebug>
#include <QLineEdit>
#include <QComboBox>
#include "DBCHelper.h"
#include "databasemanager.h"

CanSigDelegate::CanSigDelegate(QList<CanPeriodicMessage*> &periodicMessages, QObject *parent)
    : QStyledItemDelegate(parent)
    , m_periodicMessages(periodicMessages)
{
}

QWidget *CanSigDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    const CanSigModel *model = static_cast<const CanSigModel*>(index.model());
    if(!model) return nullptr;
    int msgIdx = model->getActivedMsgIdx();
    if(msgIdx<0 || msgIdx>=m_periodicMessages.size()) return nullptr;

    CanPeriodicMessage *msgdata = m_periodicMessages[msgIdx];
    DataBaseManager &dbObj = AppSingleton<DataBaseManager>::instance();
    bool ok = false;
    auto message = dbObj.getDbcMessage(msgdata->getChnName(),msgdata->getId(),ok);
    if(!ok) return nullptr;

    auto it = message.m_signals.cbegin();
    for(int i =0;it!=message.m_signals.cend() && i<index.row();++i)
    {
        ++it;
    }
    if(it==message.m_signals.cend()) return nullptr;

    QWidget *editor = nullptr;
    CanSigColumn canSigCol = CanSigColumn(index.column());
    switch(canSigCol)
    {
        case CanSigColumn::RawValue:
        {
            QLineEdit *lineEdit = new QLineEdit(parent);
            //qDebug() << it->minimumPhyValue() << it->maximumPhyValue();
            QDoubleValidator *validator = new QDoubleValidator(
                it->minimumRawValue(),
                it->maximumRawValue(),
                2,
                editor);
            validator->setNotation(QDoubleValidator::StandardNotation);
            lineEdit->setValidator(validator);
            editor = lineEdit;
            break;
        }
        case CanSigColumn::PhyValue:
        {
            QStringList valueList = DBCHelper::getSignalDescriptionValues(&(it.value()));
            auto valuelist = DBCHelper::getSignalDescriptionPairs(&(it.value()));
            QStringList list;
            for(auto& p:valuelist)
            {
               list<<QString("[%1]%2").arg(p.first).arg(p.second);
            }

            std::sort(list.begin(),list.end());

            if(valueList.isEmpty())
            {
                QLineEdit *le = new QLineEdit(parent);
                QDoubleValidator *validator = new QDoubleValidator(
                    it->minimumPhyValue(),
                    it->maximumPhyValue(),
                    2,
                    editor);
                validator->setNotation(QDoubleValidator::StandardNotation);
                le->setValidator(validator);
                editor = le;
            }
            else
            {
                double p = 0;

//                it->processAsDouble((uint8_t*)m_periodicMessages.at(msgIdx)->getMessageRef().data(),p);
                QComboBox *cb = new QComboBox(parent);

//                for (int i = 0;i<valueList.count();i++)
//                {
//                    it->getValueDescriptionValue(valueList.at(i),p);
//                    QString pre = QString("[")+QString::number(p)+QString("]");
//                    cb->addItem(pre+valueList.at(i));
//                }

                for(auto it : list)
                {
                    cb->addItem(it);
                }

//                cb->addItems(valueList);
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

void CanSigDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QVariant value = index.model()->data(index,Qt::DisplayRole);
    CanSigColumn canSigCol = CanSigColumn(index.column());
    switch (canSigCol)
    {
        case CanSigColumn::RawValue:
        {
            QLineEdit *le = static_cast<QLineEdit*>(editor);
            le->setText(value.toString());
            return;
        }
        case CanSigColumn::PhyValue:
        {
            if(QLineEdit *le = qobject_cast<QLineEdit*>(editor))
            {
                le->setText(value.toString());
            }
            else
            {
                QComboBox *cb = qobject_cast<QComboBox *>(editor);
                cb->setCurrentText(value.toString());
            }
            return;
        }
        default:
        {
            return QStyledItemDelegate::setEditorData(editor, index);
        }
    }
}

void CanSigDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QVariant value;
    CanSigColumn canSigCol = CanSigColumn(index.column());
    switch (canSigCol)
    {
        case CanSigColumn::RawValue:
        {
            value = static_cast<QLineEdit*>(editor)->text();
            break;
        }
        case CanSigColumn::PhyValue:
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
            return QStyledItemDelegate::setModelData(editor, model, index);
        }
    }
    model->setData(index, value);
}

void CanSigDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
