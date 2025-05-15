#pragma execution_character_set("utf-8")

#include "rulertemp.h"
#include "qpainter.h"
#include "qtimer.h"
#include "qdebug.h"

RulerTemp::RulerTemp(QWidget *parent) : QWidget(parent)
{
    minValue = -40;
    maxValue = 120;
    value = 0;

    precision = 1;
    longStep = 20;
    shortStep = 10;
    space = 10;

    animation = false;
    animationStep = 1.0;

    showUserValue = false;
    userValue = 80;
    userValueColor = QColor(255, 107, 107);

//    bgColorStart = QColor(0, 0, 0,0);
//    bgColorEnd = QColor(0, 0, 0,0 );
//    lineColor = QColor(0, 120, 215);

//    barBgColor = QColor(173, 216, 230);
//    barColor = QColor(100, 184, 255);
    bgColorStart = QColor(0, 0, 0,0 );
    bgColorEnd = QColor(0, 0, 0,0 );
    lineColor = QColor(60,60,60);

    barBgColor = QColor(255, 255, 255,255);
    barColor = QColor(100, 184, 255);

    barPosition = BarPosition_Center;
    tickPosition = TickPosition_Both;

    reverse = false;
    currentValue = 0;
    timer = new QTimer(this);
    timer->setInterval(10);
    connect(timer, SIGNAL(timeout()), this, SLOT(updateValue()));

    setFont(QFont("Arial", 9));
    resizeEvent(NULL);
}

RulerTemp::~RulerTemp()
{
    if (timer->isActive()) {
        timer->stop();
    }
}

void RulerTemp::resizeEvent(QResizeEvent *)
{
    //水银柱底部圆的半径为宽高中最小值的 5分之一
    radius = qMin(width(), height()) / 5;
    //水银柱的宽度为底部圆的直径的 3分之一
    barWidth = (radius * 2) /3 ;
    barHeight = height() - radius * 2;

    if (barPosition == BarPosition_Left) {
        targetX = width() / 4;
    } else if (barPosition == BarPosition_Right) {
        targetX = width() / 1.3;
    } else if (barPosition == BarPosition_Center) {
        targetX = width() / 2;
    }

    setValue(value);
}

void RulerTemp::paintEvent(QPaintEvent *)
{
    //绘制准备工作,启用反锯齿
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);

    //绘制背景
    drawBg(&painter);

    //绘制标尺及刻度尺
    if (tickPosition == TickPosition_Left) {
        drawRuler(&painter, 0);
    } else if (tickPosition == TickPosition_Right) {
        drawRuler(&painter, 1);
    } else if (tickPosition == TickPosition_Both) {
        drawRuler(&painter, 0);
        drawRuler(&painter, 1);
    }

    //绘制水银柱背景,包含水银柱底部圆
    drawBarBg(&painter);

    //绘制当前水银柱,包含水银柱底部圆
    drawBar(&painter);

    //绘制当前值
    drawValue(&painter);

    //绘制标题
//    drawTitle(&painter);
}

void RulerTemp::drawBg(QPainter *painter)
{
    painter->save();
    painter->setPen(Qt::NoPen);
    QLinearGradient bgGradient(QPointF(0, 0), QPointF(0, height()));
    bgGradient.setColorAt(0.0, bgColorStart);
    bgGradient.setColorAt(1.0, bgColorEnd);
    painter->setBrush(bgGradient);
    painter->drawRect(rect());
    painter->restore();
}

void RulerTemp::drawBarBg(QPainter *painter)
{
            painter->save();
            painter->setPen(Qt::NoPen);

            // 仅设置外圈颜色
            painter->setBrush(barBgColor);

            int barX = targetX - barWidth / 2 ;
            int barY = space;
            QRectF barRect(barX, barY, barWidth, barHeight);

            int circleX = targetX - radius;
            //偏移 2 个像素,使得看起来边缘完整
            int circleY = height() - radius * 2 - 2;
            int circleWidth = radius * 2;
            QRectF circleRect(circleX, circleY, circleWidth, circleWidth);

            // 创建外圈路径
            QPainterPath outerPath;
            outerPath.addRect(barRect);
            outerPath.addEllipse(circleRect);

            // 设置外圈颜色
            painter->save(); // 保存当前状态，以便稍后恢复
            painter->setPen(Qt::NoPen); // 假设我们不需要边框
            painter->setBrush(QColor(173, 216, 230)); // 设置为蓝色，作为外圈颜色
            painter->drawPath(outerPath); // 绘制外圈
            painter->restore(); // 恢复之前的状态

            // 创建内圈路径
            QPainterPath innerPath;
            QRectF innerBarRect = barRect.adjusted(3, 3, -3, -3); // 调整以确保外圈和内圈之间有间距
            QRectF innerCircleRect = circleRect.adjusted(3, 3, -3, -3); // 同样调整圆形
            innerPath.addRect(innerBarRect);
            innerPath.addEllipse(innerCircleRect);

            // 设置内圈颜色
            painter->save(); // 再次保存当前状态
            painter->setPen(Qt::NoPen); // 假设我们不需要边框
            painter->setBrush(Qt::white); // 设置为白色，作为内圈颜色
            painter->drawPath(innerPath); // 绘制内圈
            painter->restore(); // 恢复之前的状态

//            // 绘制路径：外圈减去内圈
//            outerPath = outerPath.subtracted(innerPath);
//            painter->drawPath(outerPath);

            painter->restore(); // 恢复之前的状态

}

void RulerTemp::drawRuler(QPainter *painter, int type)
{
    painter->save();
    painter->setPen(lineColor);

    int barPercent = barWidth / 8;

    if (barPercent < 2) {
        barPercent = 2;
    }

    //绘制纵向标尺刻度
    double length = height() - 2 * space - 2 * radius;
    //计算每一格移动多少
    double increment = length / (maxValue - minValue);

    //长线条短线条长度
    int longLineLen = 10;
    int shortLineLen = 7;

    //绘制纵向标尺线 偏移 5 像素
    int offset = barWidth / 2 + 5;

    //左侧刻度尺需要重新计算
    if (type == 0) {
        offset = -offset;
        longLineLen = -longLineLen;
        shortLineLen = -shortLineLen;
    }

    double initX = targetX + offset;
    double initY = space + barPercent;
    QPointF topPot(initX, initY);
    QPointF bottomPot(initX, height() - 2 * radius - 5);
    painter->drawLine(topPot, bottomPot);

    //根据范围值绘制刻度值及刻度值
    for (int i = maxValue; i >= minValue; i = i - shortStep) {
        if (i % longStep == 0) {
            //绘制长线条
            QPointF leftPot(initX + longLineLen, initY);
            QPointF rightPot(initX, initY);
            painter->drawLine(leftPot, rightPot);

            //绘制文字
            QString strValue = QString("%1").arg((double)i, 0, 'f', precision);
            double fontHeight = painter->fontMetrics().height();

            if (type == 0) {
                QRect textRect(initX - 45, initY - fontHeight / 3, 30, 15);
                painter->drawText(textRect, Qt::AlignRight, strValue);
            } else if (type == 1) {
                QRect textRect(initX + longLineLen + 5, initY - fontHeight / 3, 30, 15);
                painter->drawText(textRect, Qt::AlignLeft, strValue);
            }
        } else {
            //绘制短线条
            QPointF leftPot(initX + shortLineLen, initY);
            QPointF rightPot(initX, initY);
            painter->drawLine(leftPot, rightPot);
        }

        initY += increment * shortStep;
    }

    painter->restore();
}

void RulerTemp::drawBar(QPainter *painter)
{
    painter->save();
    painter->setPen(Qt::NoPen);
    painter->setBrush(barColor);

    //计算在背景宽度的基础上缩小的百分比, 至少为 2
    int barPercent = barWidth / 4;
    int circlePercent = radius / 6;

    if (barPercent < 2) {
        barPercent = 2;
    }

    if (circlePercent < 2) {
        circlePercent = 2;
    }

    //标尺刻度高度
    double length = height() - 2 * space - 2 * radius;
    //计算每一格移动多少
    double increment = length / (maxValue - minValue);
    //计算标尺的高度
    int rulerHeight = height() - 1 * space - 2 * radius;

    int barX = targetX - barWidth / 2;
    int barY = rulerHeight - (currentValue - minValue) * increment;
    barRect = QRectF(barX + barPercent, barY + barPercent, barWidth - barPercent * 2, barHeight + radius - barY);

    int circleX = targetX - radius;
    //偏移 2 个像素,使得看起来边缘完整
    int circleY = height() - radius * 2 - 2;
    int circleWidth = radius * 2 - circlePercent * 2;
    circleRect = QRectF(circleX + circlePercent, circleY + circlePercent, circleWidth, circleWidth);

    QPainterPath path;
    path.addRect(barRect);
    path.addEllipse(circleRect);
    path.setFillRule(Qt::WindingFill);
    painter->drawPath(path);

    //绘制用户设定值三角号
    if (showUserValue) {
        if (tickPosition == TickPosition_Left || tickPosition == TickPosition_Both) {
            QPolygon pts;
            int offset = 15;
            double initX = targetX - (barWidth / 2 + 5);
            double initY = rulerHeight - (userValue - minValue) * increment;
            pts.append(QPoint(initX, initY));
            pts.append(QPoint(initX - offset, initY - offset / 2));
            pts.append(QPoint(initX - offset, initY + offset / 2));
            painter->setBrush(userValueColor);
            painter->drawPolygon(pts);
        }

        if (tickPosition == TickPosition_Right || tickPosition == TickPosition_Both) {
            QPolygon pts;
            int offset = 15;
            double initX = targetX + (barWidth / 2 + 5);
            double initY = rulerHeight - (userValue - minValue) * increment;
            pts.append(QPoint(initX, initY));
            pts.append(QPoint(initX + offset, initY - offset / 2));
            pts.append(QPoint(initX + offset, initY + offset / 2));
            painter->setBrush(userValueColor);
            painter->drawPolygon(pts);
        }
    }

    painter->restore();
}

void RulerTemp::drawValue(QPainter *painter)
{
    painter->save();

    QFont font;
    font.setPixelSize(circleRect.width() * 0.55);
    painter->setFont(font);
    painter->setPen(Qt::white);
    painter->drawText(circleRect, Qt::AlignCenter, QString("%1").arg(currentValue));

    painter->restore();
}

//void RulerTemp::drawTitle(QPainter *painter)
//{
//    if (title.isEmpty()) {
//        return;
//    }

//    painter->save();
//    painter->setPen(titleColor);

//    QFont font;
//    font.setPixelSize(12); // 可以根据需要调整字体大小
//    painter->setFont(font);
//    painter->drawText(circleRect, Qt::AlignHCenter | Qt::AlignBottom, title);
//    painter->restore();
//}
double RulerTemp::getMinValue() const
{
    return this->minValue;
}

double RulerTemp::getMaxValue() const
{
    return this->maxValue;
}

double RulerTemp::getValue() const
{
    return this->value;
}

int RulerTemp::getPrecision() const
{
    return this->precision;
}

int RulerTemp::getLongStep() const
{
    return this->longStep;
}

int RulerTemp::getShortStep() const
{
    return this->shortStep;
}

int RulerTemp::getSpace() const
{
    return this->space;
}

bool RulerTemp::getAnimation() const
{
    return this->animation;
}

double RulerTemp::getAnimationStep() const
{
    return this->animationStep;
}

bool RulerTemp::getShowUserValue() const
{
    return this->showUserValue;
}

double RulerTemp::getUserValue() const
{
    return this->userValue;
}

QColor RulerTemp::getUserValueColor() const
{
    return this->userValueColor;
}

QColor RulerTemp::getTitleColor() const
{
    return this->titleColor;
}

//QString RulerTemp::getTitle() const
//{
//    return this->title;
//}

QColor RulerTemp::getBgColorStart() const
{
    return this->bgColorStart;
}

QColor RulerTemp::getBgColorEnd() const
{
    return this->bgColorEnd;
}

QColor RulerTemp::getLineColor() const
{
    return this->lineColor;
}

QColor RulerTemp::getBarBgColor() const
{
    return this->barBgColor;
}

QColor RulerTemp::getBarColor() const
{
    return this->barColor;
}

RulerTemp::BarPosition RulerTemp::getBarPosition() const
{
    return this->barPosition;
}

RulerTemp::TickPosition RulerTemp::getTickPosition() const
{
    return this->tickPosition;
}

QSize RulerTemp::sizeHint() const
{
    return QSize(130, 350);
}

QSize RulerTemp::minimumSizeHint() const
{
    return QSize(20, 50);
}

void RulerTemp::setRange(double minValue, double maxValue)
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

void RulerTemp::setRange(int minValue, int maxValue)
{
    setRange((double)minValue, (double)maxValue);
}

void RulerTemp::setMinValue(double minValue)
{
    setRange(minValue, maxValue);
}

void RulerTemp::setMaxValue(double maxValue)
{
    setRange(minValue, maxValue);
}

void RulerTemp::setValue(double value)
{
    //值和当前值一致则无需处理
    if (value == this->value) {
        return;
    }

//    //值小于最小值则取最小值,大于最大值则取最大值
//    if (value < minValue) {
//        value = minValue;
//    } else if (value > maxValue) {
//        value = maxValue;
//    }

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

void RulerTemp::setValue(int value)
{
    setValue((double)value);
}



//void RulerTemp::setTitle(const QString &title)
//{
//    if (this->title != title) {
//        this->title = title;
//        this->update();
//    }
//}

void RulerTemp::setTitleColor(const QColor &titleColor)
{
    if (this->titleColor != titleColor) {
        this->titleColor = titleColor;
        this->update();
    }
}

void RulerTemp::setPrecision(int precision)
{
    //最大精确度为 3
    if (precision <= 3 && this->precision != precision) {
        this->precision = precision;
        this->update();
    }
}

void RulerTemp::setLongStep(int longStep)
{
    //短步长不能超过长步长
    if (longStep < shortStep) {
        return;
    }

    if (this->longStep != longStep) {
        this->longStep = longStep;
        this->update();
    }
}

void RulerTemp::setShortStep(int shortStep)
{
    //短步长不能超过长步长
    if (longStep < shortStep) {
        return;
    }

    if (this->shortStep != shortStep) {
        this->shortStep = shortStep;
        this->update();
    }
}

void RulerTemp::setSpace(int space)
{
    if (this->space != space) {
        this->space = space;
        this->update();
    }
}

void RulerTemp::setAnimation(bool animation)
{
    if (this->animation != animation) {
        this->animation = animation;
        this->update();
    }
}

void RulerTemp::setAnimationStep(double animationStep)
{
    if (this->animationStep != animationStep) {
        this->animationStep = animationStep;
        this->update();
    }
}

void RulerTemp::setShowUserValue(bool showUserValue)
{
    if (this->showUserValue != showUserValue) {
        this->showUserValue = showUserValue;
        this->update();
    }
}

void RulerTemp::setUserValue(double userValue)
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

void RulerTemp::setUserValue(int userValue)
{
    setUserValue((double)userValue);
}

void RulerTemp::setUserValueColor(const QColor &userValueColor)
{
    if (this->userValueColor != userValueColor) {
        this->userValueColor = userValueColor;
        this->update();
    }
}

void RulerTemp::setBgColorStart(const QColor &bgColorStart)
{
    if (this->bgColorStart != bgColorStart) {
        this->bgColorStart = bgColorStart;
        this->update();
    }
}

void RulerTemp::setBgColorEnd(const QColor &bgColorEnd)
{
    if (this->bgColorEnd != bgColorEnd) {
        this->bgColorEnd = bgColorEnd;
        this->update();
    }
}

void RulerTemp::setLineColor(const QColor &lineColor)
{
    if (this->lineColor != lineColor) {
        this->lineColor = lineColor;
        this->update();
    }
}

void RulerTemp::setBarBgColor(const QColor &barBgColor)
{
    if (this->barBgColor != barBgColor) {
        this->barBgColor = barBgColor;
        this->update();
    }
}

void RulerTemp::setBarColor(const QColor &barColor)
{
    if (this->barColor != barColor) {
        this->barColor = barColor;
        this->update();
    }
}

void RulerTemp::setBarPosition(const RulerTemp::BarPosition &barPosition)
{
    if (this->barPosition != barPosition) {
        this->barPosition = barPosition;
        this->update();
    }
}

void RulerTemp::setTickPosition(const RulerTemp::TickPosition &tickPosition)
{
    if (this->tickPosition != tickPosition) {
        this->tickPosition = tickPosition;
        this->update();
    }
}

void RulerTemp::updateValue()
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
