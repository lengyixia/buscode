#ifndef MYSERVICEDISPLAYWIDGET_H
#define MYSERVICEDISPLAYWIDGET_H

#include <QWidget>
#include "QVBoxLayout"
#include "ServiceInfo.h"


class MyServiceDisplayWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MyServiceDisplayWidget(QWidget *parent = nullptr);

    void setDisplayWidget(QWidget *w);

signals:

private:

    QVBoxLayout* laytout;
    QSharedPointer<QWidget> currentShowWidget=nullptr;

};

#endif // MYSERVICEDISPLAYWIDGET_H
