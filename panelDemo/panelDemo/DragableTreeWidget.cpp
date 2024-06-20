#include "DragableTreeWidget.h"
#include <QApplication>
#include <QDrag>
#include <QMimeData>
#include<QMouseEvent>

DragableTreeWidget::DragableTreeWidget(QWidget* parent)
    :QTreeWidget{parent}
{
    setAcceptDrops(true);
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
    if(event->buttons() & Qt::LeftButton)
    {
        if(int distance = (event->pos() - startPos).manhattanLength();
            distance >= QApplication::startDragDistance())
        {
            performDrag();
        }
    }
    QTreeWidget::mouseMoveEvent(event);
}

void DragableTreeWidget::performDrag()
{
    if(QTreeWidgetItem* item = currentItem();
        nullptr != item)
    {
        QMimeData* mineData = new QMimeData();
        mineData->setText(item->text(0));

        QDrag* drag = new QDrag(this);
        drag->setMimeData(mineData);
        drag->setPixmap(QPixmap(":/icon.jpg"));

        if(drag->exec(Qt::MoveAction) == Qt::MoveAction)
        {
            //delete item;
            //item = nullptr;
        }
    }
}

//void DragableTreeWidget::dragEnterEvent(QDragEnterEvent *event)
//{
//    DragableTreeWidget* source = reinterpret_cast<DragableTreeWidget*>(event->source());
//    if(nullptr != source && source != this)
//    {
//        event->setDropAction(Qt::MoveAction);
//        event->accept();
//    }
//}

void DragableTreeWidget::dragMoveEvent(QDragMoveEvent *event)
{
    DragableTreeWidget* source = reinterpret_cast<DragableTreeWidget*>(event->source());
    if(nullptr != source && source != this)
    {
        event->setDropAction(Qt::MoveAction);
        event->accept();
    }
}

//void DragableTreeWidget::dropEvent(QDropEvent *event)
//{
//    DragableTreeWidget* source = reinterpret_cast<DragableTreeWidget*>(event->source());
//    if(nullptr != source && source != this)
//    {
//        addItem(event->mimeData()->text());
//        event->setDropAction(Qt::MoveAction);
//        event->accept();
//    }
//}


