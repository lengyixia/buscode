#include "VideoWidget.h"
#include<QWidget>
#include<QVideoWidget>
#include<QWheelEvent>

VideoWidget::VideoWidget(QWidget *parent): QVideoWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
}

void VideoWidget::keyPressEvent(QKeyEvent *event)
{
    //emit pressEvent(event);
    return QVideoWidget::keyPressEvent(event);
}

void VideoWidget::mouseDoubleClickEvent(QMouseEvent *event)
{
    if(isFullScreen())
    {
        setFullScreen(false);
    }
    else
    {
        setFullScreen(true);
    }
    return QVideoWidget::mouseDoubleClickEvent(event);
}

void VideoWidget::wheelEvent(QWheelEvent *event)
{
    emit mouseWheel(event);
    return QVideoWidget::wheelEvent(event);
}
