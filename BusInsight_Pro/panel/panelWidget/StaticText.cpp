#include "StaticText.h"
#include "ui_StaticText.h"

int StaticText::sm_widgetCount=-1;

StaticText::StaticText(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::StaticText)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("StaticText"));
    setText(tr("Description")+QString::number(sm_widgetCount));
}

StaticText::~StaticText()
{
    delete ui;
}

QColor StaticText::getTextColor() const
{
    return PanelWidgetBase::getTextColor();
}

QColor StaticText::getBackgroundColor() const
{
    return m_backgroundColor;
}

QFont StaticText::getTextFont() const
{
    return ui->label->font();
}

int StaticText::getTextAlign() const
{
    return ui->label->alignment();
}

void StaticText::setBackgroundColor(QColor backgroundColor)
{
    m_backgroundColor = backgroundColor;
    updateLabel();
}

void StaticText::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void StaticText::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);

}

void StaticText::setTextFont(const QFont &textFont)
{
    ui->label->setFont(textFont);

}

void StaticText::setTextAlign(const int &textAlign)
{
    ui->label->setAlignment((Qt::Alignment)textAlign);
}

void StaticText::setRotationAngle(const int &rotationAngle)
{
    m_rotationAngle = rotationAngle;

}

void StaticText::updateLabel()
{
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,m_backgroundColor);
    ui->label->setPalette(palette);
}

void StaticText::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->editFont(tr("Text Font"),getTextFont());
    editor->editColor(tr("Background Color"),m_backgroundColor);
    editor->editEnum(tr("Text Align"),tr("Left"),QMap<QString,int>{{tr("Left"),1},{tr("Right"),2},{tr("Horizontal Center"),4}});
    editor->editInt(tr("Rotation Angle"),m_rotationAngle);
}

void StaticText::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&]()
        {
            auto editor=new PanelPropertyEditorDialog(this);
            connect(editor, &PanelPropertyEditorDialog::openPanelSiganelSelect,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::openPanelSiganelSelect);
            addPropToEditor(editor);
            editor->move(QCursor::pos());
            editor->resize(300,600);
            editor->show();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }
    PanelWidgetBase::mousePressEvent(event);
}
