#include"LightDisplay.h"
#include"lasaLog.h"
#include<QMouseEvent>
#include<QMenu>

int LightDisplay::sm_widgetCount=-1;

LightDisplay::LightDisplay(QWidget *parent):PanelWidgetBase(parent)
{
    setModuleName(tr("LightDisplay"));
    ++sm_widgetCount;
    setText(tr("LightDisplay")+QString::number(sm_widgetCount));
}

void LightDisplay::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::RightButton)
    {
        if(mp_editor==nullptr)
        {
            mp_editor=new PanelPropertyEditorDialog(this);
            addPropToEditor();
            mp_editor->setAttribute(Qt::WA_DeleteOnClose);
        }
        QMenu menu;
        menu.addAction(tr("Configure"),[&](){
            mp_editor->move(QCursor::pos());
            mp_editor->resize(300,400);
            mp_editor->exec();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
        event->accept();
        return;
    }
    else
    {
        PanelWidgetBase::mousePressEvent(event);
    }
}

void LightDisplay::setText(const QString &text)
{
    sabug<<"text:"<<text;
    PanelWidgetBase::setText(text);
}

void LightDisplay::addPropToEditor()
{
    PanelWidgetBase::addPropToEditor();
}

void LightDisplay::setTextColor(const QColor &textColor)
{
    PanelWidgetBase::setTextColor(textColor);
}


