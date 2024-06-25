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
    else if(event->button() == Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&](){
            mp_editor->move(QCursor::pos());
            mp_editor->resize(300,600);
            mp_editor->exec();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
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

void PanelWidgetBase::addPropToEditor()
{
    mp_editor->setWindowIcon(QIcon(":/ICON/addSignal.png"));
    mp_editor->setWindowTitle(m_text);
    mp_editor->addEnum(tr("grayLine"),(int)LineType::BasicSettings);
    mp_editor->addStr(tr("Module Name"),m_moduleName);
    mp_editor->addStr(tr("Signal"),m_signal);
    mp_editor->addStr(tr("Text"),m_text);
    mp_editor->addColor(tr("Text Color"),m_textColor);
    mp_editor->addInt(tr("Width"),width());
    mp_editor->addInt(tr("Height"),height());
}

