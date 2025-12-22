#include "sizesigscrollarea.h"
#include <QResizeEvent>

SizeSigScrollArea::SizeSigScrollArea(QWidget *parent)
    : QScrollArea(parent)
{
    this->setFrameShape(QFrame::NoFrame);
    this->setWidgetResizable(true);
}

void SizeSigScrollArea::resizeEvent(QResizeEvent *e)
{
    emit newHeight(e->size().height());
    return QScrollArea::resizeEvent(e);
}
