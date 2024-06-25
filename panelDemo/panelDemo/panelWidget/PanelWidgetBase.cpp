#include"PanelWidgetBase.h"
#include"lasaLog.h"
#include<QDebug>
#include<QMouseEvent>
#include<QMenu>

PanelWidgetBase::PanelWidgetBase( QWidget *parent)
    :QWidget(parent)
{

}

void PanelWidgetBase::setModuleName(const QString &moduleName)
{
    sabug<<"moduleName:"<<moduleName;
    m_moduleName=moduleName;
}

void PanelWidgetBase::setText(const QString &text)
{
    m_text=text;
}

void PanelWidgetBase::mouseMoveEvent(QMouseEvent *event)
{
    if(m_isMousePress==true)
    {
        move(mapToParent(event->pos())-m_mousePoint);
    }
    else
    {
        QWidget::mouseMoveEvent(event);
    }
}

void PanelWidgetBase::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = true;
        m_mousePoint = event->pos();
    }
}

void PanelWidgetBase::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = false;
    }
    else
    {
        QWidget::mouseReleaseEvent(event);
    }
}

void PanelWidgetBase::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    editor->setWindowIcon(QIcon(":/ICON/addSignal.png"));
    editor->setWindowTitle(m_text);
    editor->addEnum(tr("grayLine"),(int)LineType::BasicSettings);
    editor->addStr(tr("Module Name"),m_moduleName);
    editor->addStr(tr("Signal"),m_signal);
    editor->addStr(tr("Text"),m_text);
    editor->addColor(tr("Text Color"),m_textColor);
    editor->addInt(tr("Width"),width());
    editor->addInt(tr("Height"),height());
}

