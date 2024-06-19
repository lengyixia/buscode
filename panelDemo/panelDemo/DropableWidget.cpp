#include "DropableWidget.h"
#include "DragableTreeWidget.h"
#include "panelWidget/MoveableLabel.h"
#include <QApplication>
#include <QDrag>
#include <QMimeData>
#include<QMouseEvent>
#include<QLabel>
#include<QDebug>
#include<QLine>

DropableWidget::DropableWidget(QWidget* parent)
    :QWidget{parent}
{
    setAcceptDrops(true);
}

void DropableWidget::onDrawLine()
{
    setCursor(Qt::CrossCursor);
    m_drawLineClickCount=2;
}

void DropableWidget::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        startPos = event->pos();
        if(m_drawLineClickCount==2)
        {
            m_curLine=new QLineF(startPos,startPos);


            --m_drawLineClickCount;
        }
        else if(m_drawLineClickCount==1)
        {
            m_curLine->setP2(startPos);
            setCursor(Qt::ArrowCursor);
            --m_drawLineClickCount;
        }
    }
    QWidget::mousePressEvent(event);
}

void DropableWidget::mouseMoveEvent(QMouseEvent *event)
{
//    if(event->buttons() & Qt::LeftButton)
//    {
        if(m_drawLineClickCount==1)
        {
            m_curLine->setP2(QCursor::pos());
            qDebug()<<"m_curLine:"<<m_curLine;
        }
//    }
    QWidget::mouseMoveEvent(event);
}

//void DropableWidget::performDrag()
//{
//    if(QListWidgetItem* item = currentItem();
//        nullptr != item)
//    {
//        QMimeData* mineData = new QMimeData();
//        mineData->setText(item->text());

//        QDrag* drag = new QDrag(this);
//        drag->setMimeData(mineData);
//        drag->setPixmap(QPixmap(":/icon.jpg"));

//        if(drag->exec(Qt::MoveAction) == Qt::MoveAction)
//        {
//            delete item;
//            item = nullptr;
//        }
//    }
//}

void DropableWidget::dragEnterEvent(QDragEnterEvent *event)
{
    DragableTreeWidget* source = reinterpret_cast<DragableTreeWidget*>(event->source());
    if(nullptr != source)
    {
        event->setDropAction(Qt::MoveAction);
        event->accept();
    }
}

void DropableWidget::dragMoveEvent(QDragMoveEvent *event)
{
//    DragableTreeWidget* source = reinterpret_cast<DragableTreeWidget*>(event->source());
//    if(nullptr != source )
//    {
//        event->setDropAction(Qt::MoveAction);
//        event->accept();
//    }
}

void DropableWidget::dropEvent(QDropEvent *event)
{
    qDebug()<<"lasa0";
    DragableTreeWidget* source = reinterpret_cast<DragableTreeWidget*>(event->source());
    if(nullptr != source &&(!event->mimeData()->text().isEmpty()))
    {
        qDebug()<<"lasa0"<<event->mimeData()->text();
        auto newItem{new MoveableLabel(event->mimeData()->text(),this)};
        qDebug()<<"newItem->text()"<<newItem->text();
        newItem->move(event->pos());
        newItem->resize(100,100);
        newItem->setStyleSheet("QLabel{background-color: rgb(85, 255, 255);}");

        newItem->show();
        event->setDropAction(Qt::MoveAction);
        event->ignore();
    }
}

void DropableWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    if(m_curLine!=nullptr)
    painter.drawLine(*m_curLine);
//    QWidget::event(event);
}



