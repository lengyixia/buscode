#include "A2lTreeView.h"
#include "a2ltreemodel.h"
#include"lasaLog.h"
#include"a2ltreemodel.h"
#include<QApplication>
#include<QDrag>
#include<QMimeData>
#include<QMouseEvent>

A2lTreeView::A2lTreeView(QWidget *parent):QTreeView{parent}
{
    setAcceptDrops(true);
    setMouseTracking(true);
}
void A2lTreeView::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        startPos = event->pos();
    }
    QTreeView::mousePressEvent(event);
}

void A2lTreeView::mouseMoveEvent(QMouseEvent *event)
{
    if(event->buttons() & Qt::LeftButton)
    {
        m_curIndex=indexAt(event->pos());
        emit sigDragedIndex(m_curIndex);
        auto distance = (event->pos() - startPos).manhattanLength();
        if(distance >= QApplication::startDragDistance())
        {
            performDrag();
        }
    }
    QTreeView::mouseMoveEvent(event);
}

void A2lTreeView::performDrag()
{
    if(m_curIndex.isValid())
    {
        auto mineData = new QMimeData();
        mineData->setText(m_curIndex.data().toString());
        auto drag = new QDrag(this);
        drag->setMimeData(mineData);
        drag->exec(Qt::MoveAction);
    }
}

void A2lTreeView::dragEnterEvent(QDragEnterEvent *event)
{
    //qDebug()<<event->source()->objectName();
    event->accept();
}

void A2lTreeView::dragMoveEvent(QDragMoveEvent *event)
{
    event->accept();
}

void A2lTreeView::dropEvent(QDropEvent *event)
{
    event->ignore();
}
