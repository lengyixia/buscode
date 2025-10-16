#include "linsigdelegate.h"
#include "linperiodicmessage.h"
#include "linsigmodel.h"
#include "databasemanager.h"
#include "arxmllib.h"
#include "arxmlhandle.h"

#include <QLineEdit>
#include <QComboBox>

LinSigDelegate::LinSigDelegate(QList<LinPeriodicMessage *> &linPeriodicMsgs, QObject *parent)
    : QStyledItemDelegate(parent)
    , m_linPeriodicMsgs(linPeriodicMsgs)
{
}

QWidget *LinSigDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    const LinSigModel *model = static_cast<const LinSigModel*>(index.model());
    if(!model) return nullptr;
    int msgIdx = model->getActivedMsgIdx();
    if(msgIdx<0 || msgIdx>=m_linPeriodicMsgs.size()) return nullptr;

    QWidget *editor = nullptr;
    LinPeriodicMessage *linMsg = static_cast<LinPeriodicMessage*>(m_linPeriodicMsgs[msgIdx]);
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::LinChannel,linMsg->getChnName()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getLinArxmlLib(linMsg->getChnName());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return editor;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        auto frame=arxmlHandle->getLinFrameById(linMsg->getId());
        if(!frame)
            return editor;
        int count=0;
        AutosarSignalPtr objSignal=nullptr;
        for(const auto &pdu:frame->containPdus)
        {
            for(const auto &signal:pdu->containSignals)
            {
                if(count==index.row())
                {
                    objSignal=signal;
                    break;
                }
                count++;
            }
        }
        if(!objSignal)
            return editor;
        switch (LinSigColumn(index.column()))
        {
            case LinSigColumn::RawValue:
            {
                QLineEdit *lineEdit = new QLineEdit(parent);
                QDoubleValidator *validator = new QDoubleValidator(
                    objSignal->minimumRawValue(),
                    objSignal->maximumRawValue(),
                    2,
                    editor);
                validator->setNotation(QDoubleValidator::StandardNotation);
                lineEdit->setValidator(validator);
                editor = lineEdit;
                break;
            }
            case LinSigColumn::PhyValue:
            {
                QLineEdit *lineEdit = new QLineEdit(parent);
                QDoubleValidator *validator = new QDoubleValidator(
                    objSignal->minimumPhyValue(),
                    objSignal->maximumPhyValue(),
                    2,
                    editor);
                validator->setNotation(QDoubleValidator::StandardNotation);
                lineEdit->setValidator(validator);
                editor = lineEdit;
                break;
            }
            case LinSigColumn::SymbolicValue:
            {
                QComboBox *cb = new QComboBox(parent);
                QStringList strList;
                auto descriptions=objSignal->getSignalDescriptionValues();
                for (auto value : descriptions) {
                    strList.append(value.second.data());
                }
                cb->addItems(strList);
                if(cb->count()==0)
                {
                    cb->addItem("-");
                }
                editor = cb;
                break;
            }
            default:
            {
                return QStyledItemDelegate::createEditor(parent, option, index);
            }
        }
    }
    else
    {
        auto message = AppSingleton<DataBaseManager>::instance().getLdfFrame(linMsg->getChnName(),linMsg->getId());
        if(!message) return nullptr;

        auto sigMap = message->mySignals();
        if(index.row()>=sigMap.size()) return nullptr;
        auto it = sigMap.cbegin() + index.row();
        switch (LinSigColumn(index.column()))
        {
            case LinSigColumn::RawValue:
            {
                QLineEdit *lineEdit = new QLineEdit(parent);
                QDoubleValidator *validator = new QDoubleValidator(
                    it->signal->minimumRawValue(),
                    it->signal->maximumRawValue(),
                    2,
                    editor);
                validator->setNotation(QDoubleValidator::StandardNotation);
                lineEdit->setValidator(validator);
                editor = lineEdit;
                break;
            }
            case LinSigColumn::PhyValue:
            {
                QLineEdit *lineEdit = new QLineEdit(parent);
                QDoubleValidator *validator = new QDoubleValidator(
                    it->signal->minimumPhyValue(),
                    it->signal->maximumPhyValue(),
                    2,
                    editor);
                validator->setNotation(QDoubleValidator::StandardNotation);
                lineEdit->setValidator(validator);
                editor = lineEdit;
                break;
            }
            case LinSigColumn::SymbolicValue:
            {
                QComboBox *cb = new QComboBox(parent);
                cb->addItems(it->signal->getValueDescriptionTextAll());
                if(cb->count()==0)
                {
                    cb->addItem("-");
                }
                editor = cb;
                break;
            }
            default:
            {
                return QStyledItemDelegate::createEditor(parent, option, index);
            }
        }
    }

    return editor;
}

void LinSigDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString value = index.model()->data(index,Qt::DisplayRole).toString();
    switch (LinSigColumn(index.column()))
    {
        case LinSigColumn::RawValue:
        {
            QLineEdit *le = static_cast<QLineEdit*>(editor);
            le->setText(value);
            break;
        }
        case LinSigColumn::PhyValue:
        {
            QLineEdit *le = static_cast<QLineEdit*>(editor);
            le->setText(value);
            break;
        }
        case LinSigColumn::SymbolicValue:
        {
            QComboBox *cb = static_cast<QComboBox*>(editor);
            cb->setCurrentText(value);
        }
        default:
        {
            return QStyledItemDelegate::setEditorData(editor, index);
        }
    }
}

void LinSigDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QVariant value;
    switch (LinSigColumn(index.column()))
    {
        case LinSigColumn::RawValue:
        {
            value = static_cast<QLineEdit*>(editor)->text();
            break;
        }
        case LinSigColumn::PhyValue:
        {
            value = static_cast<QLineEdit*>(editor)->text();
            break;
        }
        case LinSigColumn::SymbolicValue:
        {
            value = static_cast<QComboBox*>(editor)->currentText();
            break;
        }
        default:
        {
            return QStyledItemDelegate::setModelData(editor,model,index);
        }
    }
    model->setData(index, value);
}

void LinSigDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
