#include "customaction.h"
#include <QDebug>
#include <QHBoxLayout>
#include <QPushButton>

CustomAction::CustomAction(const QString &text, bool b, QObject *parent)
    : QWidgetAction(parent)
{
    TestLabel *lab = new TestLabel(text);
    lab->setFixedHeight(25);
    connect(lab,SIGNAL(clicked()),this,SIGNAL(labelClick()));
    QHBoxLayout *layout = initWidget();
    layout->addWidget(lab);
    if(b)
    {
        QPushButton *btn = new QPushButton();
        btn->setIcon(QIcon((":/resource/mainwindow/tb_clear.png")));
        btn->setFixedSize(25,25);
        connect(btn,SIGNAL(clicked(bool)),this,SIGNAL(delClick()));
        layout->addWidget(btn);
    }
}

QHBoxLayout *CustomAction::initWidget()
{
    QWidget *w = new QWidget;
    w->setFixedWidth(150);
    QHBoxLayout *layout = new QHBoxLayout(w);
    layout->setSpacing(0);
    layout->setMargin(0);
    this->setDefaultWidget(w);
    return layout;
}

