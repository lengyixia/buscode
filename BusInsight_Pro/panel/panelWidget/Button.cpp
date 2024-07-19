#include "Button.h"
#include "ui_Button.h"

int Button::sm_widgetCount=-1;
Button::Button(QWidget *parent):PanelWidgetBase(parent),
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
    ui->pushButton->setStyleSheet("border:none;background-color:transparent;");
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
//    m_pressedValue=attri->getAttriValue("pressedValue").toInt();
//    m_releasedValue=attri->getAttriValue("releasedValue").toInt();
//    auto font=ui->pushButton->font();
//    font.setPointSize(attri->getAttriValue("buttonFontPointSize").toInt());
//    font.setBold(attri->getAttriValue("buttonFontBold").toBool());
//    font.setFamily(attri->getAttriValue("buttonFontFamily").toString());
//    ui->pushButton->setFont(font);
    PanelWidgetBase::loadCfg(attri);
}

void Button::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("pressedValue",m_pressedValue);
    attri->setAttribute("releasedValue",m_releasedValue);
    attri->setAttribute("backgroundColor",m_buttonBackgroundColor.rgb());
    attri->setAttribute("buttonFontPointSize",ui->pushButton->font().pointSize());
    attri->setAttribute("buttonFontBold",ui->pushButton->font().bold());
    attri->setAttribute("buttonFontFamily",ui->pushButton->font().family());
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
    auto qss=tr("background-color:%1;").arg(color2rgb(backgroundColor,"rgba"));
    sabug<<"qss:"<<qss;
    ui->pushButton->setStyleSheet(qss);
//    auto palette=ui->pushButton->palette();
//    palette.setColor(QPalette::ButtonText,backgroundColor);
//    ui->pushButton->setPalette(palette);
    m_buttonBackgroundColor=backgroundColor;
    ui->pushButton->update();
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
    //sabug<<"install:"<<install;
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
    //sabug<<"event->type():"<<event->type();
    if(event->type()==QEvent::MouseButtonPress)
    {
        PanelWidgetBase::mousePressEvent((QMouseEvent*)event);
    }
    else if(event->type()==QEvent::MouseMove)
    {
        PanelWidgetBase::mouseMoveEvent((QMouseEvent*)event);
    }
    else if(event->type()==QEvent::MouseButtonRelease)
    {
        PanelWidgetBase::mouseReleaseEvent((QMouseEvent*)event);
    }
    else
    {
        watched->event(event);
    }
    return false;
}

void Button::on_pushButton_pressed()
{
    sabug<<"on_pushButton_pressed";
    if(!m_sig.m_sigName.isEmpty())
    {
        emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(m_pressedValue,10)) ;
    }
}

void Button::on_pushButton_released()
{
    sabug<<"on_pushButton_released";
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
