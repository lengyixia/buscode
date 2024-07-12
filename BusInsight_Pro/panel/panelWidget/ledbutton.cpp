#include "ledbutton.h"
#include "ui_ledbutton.h"
#include "GlobalDefine.h"

#include <QMouseEvent>
#include <QMenu>
#include <QPainter>

int LEDButton::sm_widgetCount=-1;
LEDButton::LEDButton(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::LEDButton)
{
    ui->setupUi(this);

    m_light = new Lightbutton;
    m_label = new QLabel;
    ui->verticalLayout->addWidget(m_light);
    ui->verticalLayout->addWidget(m_label);
    ui->verticalLayout->setContentsMargins(1, 1, 1, 1); //左，上，右，下
    m_label->setMaximumHeight(50);
    m_light->setYellow();
//    m_light->setText("test"); //可以设置LED内文字

    ++sm_widgetCount;
    auto name=tr("LED")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::LED,signalType::signalDiscrete,component::Display);
    m_label->setText(getText());
    m_label->setAlignment(Qt::AlignCenter);
}

LEDButton::~LEDButton()
{
    delete ui;
}

void LEDButton::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);    
    if(!m_sig.m_sigName.isEmpty())
    {
        colorBand.clear(); //清空上一个信号绑定
        editor->insertSplitLine(tr("Appearance"));
        int colorIndex = 0;

        if(m_sig.m_valueList.size() > 6)
        {
            m_sig.m_valueList.append("default");
            QString lastItem = QString::number(m_sig.m_valueList.size() - 1);

            for(int i = 0;i < 5;i++)
            {
                editor->editColorEnum(colorNameList.at(colorIndex), colorList[colorIndex],QString::number(colorIndex,10),m_sig.m_valueList);
                colorBand.insert(colorNameList.at(colorIndex),m_sig.m_valueList.at(colorIndex));
                colorIndex = (colorIndex + 1) % colorList.size();
            }
            editor->editColorEnum("black", colorList[colorIndex],lastItem,m_sig.m_valueList);
        }else
        {
            for(auto item : m_sig.m_valueList)
            {
                editor->editColorEnum(colorNameList.at(colorIndex), colorList[colorIndex],QString::number(colorIndex,10),m_sig.m_valueList);
                colorBand.insert(colorNameList.at(colorIndex),m_sig.m_valueList.at(colorIndex));
                colorIndex = (colorIndex + 1) % colorList.size();
            }
        }

        editor->insertSplitLine(tr("Other Settings"));
        editor->editEnum(tr("Shape Style"),tr("circle"),shape);
        editor->editEnum(tr("Border Shape"),tr("Border"),borderShape);
    }
    else
    {
        //默认显示
        editor->insertSplitLine(tr("Appearance"));
        editor->editColor(tr("LED Color On"),QColor(255, 255, 0),tr("Yellow"),true);
        editor->editColor(tr("LED Color Off"),QColor(128, 128, 128),tr("Gray"),true);
        editor->insertSplitLine(tr("Signal Value"));
        editor->editStr(tr("Off Value"),"0");
        editor->editStr(tr("On Value"),"1");
        editor->insertSplitLine(tr("Other Settings"));
        editor->editEnum(tr("Shape Style"),tr("circle"),shape);
        editor->editEnum(tr("Border Shape"),tr("Border"),borderShape);
    }
}

void LEDButton::setText(const QString &text)
{
    m_label->setText(text);
    PanelWidgetBase::setText(text);
}

void LEDButton::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=m_label->palette();
    palette.setColor(QPalette::WindowText,color);
    m_label->setPalette(palette);

}

void LEDButton::setvalue(const SigValueInfo &sigvalue)
{
    for(int i = 0; i < m_sig.m_valueList.size() ;++i)
    {
        if(m_sig.m_valueList.at(i).contains(sigvalue.valueDescription))
        {
            auto it = colorBand.constBegin();
            while (it != colorBand.constEnd())
            {
                if (it.value() == m_sig.m_valueList.at(i))
                {
                    m_light->setcolor(it.key());
                    break;
                }else
                {
                    m_light->setcolor("black");
                }
                ++it;
            }
        }
    }
}

void LEDButton::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    setLightShape(attri->getAttriValue("LEDshape").toInt());
}

void LEDButton::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("LEDshape",gettLightShape());
}

void LEDButton::updateAppearanceBySignal(const signalInfo &signal)
{

}

void LEDButton::RedBand(int red)
{
    m_red = red;

    if(!colorBand.contains("red"))
    {
        colorBand.insert("red","");
    }

    if (red >= 0 && red < m_sig.m_valueList.size())
    {
        colorBand["red"] = m_sig.m_valueList.at(red);
        colorBandNum["red"] = red;
    }
    else
    {
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "Error: Index out of range" << red;
    }
}

void LEDButton::YellowBand(int yellow)
{
    m_yellow = yellow;

    if(!colorBand.contains("yellow"))
    {
        colorBand.insert("yellow","");
    }

    if (yellow >= 0 && yellow < m_sig.m_valueList.size())
    {
        colorBand["yellow"] = m_sig.m_valueList.at(yellow);
        colorBandNum["yellow"] = yellow;
    }
    else
    {
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "Error: Index out of range" << yellow;
    }
}

void LEDButton::BlueBand(int blue)
{
    m_blue = blue;

    if(!colorBand.contains("blue"))
    {
        colorBand.insert("blue","");
    }

    if (blue >= 0 && blue < m_sig.m_valueList.size())
    {
        colorBand["blue"] = m_sig.m_valueList.at(blue);
        colorBandNum["blue"] = blue;
    }
    else
    {
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "Error: Index out of range" << blue;
    }
}

void LEDButton::GreenBand(int green)
{
    m_green = green;
    if(!colorBand.contains("green"))
    {
        colorBand.insert("green","");
    }

    if (green >= 0 && green < m_sig.m_valueList.size())
    {
        colorBand["green"] = m_sig.m_valueList.at(green);
        colorBandNum["green"] = green;
    }
    else
    {
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "Error: Index out of range" << green;
    }
}

void LEDButton::GrayBand(int gray)
{
    m_gray = gray;
    if(!colorBand.contains("gray"))
    {
        colorBand.insert("gray","");
    }

    if (gray >= 0 && gray < m_sig.m_valueList.size())
    {
        colorBand["gray"] = m_sig.m_valueList.at(gray);
        colorBandNum["gray"] = gray;
    }
    else
    {
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "Error: Index out of range" << gray;
    }
}

void LEDButton::BlackBand(int black)
{
    m_black = black;
    if(!colorBand.contains("black"))
    {
        colorBand.insert("black","");
    }

    if (black >= 0 && black < m_sig.m_valueList.size())
    {
        colorBand["black"] = m_sig.m_valueList.at(black);
        colorBandNum["black"] = black;
    }
    else
    {
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "Error: Index out of range" << black;
    }
}

void LEDButton::setLightShape(int Style)
{
    ShapeStyle = Style;
    if(Style == 0)
    {
        m_light->setShowRect(false);
    }
    else if(Style == 1)
    {
        m_light->setShowRect(true);
    }
}

void LEDButton::setBorderShape(int BorderShape)
{
    m_BorderShape = BorderShape;
    if(m_BorderShape == 0)
    {
        m_light->setBorderOutColorStart(QColor(255, 255, 255));
        m_light->setBorderInColorStart(QColor(166, 166, 166));
        m_light->setBorderOutColorEnd(QColor(166, 166, 166));
        m_light->setBorderInColorEnd(QColor(255, 255, 255));
    }
    else if(m_BorderShape == 1)
    {
        m_light->setBorderOutColorStart(Qt::white);
        m_light->setBorderInColorStart(Qt::white);
        m_light->setBorderOutColorEnd(Qt::white);
        m_light->setBorderInColorEnd(Qt::white);
    }
}

void LEDButton::initForm()
{
    type = 0;

    QTimer *timer = new QTimer(this);
    timer->setInterval(1000);
    connect(timer, SIGNAL(timeout()), this, SLOT(updateValue()));
    timer->start();
    updateValue();
}

void LEDButton::updateValue()
{
    if (type == 0) {
        m_light->setLightGreen();
        type = 1;
    } else if (type == 1) {
        m_light->setLightGreen();
        type = 2;
    } else if (type == 2) {
        m_light->setLightGreen();
        type = 0;
    }
}

Lightbutton::Lightbutton(QWidget *parent)
{
    Q_UNUSED(parent);
    text = "";
    textColor = QColor(255, 255, 255);
    alarmColor = QColor(255, 107, 107);
    normalColor = QColor(10, 10, 10);

    borderOutColorStart = QColor(255, 255, 255);
    borderOutColorEnd = QColor(166, 166, 166);

    borderInColorStart = QColor(166, 166, 166);
    borderInColorEnd = QColor(255, 255, 255);

    bgColor = QColor(100, 184, 255);

    showRect = false;
    showOverlay = true;
    overlayColor = QColor(255, 255, 255);

    canMove = false;
    this->installEventFilter(this);

    isAlarm = false;
    timerAlarm = new QTimer(this);
    connect(timerAlarm, SIGNAL(timeout()), this, SLOT(alarm()));
    timerAlarm->setInterval(500);

    colorMap["red"] = &Lightbutton::setRed;
    colorMap["yellow"] = &Lightbutton::setYellow;
    colorMap["gray"] = &Lightbutton::setGray;
    colorMap["blue"] = &Lightbutton::setBlue;
    colorMap["red"] = &Lightbutton::setRed;
    colorMap["black"] = &Lightbutton::setBlack;
    colorMap["green"] = &Lightbutton::setGreen;
}

QString Lightbutton::getText() const
{
    return this->text;
}

QColor Lightbutton::getTextColor() const
{
    return this->textColor;
}

QColor Lightbutton::getAlarmColor() const
{
    return this->alarmColor;
}

QColor Lightbutton::getNormalColor() const
{
    return this->normalColor;
}

QColor Lightbutton::getBorderOutColorStart() const
{
    return this->borderOutColorStart;
}

QColor Lightbutton::getBorderOutColorEnd() const
{
    return this->borderOutColorEnd;
}

QColor Lightbutton::getBorderInColorStart() const
{
    return this->borderInColorStart;
}

QColor Lightbutton::getBorderInColorEnd() const
{
    return this->borderInColorEnd;
}

QColor Lightbutton::getBgColor() const
{
    return this->bgColor;
}

bool Lightbutton::getCanMove() const
{
    return this->canMove;
}

bool Lightbutton::getShowRect() const
{
    return this->showRect;
}

bool Lightbutton::getShowOverlay() const
{
    return this->showOverlay;
}

QColor Lightbutton::getOverlayColor() const
{
    return this->overlayColor;
}

QSize Lightbutton::sizeHint() const
{
    return QSize(50, 50);
}

QSize Lightbutton::minimumSizeHint() const
{
    return QSize(10, 10);
}

void Lightbutton::setcolor(QString color)
{
    auto it = colorMap.find(color);
    if (it != colorMap.end()) {
        (this->*(it.value()))();
    } else {
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "Unknown color:" << color;
    }
}

bool Lightbutton::eventFilter(QObject *watched, QEvent *event)
{
    if (canMove) {
        static QPoint lastPoint;
        static bool pressed = false;
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);

        if (mouseEvent->type() == QEvent::MouseButtonPress) {
            if (this->rect().contains(mouseEvent->pos()) && (mouseEvent->button() == Qt::LeftButton)) {
                lastPoint = mouseEvent->pos();
                pressed = true;
            }
        } else if (mouseEvent->type() == QEvent::MouseMove && pressed) {
            int dx = mouseEvent->pos().x() - lastPoint.x();
            int dy = mouseEvent->pos().y() - lastPoint.y();
            this->move(this->x() + dx, this->y() + dy);
        } else if (mouseEvent->type() == QEvent::MouseButtonRelease && pressed) {
            pressed = false;
        }
    }

    return QWidget::eventFilter(watched, event);
}

void Lightbutton::setText(const QString &text)
{
    if (this->text != text) {
        this->text = text;
        this->update();
    }
}

void Lightbutton::setTextColor(const QColor &textColor)
{
    if (this->textColor != textColor) {
        this->textColor = textColor;
        this->update();
    }
}

void Lightbutton::setAlarmColor(const QColor &alarmColor)
{
    if (this->alarmColor != alarmColor) {
        this->alarmColor = alarmColor;
        this->update();
    }
}

void Lightbutton::setNormalColor(const QColor &normalColor)
{
    if (this->normalColor != normalColor) {
        this->normalColor = normalColor;
        this->update();
    }
}

void Lightbutton::setBorderOutColorStart(const QColor &borderOutColorStart)
{
    if (this->borderOutColorStart != borderOutColorStart) {
        this->borderOutColorStart = borderOutColorStart;
        this->update();
    }
}

void Lightbutton::setBorderOutColorEnd(const QColor &borderOutColorEnd)
{
    if (this->borderOutColorEnd != borderOutColorEnd) {
        this->borderOutColorEnd = borderOutColorEnd;
        this->update();
    }
}

void Lightbutton::setBorderInColorStart(const QColor &borderInColorStart)
{
    if (this->borderInColorStart != borderInColorStart) {
        this->borderInColorStart = borderInColorStart;
        this->update();
    }
}

void Lightbutton::setBorderInColorEnd(const QColor &borderInColorEnd)
{
    if (this->borderInColorEnd != borderInColorEnd) {
        this->borderInColorEnd = borderInColorEnd;
        this->update();
    }
}

void Lightbutton::setBgColor(const QColor &bgColor)
{
    if (this->bgColor != bgColor) {
        this->bgColor = bgColor;
        this->update();
    }
}

void Lightbutton::setCanMove(bool canMove)
{
    if (this->canMove != canMove) {
        this->canMove = canMove;
        this->update();
    }
}

void Lightbutton::setShowRect(bool showRect)
{
    if (this->showRect != showRect) {
        this->showRect = showRect;
        this->update();
    }
}

void Lightbutton::setShowOverlay(bool showOverlay)
{
    if (this->showOverlay != showOverlay) {
        this->showOverlay = showOverlay;
        this->update();
    }
}

void Lightbutton::setOverlayColor(const QColor &overlayColor)
{
    if (this->overlayColor != overlayColor) {
        this->overlayColor = overlayColor;
        this->update();
    }
}

void Lightbutton::setGreen()
{
    textColor = QColor(255, 255, 255);
    setBgColor(QColor(0, 166, 0));
}

void Lightbutton::setRed()
{
    textColor = QColor(255, 255, 255);
    setBgColor(QColor(255, 0, 0));
}

void Lightbutton::setYellow()
{
    textColor = QColor(25, 50, 7);
    setBgColor(QColor(238, 238, 0));
}

void Lightbutton::setBlack()
{
    textColor = QColor(255, 255, 255);
    setBgColor(QColor(10, 10, 10));
}

void Lightbutton::setGray()
{
    textColor = QColor(255, 255, 255);
    setBgColor(QColor(129, 129, 129));
}

void Lightbutton::setBlue()
{
    textColor = QColor(255, 255, 255);
    setBgColor(QColor(0, 0, 166));
}

void Lightbutton::setLightBlue()
{
    textColor = QColor(255, 255, 255);
    setBgColor(QColor(100, 184, 255));
}

void Lightbutton::setLightRed()
{
    textColor = QColor(255, 255, 255);
    setBgColor(QColor(255, 107, 107));
}

void Lightbutton::setLightGreen()
{
    textColor = QColor(255, 255, 255);
    setBgColor(QColor(24, 189, 155));
}

void Lightbutton::startAlarm()
{
    if (!timerAlarm->isActive()) {
        timerAlarm->start();
    }
}

void Lightbutton::stopAlarm()
{
    if (isAlarm) {
        textColor = QColor(255, 255, 255);
        bgColor = normalColor;
    } else {
        textColor = QColor(255, 255, 255);
        bgColor = alarmColor;
    }

    this->update();
    isAlarm = !isAlarm;
}

void Lightbutton::alarm()
{
    if (isAlarm) {
        textColor = QColor(255, 255, 255);
        bgColor = normalColor;
    } else {
        textColor = QColor(255, 255, 255);
        bgColor = alarmColor;
    }

    this->update();
    isAlarm = !isAlarm;
}

void Lightbutton::paintEvent(QPaintEvent *)
{
    int width = this->width();
    int height = this->height();
    int side = qMin(width, height);

    //绘制准备工作,启用反锯齿,平移坐标轴中心,等比例缩放
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);

    if (showRect) {
        //绘制矩形区域
        painter.setPen(Qt::NoPen);
        painter.setBrush(bgColor);
        painter.drawRoundedRect(this->rect(), 5, 5);

        //绘制文字
        if (!text.isEmpty()) {
            QFont font;
            font.setPixelSize(side - 20);
            painter.setFont(font);
            painter.setPen(textColor);
            painter.drawText(this->rect(), Qt::AlignCenter, text);
        }
    } else {
        painter.translate(width / 2, height / 2);
        painter.scale(side / 200.0, side / 200.0);

        //绘制外边框
        drawBorderOut(&painter);
        //绘制内边框
        drawBorderIn(&painter);
        //绘制内部指示颜色
        drawBg(&painter);
        //绘制居中文字
        drawText(&painter);
        //绘制遮罩层
        drawOverlay(&painter);
    }
}

void Lightbutton::drawBorderOut(QPainter *painter)
{
    int radius = 99;
    painter->save();
    painter->setPen(Qt::NoPen);
    QLinearGradient borderGradient(0, -radius, 0, radius);
    borderGradient.setColorAt(0, borderOutColorStart);
    borderGradient.setColorAt(1, borderOutColorEnd);
    painter->setBrush(borderGradient);
    painter->drawEllipse(-radius, -radius, radius * 2, radius * 2);
    painter->restore();
}

void Lightbutton::drawBorderIn(QPainter *painter)
{
    int radius = 90;
    painter->save();
    painter->setPen(Qt::NoPen);
    QLinearGradient borderGradient(0, -radius, 0, radius);
    borderGradient.setColorAt(0, borderInColorStart);
    borderGradient.setColorAt(1, borderInColorEnd);
    painter->setBrush(borderGradient);
    painter->drawEllipse(-radius, -radius, radius * 2, radius * 2);
    painter->restore();
}

void Lightbutton::drawBg(QPainter *painter)
{
    int radius = 80;
    painter->save();
    painter->setPen(Qt::NoPen);
    painter->setBrush(bgColor);
    painter->drawEllipse(-radius, -radius, radius * 2, radius * 2);
    painter->restore();
}

void Lightbutton::drawText(QPainter *painter)
{
    if (text.isEmpty()) {
        return;
    }

    int radius = 100;
    painter->save();

    QFont font;
    font.setPixelSize(85);
    painter->setFont(font);
    painter->setPen(textColor);
    QRect rect(-radius, -radius, radius * 2, radius * 2);
    painter->drawText(rect, Qt::AlignCenter, text);
    painter->restore();
}

void Lightbutton::drawOverlay(QPainter *painter)
{
    if (!showOverlay) {
        return;
    }

    int radius = 80;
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

