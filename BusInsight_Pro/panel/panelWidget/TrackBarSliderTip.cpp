#pragma execution_character_set("utf-8")

#include "TrackBarSliderTip.h"
#include "TrackBarNavLabel.h"
#include "qevent.h"
#include "qdebug.h"

TrackBarSliderTip::TrackBarSliderTip(QWidget *parent) : QSlider(parent)
{
    borderRadius = 5;
    arrowSize = 5;
    arrowStyle = ArrowStyle_Bottom;

    background = QColor(100, 184, 255);
    foreground = QColor(255, 255, 255);

    labTipWidth = 55;
    labTipHeight = 30;
    labTipFont = this->font();

    showTime = false;

    labTip = new NavLabel;
    labTip->setBorderRadius(borderRadius);
    labTip->setArrowSize(arrowSize);
    labTip->setArrowPosition((NavLabel::ArrowPosition)arrowStyle);
    labTip->setBackground(background);
    labTip->setForeground(foreground);
    labTip->resize(labTipWidth, labTipHeight);
    labTip->setFont(labTipFont);

    labTip->setFocusPolicy(Qt::NoFocus);
    labTip->setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowStaysOnTopHint);
    labTip->setAttribute(Qt::WA_TranslucentBackground, true);
    this->setOrientation(Qt::Horizontal);
    setTracking(true);
    connect(this,&TrackBarSliderTip::sliderMoved,this,&TrackBarSliderTip::moveLabel);
    connect(this,&TrackBarSliderTip::sliderPressed,[&](){labTip->setVisible(true);});
}

TrackBarSliderTip::~TrackBarSliderTip()
{
    labTip->deleteLater();
}

//void TrackBarSliderTip::mousePressEvent(QMouseEvent *e)
//{
//    //限定必须是鼠标左键按下
//    if (e->button() != Qt::LeftButton)
//    {
//        return;
//    }

//    //    if (clickEnable) {
//    //        //获取鼠标的位置
//    //        double pos, value;
//    //        if (orientation() == Qt::Horizontal) {
//    //            pos = e->pos().x() / (double)width();
//    //            value = pos * (maximum() - minimum()) + minimum();
//    //        } else {
//    //            pos = e->pos().y() / (double)height();
//    //            value = maximum() - pos * (maximum() - minimum()) + minimum();
//    //        }

//    //        setValue(value + 0.5);

//    //        //发送自定义的鼠标单击信号
//    //        emit clicked();
//    //    }
//    //labTip->setVisible(true);
//    mouseMoveEvent(e);
//    QSlider::mousePressEvent(e);
//}

void TrackBarSliderTip::mouseReleaseEvent(QMouseEvent *e)
{
    labTip->setVisible(false);
    QSlider::mouseReleaseEvent(e);
}

void TrackBarSliderTip::mouseMoveEvent(QMouseEvent *e)
{
    //限定必须是鼠标左键按下
    if (e->button() & Qt::RightButton) {
        return;
    }
    QString str = QString::number(m_curValue,'f',m_decimal);

    if (showTime) {
        uint length = value() / 1000;
        str = (QString("%1:%2").arg(length / 60, 2, 10, QChar('0')).arg(length % 60, 2, 10, QChar('0')));
    }
    auto labelText{str+unit};
    if(labelText.length()>8)
    {
        auto labelGeo{labTip->geometry()};
        labTip->setGeometry(labelGeo.x(),labelGeo.y(),labelText.length()*10,labelGeo.height());
        labTipWidth=labTip->geometry().width();
        labTipHeight=labTip->geometry().height();
    }

    //过滤掉控件外坐标,横向的限制X轴,纵向的限制Y轴
    QPoint pos = e->pos();
    int x = pos.x();
    int y = pos.y();

    if (orientation() == Qt::Horizontal) {
        if (x < 0 || x > width()) {
            return;
        }

        x = QCursor::pos().x();
        y = mapToGlobal(this->pos()).y();
        x = x - labTipWidth / 2 + this->x();
        y = y - (arrowStyle == ArrowStyle_Top ? -height() : labTipHeight);
    } else {
        if (y < 0 || y > height()) {
            return;
        }

        x = mapToGlobal(this->pos()).x();
        y = QCursor::pos().y();
        x = x - (arrowStyle == ArrowStyle_Left ? -width() : labTipWidth);
        y = y - labTipHeight / 2 + this->y();
    }
    labTip->setText(labelText);
    labTip->move(this->mapFromParent(QPoint(x, y)));
    QSlider::mouseMoveEvent(e);
}

void TrackBarSliderTip::moveLabel(int curValue)
{

    //    int x=0;
    //    int y=0;
    //    if (orientation() == Qt::Horizontal)
    //    {
    //        x=width()*((double)curValue/maximum());
    //        y = this->pos().y();
    //        y = y - (arrowStyle == ArrowStyle_Top ? -height() : labTipHeight);
    //    }
    //    else
    //    {
    //        x = this->pos().x();
    //        x = x - (arrowStyle == ArrowStyle_Left ? -width() : labTipWidth);
    //        y=height()*((double)curValue/maximum());
    //    }
    //    QString str = QString("%1").arg(curValue);
    //    labTip->setText(QString("%1%2").arg(str).arg(unit));
    //    labTip->move(QPoint(x, y));
}

int TrackBarSliderTip::getBorderRadius() const
{
    return this->borderRadius;
}

int TrackBarSliderTip::getArrowSize() const
{
    return this->arrowSize;
}

TrackBarSliderTip::ArrowStyle TrackBarSliderTip::getArrowStyle() const
{
    return this->arrowStyle;
}

QColor TrackBarSliderTip::getBackground() const
{
    return this->background;
}

QColor TrackBarSliderTip::getForeground() const
{
    return this->foreground;
}

int TrackBarSliderTip::getLabTipWidth() const
{
    return this->labTipWidth;
}

int TrackBarSliderTip::getLabTipHeight() const
{
    return this->labTipHeight;
}

QFont TrackBarSliderTip::getLabTipFont() const
{
    return this->labTipFont;
}

bool TrackBarSliderTip::getShowTime() const
{
    return this->showTime;
}

bool TrackBarSliderTip::getClickEnable() const
{
    return this->clickEnable;
}

QString TrackBarSliderTip::getUnit() const
{
    return this->unit;
}

void TrackBarSliderTip::setBorderRadius(int borderRadius)
{
    if (this->borderRadius != borderRadius) {
        this->borderRadius = borderRadius;
        labTip->setBorderRadius(borderRadius);
    }
}

void TrackBarSliderTip::setArrowSize(int arrowSize)
{
    if (this->arrowSize != arrowSize) {
        this->arrowSize = arrowSize;
        labTip->setArrowSize(arrowSize);
    }
}

void TrackBarSliderTip::setArrowStyle(const TrackBarSliderTip::ArrowStyle &arrowStyle)
{
    if (this->arrowStyle != arrowStyle) {
        this->arrowStyle = arrowStyle;
        labTip->setArrowPosition((NavLabel::ArrowPosition)arrowStyle);
    }
}

void TrackBarSliderTip::setBackground(const QColor &background)
{
    if (this->background != background) {
        this->background = background;
        labTip->setBackground(background);
    }
}

void TrackBarSliderTip::setForeground(const QColor &foreground)
{
    if (this->foreground != foreground) {
        this->foreground = foreground;
        labTip->setForeground(foreground);
    }
}

void TrackBarSliderTip::setLabTipWidth(int labTipWidth)
{
    if (this->labTipWidth != labTipWidth) {
        this->labTipWidth = labTipWidth;
        labTip->resize(labTipWidth, labTipHeight);
    }
}

void TrackBarSliderTip::setLabTipHeight(int labTipHeight)
{
    if (this->labTipHeight != labTipHeight) {
        this->labTipHeight = labTipHeight;
        labTip->resize(labTipWidth, labTipHeight);
    }
}

void TrackBarSliderTip::setLabTipFont(const QFont &labTipFont)
{
    if (this->labTipFont != labTipFont) {
        this->labTipFont = labTipFont;
        labTip->setFont(labTipFont);
    }
}

void TrackBarSliderTip::setShowTime(bool showTime)
{
    if (this->showTime != showTime) {
        this->showTime = showTime;
    }
}

void TrackBarSliderTip::setClickEnable(bool clickEnable)
{
    if (this->clickEnable != clickEnable) {
        this->clickEnable = clickEnable;
    }
}

void TrackBarSliderTip::setUnit(const QString &unit)
{
    if (this->unit != unit) {
        this->unit = unit;
    }
}

void TrackBarSliderTip::setCurValue(const double &curValue)
{
    m_curValue=curValue;
}

void TrackBarSliderTip::setDecimals(const int &decimal)
{
    m_decimal=decimal;
}

