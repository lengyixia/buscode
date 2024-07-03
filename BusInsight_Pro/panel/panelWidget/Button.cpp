#include "Button.h"
#include "ui_Button.h"

int Button::sm_widgetCount=-1;
Button::Button(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::Button)
{
    ui->setupUi(this);

    ++sm_widgetCount;
    auto name=tr("Button")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ModuleType::Button);
}

Button::~Button()
{
    delete ui;
}

void Button::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

void Button::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->groupBox->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->groupBox->setPalette(palette);
}

void Button::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->editInt(tr("Pressed Value"),m_pressedValue,1);
    editor->editInt(tr("Released Value"),m_releasedValue,1);
}

void Button::on_pushButton_clicked()
{

}

void Button::on_pushButton_pressed()
{
    if(!m_sig.m_sigName.isEmpty())
    {
       emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_pressedValue,10)) ;
    }
}

void Button::on_pushButton_released()
{
    if(!m_sig.m_sigName.isEmpty())
    {
       emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_releasedValue,10)) ;
    }
}
