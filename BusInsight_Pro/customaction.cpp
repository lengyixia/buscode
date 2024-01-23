#include "customaction.h"
#include <QDebug>
#include <QHBoxLayout>
#include <QPushButton>
#include <QToolTip>
#include <QSizePolicy>
#include <QMouseEvent>

CustomAction::CustomAction(const QString &text, bool hasBtn,QObject *parent)
    : QWidgetAction(parent)
{
    QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    TestLabel *lab = new TestLabel("");
    lab->setText(text);
    lab->setFixedHeight(25);
    lab->setSizePolicy(sizePolicy);
    connect(lab,SIGNAL(clicked()),this,SIGNAL(labelClick()));
    QHBoxLayout *layout = initWidget();
    layout->addWidget(lab);
    if(hasBtn)
    {
        QPushButton *btn = new QPushButton();
        btn->setIcon(QIcon((":/resource/mainwindow/tb_clear.png")));
        btn->setStyleSheet("QPushButton{border: 0px solid #ffffff;border-width:0px;}");
        QFont font;
        font.setFamily("等线");
        font.setPointSize(8);
        QToolTip::setFont(font);
        btn->setToolTip("DEL删除");

        btn->setFixedHeight(25);
        connect(btn,SIGNAL(clicked(bool)),this,SIGNAL(delClick()));
        layout->addWidget(btn);
    }
}

QHBoxLayout *CustomAction::initWidget()
{
    QWidget *w = new QWidget;
    w->setStyleSheet(".QWidget{background-color:#D7CCC8;color:#ffffff;border-radius:5px;}");
//    w->setFixedWidth(50);
    QHBoxLayout *layout = new QHBoxLayout(w);
    layout->setSpacing(5);
    layout->setMargin(8);
    this->setDefaultWidget(w);
    return layout;
}

