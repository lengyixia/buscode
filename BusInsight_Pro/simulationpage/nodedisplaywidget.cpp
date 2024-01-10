#include "nodedisplaywidget.h"
#include <QDebug>
#include <QEvent>
#include <QMouseEvent>
#include <QPainter>

NodeDisplayWidget::NodeDisplayWidget(const QString &bkPixPath, QWidget *parent)
    : QWidget(parent)
{
    this->installEventFilter(this);
    setBkPixmap(bkPixPath);
}

void NodeDisplayWidget::setBkPixmap(const QString &bkPixPath)
{
    m_bkPixmap.reset(new QPixmap(bkPixPath));
    update();
}

bool NodeDisplayWidget::eventFilter(QObject *watched, QEvent *event)
{
    if(watched == this)
    {
        QMouseEvent *me = static_cast<QMouseEvent*>(event);
        if(event->type() == QEvent::MouseButtonDblClick)
        {
            if(me->button() == Qt::LeftButton)
            {
                emit leftButtonDoubleClicked();
                return true;
            }
        }
        else if(event->type() == QEvent::MouseButtonRelease)
        {
            if(me->button() == Qt::LeftButton)
            {
                emit leftButtonClicked();
                return true;
            }
            else if(me->button() == Qt::RightButton)
            {
                emit rightButtonClicked();
                return true;
            }
        }
    }
    return QWidget::eventFilter(watched,event);
}

void NodeDisplayWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.drawPixmap(0,0,this->size().width(),this->size().height(),*m_bkPixmap.data());
}
