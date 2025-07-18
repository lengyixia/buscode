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
        auto factorDecimalPlaces = getDecimalPlaces(fbSig->m_factor);
        auto offsetDecimalPlaces = getDecimalPlaces(fbSig->m_offset);
        auto dec = factorDecimalPlaces > offsetDecimalPlaces ? factorDecimalPlaces : offsetDecimalPlaces;
            QLineEdit *lineEdit = new QLineEdit(parent);
            QDoubleValidator *validator = new QDoubleValidator(
                fbSig->minimumPhyValue(),
                fbSig->maximumPhyValue(),
                dec,
                editor);
            validator->setNotation(QDoubleValidator::StandardNotation);
            lineEdit->setValidator(validator);
            editor = lineEdit;
            break;
        }
        case FxrSigColumn::PhyDescription:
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
                for(const QString &s : dl)
                {
                    auto st=s.indexOf('[')+1;
                    auto dt=s.indexOf(']');
                    QString val=s.mid(st,dt-st);
                    cb->addItem(s,val);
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
            QLineEdit *le = static_cast<QLineEdit*>(editor);
            le->setText(value);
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
            value = static_cast<QLineEdit*>(editor)->text();
            break;
        }
        case FxrSigColumn::PhyDescription:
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
            return QStyledItemDelegate::setModelData(editor,model,index);
        }
    }
    model->setData(index, value);
}

void FxrSigDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}

int FxrSigDelegate::getDecimalPlaces(double factor) const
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
