#ifndef MYSERVICEDISPLAYWIDGET_H
#define MYSERVICEDISPLAYWIDGET_H

#include <QWidget>
#include "QVBoxLayout"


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
