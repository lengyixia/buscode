#include "myservicedisplaywidget.h"
#include <QDebug>

MyServiceDisplayWidget::MyServiceDisplayWidget(QWidget *parent)
    : QWidget{parent},laytout(new QVBoxLayout(this))
{
    laytout->setContentsMargins(0,0,0,0);
}

void MyServiceDisplayWidget::setDisplayWidget(QWidget *w)
{
    if(currentShowWidget)
    {
        laytout->removeWidget(currentShowWidget.data());
    }
    currentShowWidget.reset(w);
    laytout->addWidget(w);
}
