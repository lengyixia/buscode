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
    setModuleType(ItemType::Button,signalType::signalAll,component::SendData);
    ui->pushButton->installEventFilter(this);
    ui->pushButton->setMouseTracking(true);
    ui->pushButton->setCursor(Qt::ArrowCursor);
    setMouseTracking(true);
    m_enterBorderWidth=2;
    m_leaveBorderWidth=1;
}

Button::~Button()
{
    delete ui;
}

void Button::setText(const QString &text)
{
    ui->pushButton->setText(text);
    PanelWidgetBase::setText(text);
}

void Button::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->pushButton->palette();
    palette.setColor(QPalette::ButtonText,color);
    ui->pushButton->setPalette(palette);
}

void Button::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_pressedValue=attri->getAttriValue("pressedValue").toInt();
    m_releasedValue=attri->getAttriValue("releasedValue").toInt();
}

void Button::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("pressedValue",m_pressedValue);
    attri->setAttribute("releasedValue",m_releasedValue);
}

void Button::setRunningMode(bool mode)
{
    m_isRunningMode=mode;
}

void Button::setFont(const QFont &font)
{
    ui->pushButton->setFont(font);
}

void Button::setBackgroundColor(const QColor &backgroundColor)
{
    ui->pushButton->setStyleSheet("background-color:"+color2rgb(backgroundColor,"rgba")+";");
    m_buttonBackgroundColor=backgroundColor;
}

void Button::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    editor->editFont("Font",ui->pushButton->font());
    editor->editColor("Background Color",m_buttonBackgroundColor);
    editor->editInt(tr("Pressed Value"),m_pressedValue,1);
    editor->editInt(tr("Released Value"),m_releasedValue,1);
}


void Button::customInstallFilter(bool install)
{
    if(install)
    {
        ui->pushButton->installEventFilter(this);
    }
    else
    {
        ui->pushButton->removeEventFilter(this);
    }
}

bool Button::eventFilter(QObject *watched, QEvent *event)
{
    PanelWidgetBase::event(event);
    return false;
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



void Button::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal)
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}
