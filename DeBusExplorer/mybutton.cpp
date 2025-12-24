#include "mybutton.h"
#include <QPainter>
#include <QPixmap>
#include <QDebug>
MyButton::MyButton(QWidget *parent):QPushButton(parent),horizenAlign(Qt::AlignLeft)
{
    m_text=text();
    m_font=font();
}

void MyButton::setColor(const QColor &nColor, const QColor &pColor, const QColor &eColor, const QColor &cColor)
{
    normalColor=nColor;
    pressColor=pColor;
    enterColor=eColor;
    checkColor=cColor;
}

void MyButton::setNormalColor(const QColor &nColor)
{

}

void MyButton::setImagePath(const QString &path)
{
    imagePath=path;
}

void MyButton::setText(const QString &text)
{
    m_text=text;
}

void MyButton::setDeWidth(int de)
{
    dewith=de;
}

void MyButton::setImagePosition(int position)
{
    imagePosition=position;
}


void MyButton::setFont(const QFont &font)
{
    m_font=font;
}

void MyButton::setScale(float scale)
{
    m_scale=scale;
}

void MyButton::setTextColor(const QColor &c)
{
    textColor=c;
}

void MyButton::setBorderWidth(int width)
{
    borderWidth=width;
}

void MyButton::setBorderColor(const QColor &c)
{
    bordColor=c;
}

void MyButton::setBorderRadios(int rad)
{
    borderRadios=rad;
}

void MyButton::setHorizenAlign(Qt::AlignmentFlag flag)
{
    horizenAlign=flag;
}

void MyButton::enterEvent(QEvent *event)
{
    state=1;
    update();
    return QPushButton::enterEvent(event);
}

void MyButton::leaveEvent(QEvent *event)
{
    state=0;
    update();
    return QPushButton::leaveEvent(event);
}

void MyButton::mousePressEvent(QMouseEvent *event)
{
    state=2;
    update();
    return QPushButton::mousePressEvent(event);
}

void MyButton::mouseReleaseEvent(QMouseEvent *event)
{
    state=1;
    update();
    return QPushButton::mouseReleaseEvent(event);
}

void MyButton::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing);
    painter.save();

  //绘制边框
    QRect contrect;
    if(borderWidth)
    {
        painter.setPen(Qt::NoPen);
        painter.setBrush(bordColor);
        painter.drawRoundedRect(this->rect(),borderRadios,borderRadios);
        contrect=QRect(rect().x()+borderWidth,rect().y()+borderWidth,width()-borderWidth*2,height()-borderWidth*2);
    }
    else
    {
        contrect=rect();
    }

  //绘制背景颜色

    switch (state) {
    case 0:
    {
        if(isChecked())
        {
            painter.setBrush(checkColor);

        }
        else
        {
            painter.setBrush(normalColor);
        }
        break;
    }
    case 1:
    {
        painter.setBrush(enterColor);
        break;
    }
    case 2:
    {
        painter.setBrush(pressColor);
    }

        break;
    default:
        break;
    }
    painter.drawRoundedRect(contrect,borderRadios,borderRadios);

 //绘制图片
    painter.restore();
    QPixmap pix(imagePath);
    QSize sz=pix.size()*m_scale;
    pix.scaled(sz);
    int h=(height()-pix.height())/2;
    painter.drawPixmap(imagePosition,h,pix);

//绘制文字
    painter.setFont(m_font);
    painter.setPen(textColor);

    int x=imagePosition+pix.width()+dewith;
    QRect rect(x,0,width()-x,height());
    painter.drawText(rect,horizenAlign|Qt::AlignVCenter,m_text);

}
