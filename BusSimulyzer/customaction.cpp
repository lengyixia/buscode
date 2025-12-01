#include "customaction.h"
#include <QDebug>
#include <QHBoxLayout>
#include <QPushButton>
#include <QToolTip>
#include <QSizePolicy>
#include <QMouseEvent>

TestLabel::TestLabel(QString str, QWidget *parent)
    : QLabel(parent)
{
    setText(str);
}

void TestLabel::enterEvent(QEvent *event)
{
    this->setStyleSheet("QLabel{background-color:#BBBBBB}");
    return QLabel::enterEvent(event);
}

void TestLabel::leaveEvent(QEvent *event)
{
    this->setStyleSheet("QLabel{background-color:transparent}");
    return QLabel::leaveEvent(event);
}

void TestLabel::mouseReleaseEvent(QMouseEvent *ev)
{
    if(ev->button() == Qt::LeftButton)
    {
        if(ev->x()>=0 && ev->x()<=this->width() && ev->y()>=0 && ev->y()<=this->height())
        {
            emit clicked();
        }
    }
    return QLabel::mouseReleaseEvent(ev);
}

CustomAction::CustomAction(const QString &text, bool hasBtn,QObject *parent)
    : QWidgetAction(parent)
{
    QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_lab = new TestLabel("");
    m_lab->setText(text);
    m_lab->setFixedHeight(25);
    m_lab->setSizePolicy(sizePolicy);
    connect(m_lab,SIGNAL(clicked()),this,SIGNAL(labelClick()));
    QHBoxLayout *layout = initWidget();
    layout->addWidget(m_lab);
    if(hasBtn)
    {
        QPushButton *btn = new QPushButton();
        btn->setIcon(QIcon((":/resource/images/mainwindow/deletewindow.png")));
        btn->setStyleSheet("QPushButton{border: 5px solid #ffffff;border-width:0px;}");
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

void CustomAction::setLabelText(const QString &text)
{
    m_lab->setText(text);
}

QHBoxLayout *CustomAction::initWidget()
{
    QWidget *w = new QWidget;
    w->setStyleSheet("QComboBox{background-color:#008080;color:#ffffff;border: 1px solid #ffffff; border-radius:5px;}");
//    w->setStyleSheet(".QWidget{background-color:#008080;color:#ffffff;border-radius:5px;}");
//    w->setFixedWidth(50);
    QHBoxLayout *layout = new QHBoxLayout(w);
    layout->setSpacing(5);
    layout->setMargin(8);
    this->setDefaultWidget(w);
    return layout;
}
