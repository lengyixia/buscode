#include "Gauge.h"
#include"qmath.h"
#include<QPainter>
#include<QTimer>
#include<QDebug>
#include"lasaLog.h"

Gauge::Gauge(QWidget *parent) : QWidget(parent)
{
    value = 0;    

    scaleMajor = 10;
    scaleMinor = 10;

    animation = false;
    animationStep = 3;

    showUserValue = false;
    userValue = 80;
    userValueColor = QColor(255, 107, 107);

    usedColor = QColor(100, 184, 255);
    freeColor = QColor(100, 100, 100);

    scaleColor = QColor(10, 10, 10);
    textColor = QColor(250, 250, 250);
    titleColor = QColor(50, 50, 50);
    m_titleFont=this->font();
    showOverlay = true;
    overlayColor = QColor(255, 255, 255, 60);

    pointerStyle = PointerStyle_Indicator;

    reverse = false;
    currentValue = 0;
    timer = new QTimer(this);
    timer->setInterval(10);
    connect(timer, SIGNAL(timeout()), this, SLOT(updateValue()));

    setFont(QFont("Arial", 9));
}

Gauge::~Gauge()
{
    if (timer->isActive()) {
        timer->stop();
    }
}

void Gauge::paintEvent(QPaintEvent *)
{
    int width = this->width();
    int height = this->height();
    int side = qMin(width, height);

    //绘制准备工作,启用反锯齿,平移坐标轴中心,等比例缩放
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing|QPainter::TextAntialiasing);
    painter.translate(width / 2, height / 2);
    painter.scale(side / 200.0, side / 200.0);


    //绘制当前值及剩余值圆弧
    drawArc(&painter);

    //绘制刻度线
    drawScale(&painter);
    //绘制刻度值
    drawScaleNum(&painter);

    //根据指示器形状绘制指示器
    if (pointerStyle == PointerStyle_Circle) {
        drawPointerCircle(&painter);
    } else if (pointerStyle == PointerStyle_Indicator) {
        drawPointerIndicator(&painter);
    } else if (pointerStyle == PointerStyle_IndicatorR) {
        drawPointerIndicatorR(&painter);
    } else if (pointerStyle == PointerStyle_Triangle) {
        drawPointerTriangle(&painter);
    }

    //绘制指针中心圆外边框
    drawRoundCircle(&painter);
    //绘制指针中心圆
    drawCenterCircle(&painter);
    //绘制当前值
    drawValue(&painter);
    //绘制标题
    drawTitle(&painter);
    //绘制遮罩层
    //drawOverlay(&painter);
}

void Gauge::drawArc(QPainter *painter)
{
    int radius = 99;
    painter->save();
    painter->setBrush(Qt::NoBrush);

    painter->rotate(90);
    //绘制圆弧方法绘制圆环
    int penWidth = 10;
    QRectF rect(-radius + penWidth / 2, -radius + penWidth / 2, radius * 2 - penWidth, radius * 2 - penWidth);
    //可以自行修改画笔的后三个参数,形成各种各样的效果,例如Qt::FlatCap改为Qt::FlatCap可以产生圆角效果
    QPen pen(usedColor, penWidth, Qt::SolidLine, Qt::FlatCap, Qt::MPenJoinStyle);

    //计算总范围角度,当前值范围角度,剩余值范围角度
    double angleAll = 360.0 - startAngle - endAngle;
    double angleCurrent = angleAll * ((currentValue - minValue) / (maxValue - minValue));
    double angleLower = angleAll * ((m_lowerRange - minValue) / (maxValue - minValue));
    double angleUpper = angleAll * ((m_upperRange - minValue) / (maxValue - minValue));

    if (showUserValue)
    {
        angleCurrent = angleAll * ((userValue - minValue) / (maxValue - minValue));
        pen.setColor(userValueColor);
    }

    //绘制剩余值饼圆
    pen.setColor(freeColor);
    painter->setPen(pen);
    painter->drawArc(rect, -startAngle* 16, -angleAll * 16);
    //lower
    pen.setColor(QColor{0,150,0});
    painter->setPen(pen);
    painter->drawArc( rect, (-startAngle) * 16, -angleLower * 16);
    //upper
    pen.setColor(Qt::red);
    painter->setPen(pen);
    painter->drawArc(rect, -(angleUpper+startAngle) * 16, -(angleAll-angleUpper)*16);

    //绘制当前值饼圆
    pen.setWidth(pen.width()/4);
    pen.setColor(usedColor);
    painter->setPen(pen);
    painter->drawArc(rect, (-startAngle) * 16, -angleCurrent * 16);
    painter->restore();
}

void Gauge::drawScale(QPainter *painter)
{
    int radius = 60;
    painter->save();
    painter->rotate(startAngle);

    int steps = (scaleMajor * scaleMinor);
    double angleStep = (360.0 - startAngle - endAngle) / steps;

    QPen pen;
    pen.setColor(scaleColor);
    pen.setCapStyle(Qt::RoundCap);

    for (int i = 0; i <= steps; i++) {
        if (i % scaleMinor == 0) {
            pen.setWidthF(1.5);
            painter->setPen(pen);
            painter->drawLine(0, radius - 10, 0, radius);
        } else {
            pen.setWidthF(0.5);
            painter->setPen(pen);
            painter->drawLine(0, radius - 5, 0, radius);
        }

        painter->rotate(angleStep);
    }

    painter->restore();
}

void Gauge::drawScaleNum(QPainter *painter)
{
    int radius = 75;
    painter->save();
    painter->setPen(scaleColor);
//    auto font=painter->font();
//    font.setPointSize(font.pointSize()/2);
//    painter->setFont(font);

    double startRad = (360 - startAngle - 90) * (M_PI / 180);
    double deltaRad = (360 - startAngle - endAngle) * (M_PI / 180) / scaleMajor;

    for (int i = 0; i <= scaleMajor; i++)
    {
        double sina = qSin(startRad - i * deltaRad);
        double cosa = qCos(startRad - i * deltaRad);
        double value = 1.0 * i * ((maxValue - minValue) / scaleMajor) + minValue;

        QString strValue = QString::number(value,'f',0);
        double textWidth = painter->fontMetrics().horizontalAdvance(strValue);
        double textHeight = painter->fontMetrics().height();
        int x = radius * cosa - textWidth / 2;
        int y = -radius * sina + textHeight / 4;
        painter->drawText(x, y, strValue);
    }

    painter->restore();
}

void Gauge::drawPointerCircle(QPainter *painter)
{
    int radius = 6;
    int offset = 30;
    painter->save();
    painter->setPen(Qt::NoPen);
    painter->setBrush(pointerColor);

    painter->rotate(startAngle);
    double degRotate = (360.0 - startAngle - endAngle) / (maxValue - minValue) * (currentValue - minValue);
    painter->rotate(degRotate);
    painter->drawEllipse(-radius, radius + offset, radius * 2, radius * 2);

    painter->restore();
}

void Gauge::drawPointerIndicator(QPainter *painter)
{
    int radius = 75;
    painter->save();
    painter->setOpacity(0.8);
    painter->setPen(Qt::NoPen);
    painter->setBrush(pointerColor);

    QPolygon pts;
    pts.setPoints(3, -5, 0, 5, 0, 0, radius);

    painter->rotate(startAngle);
    double degRotate = (360.0 - startAngle - endAngle) / (maxValue - minValue) * (currentValue - minValue);
    painter->rotate(degRotate);
    painter->drawConvexPolygon(pts);

    painter->restore();
}

void Gauge::drawPointerIndicatorR(QPainter *painter)
{
    int radius = 75;
    painter->save();
    painter->setOpacity(0.6);

    QPen pen;
    pen.setWidth(1);
    pen.setColor(pointerColor);
    painter->setPen(pen);
    painter->setBrush(pointerColor);

    QPolygon pts;
    pts.setPoints(3, -5, 0, 5, 0, 0, radius);

    painter->rotate(startAngle);
    double degRotate = (360.0 - startAngle - endAngle) / (maxValue - minValue) * (currentValue - minValue);
    painter->rotate(degRotate);
    painter->drawConvexPolygon(pts);

    //增加绘制圆角直线,与之前三角形重叠,形成圆角指针
    pen.setCapStyle(Qt::RoundCap);
    pen.setWidthF(4);
    painter->setPen(pen);
    painter->drawLine(0, 0, 0, radius);

    painter->restore();
}

void Gauge::drawPointerTriangle(QPainter *painter)
{
    int radius = 10;
    int offset = 45;
    painter->save();
    painter->setPen(Qt::NoPen);
    painter->setBrush(pointerColor);

    QPolygon pts;
    pts.setPoints(3, -5, 0 + offset, 5, 0 + offset, 0, radius + offset);

    painter->rotate(startAngle);
    double degRotate = (360.0 - startAngle - endAngle) / (maxValue - minValue) * (currentValue - minValue);
    painter->rotate(degRotate);
    painter->drawConvexPolygon(pts);

    painter->restore();
}

void Gauge::drawRoundCircle(QPainter *painter)
{
    int radius = 25;
    painter->save();
    painter->setOpacity(0.6);
    painter->setPen(Qt::NoPen);
    painter->setBrush(pointerColor);
    painter->drawEllipse(-radius, -radius, radius * 2, radius * 2);
    painter->restore();
}

void Gauge::drawCenterCircle(QPainter *painter)
{
    int radius = 20;
    painter->save();
    painter->setPen(Qt::NoPen);
    painter->setBrush(pointerColor);
    painter->drawEllipse(-radius, -radius, radius * 2, radius * 2);
    painter->restore();
}

void Gauge::drawValue(QPainter *painter)
{
    int radius = 100;
    painter->save();
    painter->setPen(textColor);

    QFont font;
    font.setPixelSize(15);
    painter->setFont(font);

    QRectF textRect(-radius, -radius, radius * 2, radius * 2);
    QString strValue = QString::number(currentValue, 'f', 0);
    painter->drawText(textRect, Qt::AlignCenter, strValue);
    painter->restore();
    painter->save();
    auto font0=painter->font();
    font0.setPixelSize(15);
    font0.setBold(true);
    painter->setFont(font0);
    painter->setPen(m_unitColor);
    painter->drawText(QRectF(-radius, -radius, radius * 2, (radius * 2)-50),Qt::AlignBottom|Qt::AlignHCenter,m_unit);
    painter->restore();
}

void Gauge::drawTitle(QPainter *painter)
{
    if (title.isEmpty()) {
        return;
    }

    int radius = 100;
    painter->save();
    painter->setPen(titleColor);

//    QFont font;
//    font.setPixelSize(12);
//    font.setPointSize(12);
//    painter->setFont(font);
    painter->setFont(m_titleFont);

    QRectF titleRect(-radius, 30, radius * 2, radius - 45);
    painter->drawText(titleRect, Qt::AlignHCenter|Qt::AlignBottom, title);

    painter->restore();
}

void Gauge::drawOverlay(QPainter *painter)
{
    if (!showOverlay) {
        return;
    }

    int radius = 90;
    painter->save();
    painter->setPen(Qt::NoPen);

    QPainterPath smallCircle;
    QPainterPath bigCircle;
    radius -= 1;
    smallCircle.addEllipse(-radius, -radius, radius * 2, radius * 2);
    radius *= 2;
    bigCircle.addEllipse(-radius, -radius + 140, radius * 2, radius * 2);

    //高光的形状为小圆扣掉大圆的部分
    QPainterPath highlight = smallCircle - bigCircle;

    QLinearGradient linearGradient(0, -radius / 2, 0, 0);
    overlayColor.setAlpha(100);
    linearGradient.setColorAt(0.0, overlayColor);
    overlayColor.setAlpha(30);
    linearGradient.setColorAt(1.0, overlayColor);
    painter->setBrush(linearGradient);
    painter->rotate(-20);
    painter->drawPath(highlight);

    painter->restore();
}

void Gauge::updateValue()
{
    if (!reverse) {
        if (currentValue >= value) {
            currentValue = value;
            timer->stop();
        } else {
            currentValue += animationStep;
        }
    } else {
        if (currentValue <= value) {
            currentValue = value;
            timer->stop();
        } else {
            currentValue -= animationStep;
        }
    }

    this->update();
}

double Gauge::getMinValue() const
{
    return this->minValue;
}

double Gauge::getMaxValue() const
{
    return this->maxValue;
}

double Gauge::getValue() const
{
    return this->value;
}

int Gauge::getScaleMajor() const
{
    return this->scaleMajor;
}

int Gauge::getScaleMinor() const
{
    return this->scaleMinor;
}

int Gauge::getStartAngle() const
{
    return this->startAngle;
}

int Gauge::getEndAngle() const
{
    return this->endAngle;
}

bool Gauge::getAnimation() const
{
    return this->animation;
}

double Gauge::getAnimationStep() const
{
    return this->animationStep;
}

bool Gauge::getShowUserValue() const
{
    return this->showUserValue;
}

double Gauge::getUserValue() const
{
    return this->userValue;
}

QColor Gauge::getUserValueColor() const
{
    return this->userValueColor;
}

QColor Gauge::getUsedColor() const
{
    return this->usedColor;
}

QColor Gauge::getFreeColor() const
{
    return this->freeColor;
}

QColor Gauge::getScaleColor() const
{
    return this->scaleColor;
}

QColor Gauge::getPointerColor() const
{
    return this->pointerColor;
}

QColor Gauge::getTextColor() const
{
    return this->textColor;
}

QColor Gauge::getTitleColor() const
{
    return this->titleColor;
}

QString Gauge::getTitle() const
{
    return this->title;
}

bool Gauge::getShowOverlay() const
{
    return this->showOverlay;
}

QColor Gauge::getOverlayColor() const
{
    return this->overlayColor;
}

Gauge::PointerStyle Gauge::getPointerStyle() const
{
    return this->pointerStyle;
}

QSize Gauge::sizeHint() const
{
    return QSize(200, 200);
}

QSize Gauge::minimumSizeHint() const
{
    return QSize(50, 50);
}

void Gauge::setLowerRange(const int &lowerRange)
{
    m_lowerRange=lowerRange;
    repaint();
}

int Gauge::getLowerRange()
{
    return m_lowerRange;
}

void Gauge::setUpperRange(const int &upperRange)
{
    m_upperRange=upperRange;
    repaint();
}

int Gauge::getUpperRange()
{
    return m_upperRange;
}

void Gauge::setUnit(const QString &unit)
{
    m_unit=unit;
}

void Gauge::setRange(double minValue, double maxValue)
{
    //如果最小值大于或者等于最大值则不设置
    if (minValue >= maxValue) {
        return;
    }

    this->minValue = minValue;
    this->maxValue = maxValue;

    //如果目标值不在范围值内,则重新设置目标值
    //值小于最小值则取最小值,大于最大值则取最大值
    if (value < minValue) {
        setValue(minValue);
    } else if (value > maxValue) {
        setValue(maxValue);
    }

    this->update();
}

void Gauge::setMinValue(double minValue)
{
    setRange(minValue, maxValue);
}

void Gauge::setMaxValue(double maxValue)
{
    setRange(minValue, maxValue);
}

void Gauge::setValue(double value)
{
    //值和当前值一致则无需处理
    if (value == this->value) {
        return;
    }

    //值小于最小值则取最小值,大于最大值则取最大值
    if (value < minValue) {
        value = minValue;
    } else if (value > maxValue) {
        value = maxValue;
    }

    if (value > this->value) {
        reverse = false;
    } else if (value < this->value) {
        reverse = true;
    }

    this->value = value;
    emit valueChanged(value);

    if (!animation) {
        currentValue = this->value;
        this->update();
    } else {
        timer->start();
    }
}

void Gauge::setValue(int value)
{
    setValue((double)value);
}

void Gauge::setScaleMajor(int scaleMajor)
{
    if (scaleMajor > 0 && this->scaleMajor != scaleMajor) {
        this->scaleMajor = scaleMajor;
        this->update();
    }
}

void Gauge::setScaleMinor(int scaleMinor)
{
    if (scaleMinor > 0 && this->scaleMinor != scaleMinor) {
        this->scaleMinor = scaleMinor;
        this->update();
    }
}

void Gauge::setStartAngle(int startAngle)
{
    if (this->startAngle != startAngle) {
        this->startAngle = startAngle;
        this->update();
    }
}

void Gauge::setEndAngle(int endAngle)
{
    if (this->endAngle != endAngle) {
        this->endAngle = endAngle;
        this->update();
    }
}

void Gauge::setAnimation(bool animation)
{
    if (this->animation != animation) {
        this->animation = animation;
        this->update();
    }
}

void Gauge::setAnimationStep(double animationStep)
{
    if (this->animationStep != animationStep) {
        this->animationStep = animationStep;
        this->update();
    }
}

void Gauge::setShowUserValue(bool showUserValue)
{
    if (this->showUserValue != showUserValue) {
        this->showUserValue = showUserValue;
        this->update();
    }
}

void Gauge::setUserValue(double userValue)
{
    //值小于最小值或者值大于最大值或者值和当前值一致则无需处理
    if (userValue < minValue || userValue > maxValue) {
        return;
    }

    if (this->userValue != userValue) {
        this->userValue = userValue;
        this->update();
    }
}

void Gauge::setUserValue(int userValue)
{
    setUserValue((double)userValue);
}

void Gauge::setUserValueColor(const QColor &userValueColor)
{
    if (this->userValueColor != userValueColor) {
        this->userValueColor = userValueColor;
        this->update();
    }
}

void Gauge::setUsedColor(const QColor &usedColor)
{
    if (this->usedColor != usedColor) {
        this->usedColor = usedColor;
        this->update();
    }
}

void Gauge::setFreeColor(const QColor &freeColor)
{
    if (this->freeColor != freeColor) {
        this->freeColor = freeColor;
        this->update();
    }
}

void Gauge::setScaleColor(const QColor &scaleColor)
{
    if (this->scaleColor != scaleColor)
    {
        this->scaleColor = scaleColor;
        this->update();
    }
}

void Gauge::setPointerColor(const QColor &pointerColor)
{
    if (this->pointerColor != pointerColor)
    {
        this->pointerColor = pointerColor;
        this->update();
    }
}

void Gauge::setTextColor(const QColor &textColor)
{
    if (this->textColor != textColor) {
        this->textColor = textColor;
        this->update();
    }
}

void Gauge::setTitleColor(const QColor &titleColor)
{
    if (this->titleColor != titleColor) {
        this->titleColor = titleColor;
        m_unitColor=titleColor;
        this->update();
    }
}

void Gauge::setTitleFont(const QFont &titleFont)
{
    m_titleFont=titleFont;
}

void Gauge::setTitle(const QString &title)
{
    if (this->title != title) {
        this->title = title;
        this->update();
    }
}

void Gauge::setShowOverlay(bool showOverlay)
{
    if (this->showOverlay != showOverlay) {
        this->showOverlay = showOverlay;
        this->update();
    }
}

void Gauge::setOverlayColor(const QColor &overlayColor)
{
    if (this->overlayColor != overlayColor) {
        this->overlayColor = overlayColor;
        this->update();
    }
}

void Gauge::setPointerStyle(const Gauge::PointerStyle &pointerStyle)
{
    if (this->pointerStyle != pointerStyle) {
        this->pointerStyle = pointerStyle;
        this->update();
    }
}
