#include"McSubWidget.h"
#include"MValueWindow.h"
#include"GlobalDefine.h"
#include"lasaLog.h"
#include"MValueWindow.h"
#include"MGraphicsWindow.h"
#include"CurveWindow.h"
#include"CValueEditor.h"
#include<QDrag>
#include<QKeyEvent>
#include<QMouseEvent>
#include<QMimeData>
#include<QTimer>
#include<QMenu>
#include<QDragEnterEvent>

McSubWidget::McSubWidget(QWidget *parent) : QWidget(parent)
{
    setAcceptDrops(true);
}

void McSubWidget::dragEnterEvent(QDragEnterEvent *event)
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
    m_isDragEnter=true;
    event->accept();
    return QWidget::dragEnterEvent(event);
}

void McSubWidget::dragLeaveEvent(QDragLeaveEvent *event)
{
    if(m_lastNewWindow!=nullptr)
        //    {
        //        //emit m_lastNewItem->sigRemoveItem(m_lastNewItem);
        //        m_lastNewWindow->deleteLater();
        //    }
        event->accept();
    m_isDragEnter=false;
    //m_lastNewWindow->decreaseModuleCount(1);
    // QDrag::cancel();
    QWidget::dragLeaveEvent(event);
}

void McSubWidget::dropEvent(QDropEvent *event)
{
    sabug;
    auto moduleType=event->mimeData()->text().toInt();
    sabug<<"event->mimeData()->text():"<<event->mimeData()->text();
    if (moduleType==0)
    {
        event->ignore();
        return;
    }
    auto item=addWindow(moduleType);
    item->move(event->pos());
    m_isDragEnter=false;
    event->acceptProposedAction();
    QWidget::dropEvent(event);
}

//void McSubWidget::dragMoveEvent(QDragMoveEvent *event)
//{
//    if (m_lastNewWindow==nullptr)
//    {
//        return event->ignore();
//    }
//    m_lastNewWindow->move(event->pos());
//    event->acceptProposedAction();
//    update();
//    QWidget::dragMoveEvent(event);
//}

McViewBase* McSubWidget::addWindow(const int &windowType)
{
    switch (windowType)
    {
    case (int)ExplorerItemType::MeasurementItem:
    {
        QMenu menu;
        menu.addAction(tr("Measurement Value Window"),[&](){
            m_lastNewWindow=new MValueWindow{this};
        });
        menu.addAction(tr("Measurement Graphics Window"),[&](){
            m_lastNewWindow=new MGraphicsWindow{this};
        });
        if(menu.exec(QCursor::pos())!=nullptr)
        {
            m_lastNewWindow->show();
        }
        return m_lastNewWindow;
        break;
    }
    case (int)ExplorerItemType::CalibrationItem:
    {
        QMenu menu;
        menu.addAction(tr("Measurement Value Window"),[&](){
            m_lastNewWindow=new MValueWindow{this};
        });
        menu.addAction(tr("Measurement Graphics Window"),[&](){
            m_lastNewWindow=new MGraphicsWindow{this};
        });
        menu.addAction(tr("Calibratoin Value Window"),[&](){
            m_lastNewWindow=new CValueEditor{this};
        });
        menu.addAction(tr("Calibratoin Curve Window"),[&](){
            m_lastNewWindow=new CurveWindow{this};
        });
        if(menu.exec(QCursor::pos())!=nullptr)
        {
            m_lastNewWindow->show();
        }
        return m_lastNewWindow;
        break;
    }
    default:
    {
        sabug<<"windowType:"<<windowType;
        return nullptr;
    }
    }


}
