#include "cansigdelegate.h"
#include "canperiodicmessage.h"
#include "cansigmodel.h"
#include <QDebug>
#include <QLineEdit>
#include <QComboBox>
#include "DBCHelper.h"
#include "databasemanager.h"
#include "lasaLog.h"
#include "arxmllib.h"
#include "arxmlhandle.h"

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
    QWidget *editor = nullptr;
    CanPeriodicMessage *msgdata = m_periodicMessages[msgIdx];
    DataBaseManager &dbObj = AppSingleton<DataBaseManager>::instance();
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,msgdata->getChnName()));
    if(isArxml)
    {
        auto arxmlLib=dbObj.getCanArxmlLib(msgdata->getChnName());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return nullptr;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        auto frame=arxmlHandle->getCanFrameById(msgdata->getId());
        AutosarSignalPtr signalPtr=nullptr;
        int count=0;
        for(const auto &pdu:frame->containPdus)
        {
            auto containSignals=pdu->containSignals;
            for(const auto &signal:containSignals)
            {
                if(count==index.row())
                {
                    signalPtr=signal;
                }
                count++;
            }
        }
        if(!signalPtr)
            return nullptr;
        CanSigColumn canSigCol = CanSigColumn(index.column());
        switch (canSigCol)
        {
        case CanSigColumn::RawValue:
        {
            auto dec=signalPtr->getDecimalPlaces();
            QLineEdit *le = new QLineEdit(parent);
            QDoubleValidator *validator = new QDoubleValidator(
                        signalPtr->minimumRawValue(),
                        signalPtr->maximumRawValue(),
                        dec, //根据factor的位数确定phy可以输入多少位小数
                        le);
            validator->setNotation(QDoubleValidator::StandardNotation);
            le->setValidator(validator);
            editor = le;
            break;
        }
        case CanSigColumn::PhyValue:
        {
            QLineEdit *lineEdit = new QLineEdit(parent);
            QDoubleValidator *validator = new QDoubleValidator(
                        signalPtr->minimumPhyValue(),
                        signalPtr->maximumPhyValue(),
                        2,
                        lineEdit);
            validator->setNotation(QDoubleValidator::StandardNotation);
            lineEdit->setValidator(validator);
            editor = lineEdit;
            break;
        }
        case CanSigColumn::PhyDescription:
        {
            auto valueList=signalPtr->getSignalDescriptionValues();
            QStringList list;
            for(auto& p:valueList)
            {
                list<<QString("[%1]%2").arg(p.first).arg(p.second.data());
            }

            std::sort(list.begin(),list.end());

            if(valueList.size()==0)
            {
                QLineEdit *le = new QLineEdit(parent);
                QDoubleValidator *validator = new QDoubleValidator(
                            signalPtr->minimumPhyValue(),
                            signalPtr->maximumPhyValue(),
                            2,
                            editor);
                validator->setNotation(QDoubleValidator::StandardNotation);
                le->setValidator(validator);
                editor = le;
            }
            else
            {
                QComboBox *cb = new QComboBox(parent);
                for(auto& it : list)
                {
                    auto bg=it.indexOf('[')+1;
                    auto ed=it.indexOf(']');
                    auto mid=it.mid(bg,ed-bg);
                    cb->addItem(it,mid);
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
    }
    else
    {
        auto message = dbObj.getDbcMessagePtr(msgdata->getChnName(),msgdata->getId());
        if(!message)
            return nullptr;

        auto it = message->m_signals.cbegin();
        for(int i =0;it!=message->m_signals.cend() && i<index.row();++i)
        {
            ++it;
        }
        if(it==message->m_signals.cend()) return nullptr;

        CanSigColumn canSigCol = CanSigColumn(index.column());
        switch(canSigCol)
        {

        case CanSigColumn::RawValue:
        {
            auto factorDecimalPlaces = getDecimalPlaces(it.value()->factor);
            auto offsetDecimalPlaces = getDecimalPlaces(it.value()->offset);
            auto dec = factorDecimalPlaces > offsetDecimalPlaces ? factorDecimalPlaces : offsetDecimalPlaces;
            QLineEdit *le = new QLineEdit(parent);
            QDoubleValidator *validator = new QDoubleValidator(
                        it.value()->minimumRawValue(),
                        it.value()->maximumRawValue(),
                        dec, //根据factor的位数确定phy可以输入多少位小数
                        le);
            validator->setNotation(QDoubleValidator::StandardNotation);
            le->setValidator(validator);
            editor = le;
            break;
        }

        case CanSigColumn::PhyValue:
        {
            QLineEdit *lineEdit = new QLineEdit(parent);
            QDoubleValidator *validator = new QDoubleValidator(
                        it.value()->minimumPhyValue(),
                        it.value()->maximumPhyValue(),
                        2,
                        lineEdit);
            validator->setNotation(QDoubleValidator::StandardNotation);
            lineEdit->setValidator(validator);
            editor = lineEdit;
            break;

        }
        case CanSigColumn::PhyDescription:
        {
            QStringList valueList = DBCHelper::getSignalDescriptionValues(it.value().get());
            auto valuelist = DBCHelper::getSignalDescriptionPairs(it.value().get());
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
                            it.value()->minimumPhyValue(),
                            it.value()->maximumPhyValue(),
                            2,
                            editor);
                validator->setNotation(QDoubleValidator::StandardNotation);
                le->setValidator(validator);
                editor = le;
            }
            else
            {
                QComboBox *cb = new QComboBox(parent);
                for(auto& it : list)
                {
                    auto bg=it.indexOf('[')+1;
                    auto ed=it.indexOf(']');
                    auto mid=it.mid(bg,ed-bg);
                    cb->addItem(it,mid);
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
        QLineEdit *le = static_cast<QLineEdit*>(editor);
        le->setText(value.toString());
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
        qDebug()<<"value"<<value;
        break;
    }
    case CanSigColumn::PhyValue:
    {
        value = static_cast<QLineEdit*>(editor)->text();
        break;
    }
    case CanSigColumn::PhyDescription:
    {
        auto p=dynamic_cast<QLineEdit*>(editor);
        if(p)
            value = p->text();
        else
        {
            auto w=dynamic_cast<QComboBox*>(editor);
            if(w)
                value = w->currentData().toString();
            else
                value="";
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
    Q_UNUSED(index);
    editor->setGeometry(option.rect);
}

int CanSigDelegate::getDecimalPlaces(double factor) const
{
    // 将 double 转换为字符串
    std::ostringstream out;
    out << std::setprecision(16) << factor; // 设定精度为16位
    std::string factorStr = out.str();

    // 找到小数点的位置
    size_t decimalPos = factorStr.find('.');
    if (decimalPos == std::string::npos) {
        // 如果没有小数点，返回 0
        return 0;
    }

    // 计算小数点后面的位数
    size_t decimalPlaces = factorStr.length() - decimalPos - 1;

    // 去掉末尾的零
    while (factorStr.back() == '0') {
        factorStr.pop_back();
        decimalPlaces--;
    }

    return decimalPlaces;
}
