#include "customaction.h"
#include <QDebug>
#include <QHBoxLayout>
#include <QPushButton>
#include <QToolTip>
#include <QSizePolicy>

CustomAction::CustomAction(const QString &text, bool b, bool c,QObject *parent)
    : QWidgetAction(parent)
{
    QString name = c ? "新建 " : "Create New ";
    QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    TestLabel *lab = new TestLabel("");
    if(!b)
    {
        lab->setText(name+text);
    }
    else
    {
        lab->setText(text);
    }
    lab->setFixedHeight(25);
    lab->setSizePolicy(sizePolicy);
    connect(lab,SIGNAL(clicked()),this,SIGNAL(labelClick()));
    QHBoxLayout *layout = initWidget();
    layout->addWidget(lab);
    if(b)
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
    w->setStyleSheet(".QWidget{background-color:#ff0000;color:#ffffff;border-radius:4px;}");
//    w->setFixedWidth(50);
    QHBoxLayout *layout = new QHBoxLayout(w);
    layout->setSpacing(5);
    layout->setMargin(8);
    this->setDefaultWidget(w);
    return layout;
}

