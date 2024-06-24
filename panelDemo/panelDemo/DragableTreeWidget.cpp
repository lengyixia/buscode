#include "DragableTreeWidget.h"
#include"GlobalDefine.h"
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
        mineData->setText(QString::number((int)item->type()));
        auto drag = new QDrag(this);
        drag->setMimeData(mineData);
       // drag->setPixmap(QPixmap(":/ICON/company_logo.png"));
        //drag->setHotSpot(QPoint(drag->pixmap().width()/2,drag->pixmap().height()/2));
        if(drag->exec(Qt::MoveAction)==Qt::IgnoreAction)
        {
            drag->deleteLater();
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


