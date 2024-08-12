#include "checkbox.h"
#include "ui_checkbox.h"

int CheckBox::sm_widgetCount=-1;
CheckBox::CheckBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::CheckBox)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("CheckBox")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::CheckBox,signalType::signalAll,component::SendData);
    ui->checkBox->setCursor(Qt::ArrowCursor);
    ui->label->setCursor(Qt::ArrowCursor);
    connect(ui->checkBox,&QCheckBox::stateChanged,this,&CheckBox::CheckBoxState);
    setMouseTracking(true);

}

void CheckBox::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void CheckBox::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
}

void CheckBox::setcheckedValue(const int &checkedValue)
{
    m_checkedValue=checkedValue;
    if(ui->checkBox->isChecked())
    {
        if (!m_sig.m_sigName.isEmpty())
        {
            QString valueStr = QString::number(m_checkedValue, 10);
            emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, valueStr);
        }
    }
    sabug<<checkedValue;
}

void CheckBox::setuncheckedValue(const int &uncheckedValue)
{

    m_uncheckedValue=uncheckedValue;
    if(!ui->checkBox->isChecked())
    {
        if (!m_sig.m_sigName.isEmpty())
        {
            QString valueStr = QString::number(m_uncheckedValue, 10);
            emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, valueStr);
        }
    }
    sabug<<uncheckedValue;
}

void CheckBox::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_checkedValue=attri->getAttriValue("checkedValue").toInt();
    m_uncheckedValue=attri->getAttriValue("uncheckedValue").toInt();
    if (!m_sig.m_sigName.isEmpty())
    {
        int valueToSend = (ui->checkBox->isChecked()) ? m_checkedValue : m_uncheckedValue;
        QString valueStr = QString::number(valueToSend, 10);
        emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, valueStr);
    }
}

void CheckBox::saveCfg(PAttriArray &attri)
{
    qDebug()<<"PanelWidgetBase::saveCfg(attri);";
    PanelWidgetBase::saveCfg(attri);
    qDebug()<<"attri->setAttribute(,m_pressedValue);";
    attri->setAttribute("checkedValue",m_checkedValue);
    attri->setAttribute("uncheckedValue",m_uncheckedValue);
}



CheckBox::~CheckBox()
{
    delete ui;
}

void CheckBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    if(m_type==signalType::signalDiscrete)//离散量
    {
        editor->editCheck("CheckedValue",tr("Checked Value"),m_map,CheckMap[m_checkedValue]);
        editor->editCheck("UnCheckedValue",tr("UnChecked Value"),m_map,CheckMap[m_uncheckedValue]);
    }
    else
    {
        editor->editInt("CheckedValue",tr("Checked Value"),m_checkedValue,1);
        editor->editInt("UnCheckedValue",tr("UnChecked Value"),m_uncheckedValue,1);
    }
}

void CheckBox::updateAppearanceBySignal(const signalInfo &signal)
{
    m_checkedValue=0;
    m_uncheckedValue=0;
    CheckMap.clear();
    m_type=signal.type;
    m_map=signal.m_valueList;
    if(m_type==signalType::signalDiscrete)
    {
        for(int i =0;i<m_map.size();i++)
        {
            QString item=m_map.at(i);
            int endIndex = item.indexOf(']');
            if (endIndex != -1)
            {
                // 提取数字部分（包括'['但不包括']'）
                QString numberPart = item.mid(1, endIndex - 1);
                CheckMap[numberPart.toInt()]=item;
            }
        }
        sabug<<"我的check:"<<CheckMap;
    }
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}

void CheckBox::customInstallFilter(bool install)
{


    if(install)
    {
        ui->label->installEventFilter(this);
    }
    else
    {
        ui->label->removeEventFilter(this);
    }

}

void CheckBox::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void CheckBox::CheckBoxState(int state)
{
    if (!m_sig.m_sigName.isEmpty())
    {
        int valueToSend = (state == Qt::Checked) ? m_checkedValue : m_uncheckedValue;
        QString valueStr = QString::number(valueToSend, 10);
        emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, valueStr);
    }
}

bool CheckBox::eventFilter(QObject *watched, QEvent *event)
{
    if(event->type()==QEvent::MouseButtonPress||event->type()==QEvent::MouseButtonDblClick)
    {
        if(((QMouseEvent*)event)->button()==Qt::LeftButton)
        {
            if(ui->checkBox->isChecked())
            {
                ui->checkBox->setChecked(false);
            }
            else
            {
                ui->checkBox->setChecked(true);
            }
        }

    }
    return watched->event(event);
}


