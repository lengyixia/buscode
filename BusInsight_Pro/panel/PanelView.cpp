#include "PanelView.h"
#include"DropableGraphicsView.h"
#include"lasaLog.h"
#include"panelWidget/ProgressBar.h"
#include"panelWidget/ComboBox.h"
#include"panelWidget/Picture.h"
#include"panelWidget/lcd.h"
#include"ProgressBar.h"
#include"ComboBox.h"
#include"groupbox.h"
#include"Picture.h"
#include"panelWidget/clock.h"
#include"panelWidget/checkbox.h"
#include"AnalogGauge.h"
#include"ledbutton.h"
#include"StaticText.h"
#include"PanelWidgetBase.h"
#include"GlobalDefine.h"
#include"periodicmsgreceiver.h"
#include"appmessagebox.h"
#include"Button.h"
#include"TextEditor.h"
#include"doublespinbox.h"
#include"TrackBar.h"
#include"projectobject.h"
#include"MediaPlayer.h"
#include<QKeyEvent>
#include<QMouseEvent>
#include<QGraphicsScene>
#include<QGraphicsItem>
#include<QPainter>
#include<QProgressBar>
#include<QDebug>
#include<QDragEnterEvent>
#include<QMimeData>

PanelView::PanelView(QWidget *parent):QFrame(parent)
{
    setAcceptDrops(true);
}

PanelWidgetBase *PanelView::addModuleToScene(const int &moduleType)
{
    switch (moduleType)
    {
    case (int)ItemType::ProgressBar:
    {
        auto item=new ProgressBar(this);
        item->show();
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        //initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::ComboBox:
    {
        auto item=new ComboBox(this);
        item->show();
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        //initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::LED:
    {
        auto item=new LEDButton(this);
        item->show();
        m_lastNewItem =item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }

    case (int)ItemType::GroupBox:
    {
        auto item=new GroupBox(this);
        item->show();
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }

    case (int)ItemType::Picture:
    {
        auto item=new Picture(this);
        item->show();
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }
    case (int)ItemType::LCD:
    {
        auto item=new Lcd(this);
        item->show();
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }
    case (int)ItemType::AnalogGauge:
    {
        auto item=new AnalogGauge(this);
        item->show();
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }
    case (int)ItemType::StaticText:
    {
        auto item=new StaticText(this);
        item->show();
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }
    case (int)ItemType::Clock:
    {
        auto item=new Clock(this);
        item->show();
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }

    case (int)ItemType::CheckBox:
    {
        auto item=new CheckBox(this);
        item->show();
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }
    case (int)ItemType::Button:
    {
        auto item=new Button(this);
        item->show();
        item->setRunningMode(true);
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }
    case (int)ItemType::TextEditor:
    {
        auto item=new TextEditor(this);
        item->show();
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }
    case (int)ItemType::SpinBox:
    {
        auto item=new DoubleSpinBox(this);
        m_lastNewItem = item;
         m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }
    case (int)ItemType::TrackBar:
    {
        auto item=new TrackBar(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }
    case (int)ItemType::MediaPlayer:
    {
        auto item=new MediaPlayer(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        return item;
        break;
    }
    default:
    {
        return nullptr;
    }
    }
}

void PanelView::setItemZValue(PanelWidgetBase *item)
{

}

void PanelView::dragEnterEvent(QDragEnterEvent *event)
{
    if(m_isDragEnter==true)//二次进出
    {
        event->accept();
        return;
    }
    if (!event->mimeData()->hasText())
    {
        event->ignore();
        return;
    }

    auto moduleType=event->mimeData()->text().toInt();
    if (moduleType==0)
    {
        event->ignore();
        return;
    }
    m_isDragEnter=true;
    if(addModuleToScene(moduleType))
    {
        setItemZValue(m_lastNewItem);
        event->acceptProposedAction();
    }
    event->accept();
}

void PanelView::dropEvent(QDropEvent *event)
{
    sabug<<"event:"<<event->pos();
    //m_lastNewItem->move(QCursor::pos());
    m_isDragEnter=false;
    event->acceptProposedAction();
    event->ignore();
}

void PanelView::dragMoveEvent(QDragMoveEvent *event)
{
    if (m_lastNewItem==nullptr)
    {
        return event->ignore();
    }
    m_lastNewItem->move(event->pos());
    event->acceptProposedAction();
}
