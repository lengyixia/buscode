#include "MCWidget.h"
#include<QMimeData>
#include<QLabel>
#include<QMenu>

MCWidget::MCWidget(QWidget *parent)
    : QWidget{parent}
{}

void MCWidget::dragEnterEvent(QDragEnterEvent *event)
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
}

void MCWidget::dragLeaveEvent(QDragLeaveEvent *event)
{
    // if(m_lastNewItem!=nullptr)
    // {
    //     emit m_lastNewItem->sigRemoveItem(m_lastNewItem);
    //     m_lastNewItem->deleteLater();
    // }
    // event->accept();
    // m_isDragEnter=false;
    // m_lastNewItem->decreaseModuleCount(1);
    // // QDrag::cancel();
    QWidget::dragLeaveEvent(event);
}

void MCWidget::dropEvent(QDropEvent *event)
{
    if(mp_a2lTreeModel==nullptr)
    {
        sabug<<"mp_a2lTreeModel==nullptr";
        return;
    }
    showFixPar();
    QMenu menu;
    menu.addAction(tr("Measurement Window"),[&](){
        auto item{new QLabel{event->mimeData()->text()+tr(" Measurement Window"),this}};
        item->setAlignment(Qt::AlignCenter);
        item->setStyleSheet("color:rgb(0,0,0);background-color: rgb(85, 255, 255);");
        item->resize(200,50);
        item->move(event->position().toPoint());
        item->show();
    });

    menu.addAction(tr("Calibration Window"),[&](){
        auto item{new QLabel{event->mimeData()->text()+tr(" Calibration Window"),this}};
        item->setAlignment(Qt::AlignCenter);
        item->setStyleSheet("color:rgb(0,0,0);background-color: rgb(85, 255, 255);");
        item->resize(200,50);
        item->move(event->position().toPoint());
        item->show();
    });

    menu.addAction(tr("Value Window"),[&](){
        auto item{new QLabel{event->mimeData()->text()+tr(" Value Window"),this}};
        item->setAlignment(Qt::AlignCenter);
        item->setStyleSheet("color:rgb(0,0,0);background-color: rgb(85, 255, 255);");
        item->resize(200,50);
        item->move(event->position().toPoint());
        item->show();
    });

    menu.addAction(tr("Curve Window"),[&](){
        auto item{new QLabel{event->mimeData()->text()+tr(" Curve Window"),this}};
        item->setAlignment(Qt::AlignCenter);
        item->setStyleSheet("color:rgb(0,0,0);background-color: rgb(85, 255, 255);");
        item->resize(200,50);
        item->move(event->position().toPoint());
        item->show();
    });

    menu.addAction(tr("Map Window"),[&](){
        auto item{new QLabel{event->mimeData()->text()+tr(" Map Window"),this}};
        item->setAlignment(Qt::AlignCenter);
        item->setStyleSheet("color:rgb(0,0,0);background-color: rgb(85, 255, 255);");
        item->resize(200,50);
        item->move(event->position().toPoint());
        item->show();
    });
    menu.exec(QCursor::pos());
    m_isDragEnter=false;
    event->acceptProposedAction();
    event->ignore();
    QWidget::dropEvent(event);
}

void MCWidget::dragMoveEvent(QDragMoveEvent *event)
{
    // if (m_lastNewItem==nullptr)
    // {
    //     return event->ignore();
    // }
    // m_lastNewItem->move(event->pos());
    // event->acceptProposedAction();
    // update();
    QWidget::dragMoveEvent(event);
}

void MCWidget::setA2lTreeModel(A2lTreeModel *a2lTreeModel)
{
    if(mp_a2lTreeModel==nullptr)
    {
       mp_a2lTreeModel=a2lTreeModel;
    }
    else
    {
        mp_a2lTreeModel->deleteLater();
        mp_a2lTreeModel=a2lTreeModel;
    }
}

void MCWidget::onDragedIndex(const QModelIndex &dragedIndex)
{
    m_dragedIndex=dragedIndex;
}

void MCWidget::showFixPar()
{
    //create a dialog window
    QMap<QString, QString> *param = mp_a2lTreeModel->getPar(m_dragedIndex);
    sabug<<"param:"<<*param;
}
