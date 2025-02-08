#include"DragableTreeWidget.h"
#include"GlobalDefine.h"
#include"lasaLog.h"
#include<QApplication>
#include<QDrag>
#include<QMimeData>
#include<QMouseEvent>

DragableTreeWidget::DragableTreeWidget(QWidget* parent)
    :QTreeWidget{parent}
{
    setAcceptDrops(true);
    setMouseTracking(true);
    setContextMenuPolicy(Qt::CustomContextMenu);
}


void DragableTreeWidget::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        startPos = event->pos();
    }
    QTreeWidget::mousePressEvent(event);
}

void DragableTreeWidget::mouseMoveEvent(QMouseEvent *event)
{
    auto curItem=itemAt(event->pos());
    setCurrentItem(curItem);
    if(event->buttons() & Qt::LeftButton)
    {
        auto distance = (event->pos() - startPos).manhattanLength();
        if(distance >= QApplication::startDragDistance())
        {
            performDrag();
        }
    }
    QTreeWidget::mouseMoveEvent(event);
}

void DragableTreeWidget::performDrag()
{
    auto item = currentItem();
    if(item!=nullptr )
    {
        auto mineData = new QMimeData();
        mineData->setText(QString::number((int)item->type())+";"+item->text(0));
        auto drag = new QDrag(this);
        drag->setMimeData(mineData);
        drag->exec(Qt::MoveAction);
    }
}

void DragableTreeWidget::dragEnterEvent(QDragEnterEvent *event)
{
    //qDebug()<<event->source()->objectName();
    event->accept();
}

void DragableTreeWidget::dragMoveEvent(QDragMoveEvent *event)
{
    event->accept();
}

void DragableTreeWidget::dropEvent(QDropEvent *event)
{
    event->ignore();
}


