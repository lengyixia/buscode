#include "checkbox.h"
#include "ui_checkbox.h"

int CheckBox::sm_widgetCount=-1;
CheckBox::CheckBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::CheckBox)
{
    ui->setupUi(this);
    ++sm_widgetCount;

//    PanelWidgetBase::setModuleName(tr("LCD"));
//    PanelWidgetBase::setText(tr("CheckBox")+QString::number(sm_widgetCount));
//    ui->groupBox->setTitle(getText());

    setModuleName(tr("LCD"));
    setText(tr("CheckBox")+QString::number(sm_widgetCount));

    connect(ui->checkBox,&QCheckBox::stateChanged,this,&CheckBox::CheckBoxState);
}

void CheckBox::setText(const QString &text)
{
    ui->checkBox->setText(text);
    PanelWidgetBase::setText(text);
}

void CheckBox::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_checkedValue=attri->getAttriValue("checkedValue").toInt();
    m_uncheckedValue=attri->getAttriValue("uncheckedValue").toInt();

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
    editor->insertSplitLine(tr("General"));
    editor->editStr(tr("Display Only"),"1");
    editor->insertSplitLine(tr("Settings"));
    editor->editInt(tr("Checked Value"),m_checkedValue,1);
    editor->editInt(tr("UnChecked Value"),m_uncheckedValue,1);
    editor->insertSplitLine(tr("Symbol"));
    editor->editStr(tr("symbol"),"1");
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}

void CheckBox::DisPlay(const int &displayValue)
{
    ui->checkBox->setEnabled(displayValue);
}

void CheckBox::Textnameshow(const QString &textname)
{
    ui->checkBox->setText(textname);
}

void CheckBox::CheckBoxState(int state)
{
    if(state==Qt::Checked)
    {
        if(!m_sig.m_sigName.isEmpty())
        {
            emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_checkedValue,10)) ;
        }
    }
    else
    {
        if(!m_sig.m_sigName.isEmpty())
        {
            emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_uncheckedValue,10)) ;
        }
    }
}


