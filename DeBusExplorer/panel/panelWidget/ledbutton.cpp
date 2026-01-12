#include "ledbutton.h"
#include "ui_ledbutton.h"
#include "GlobalDefine.h"
#include"globalconstants.h"
#include <QMouseEvent>
#include <QMenu>
#include <QPainter>
#include <QDir>
#include <QSettings>

int LEDButton::sm_widgetCount=-1;
LEDButton::LEDButton(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::LEDButton),
    m_LEDColor(Qt::red)
{
    ui->setupUi(this);

    m_light = new Lightbutton;
    m_label = new QLabel;
    m_label->setCursor(Qt::ArrowCursor);
    m_light->setCursor(Qt::ArrowCursor);
    p_vboxlayout = new QVBoxLayout;
    ui->widget->setLayout(p_vboxlayout);
    p_vboxlayout->addWidget(m_light);
    p_vboxlayout->addWidget(m_label);
    p_vboxlayout->setContentsMargins(0, 0, 0, 0); //左，上，右，下
    p_vboxlayout->setStretch(0,1);
    p_vboxlayout->setStretch(1,0);
    p_vboxlayout->setSpacing(4);
    m_label->setMaximumHeight(50);
    setTextFont(m_textFont);
    m_light->setRed();

    ++sm_widgetCount;
    auto name=tr("LED")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::LED,selectDiscrete,component::Display);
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
        if(preSigName != m_sig.m_sigName || preSigName == "")
        {
            preSigName = m_sig.m_sigName;
            itemColors.clear();
            editor->insertSplitLine(tr("Module Setting"));
            int colorIndex = 0;
            int numColors = colors.size();
            if(!m_sig.m_valueList.isEmpty())
            {
                for (const auto& item : m_sig.m_valueList)
                {
                    QColor color = colors[colorIndex % numColors]; // 循环使用颜色列表中的颜色
                    editor->editColor(item,item, color);
                    itemColors.append(qMakePair(item, color));
                    colorIndex++;
                }
            }
            else
            {
                for(int i=m_sig.m_minPhyValue;i<=m_sig.m_maxPhyValue;i++)
                {
                    QColor color=colors[i%numColors];
                    editor->editColor(QString::number(i),QString::number(i),color);
                    itemColors.append(qMakePair("["+QString::number(i)+"]",color));
                }
            }
        }else
        {
            editor->insertSplitLine(tr("Module Setting"));
            for (auto it = itemColors.begin(); it != itemColors.end(); ++it)
            {
                editor->editColor(it->first,it->first, it->second);
            }
        }

        editor->editEnum("ShapeStyle",tr("Shape Style"),tr("circle"),shape);
        editor->editEnum("BorderShape",tr("Border Shape"),tr("Border"),borderShape);
    }
    else if(!m_sig.m_fieldName.isEmpty())
    {
        if(preFieldName != m_sig.m_fieldName || preFieldName == "")
        {
            preFieldName = m_sig.m_fieldName;
            itemColors.clear();
            editor->insertSplitLine(tr("Module Setting"));
            int colorIndex = 0;
            int numColors = colors.size();
            for (const auto& item : m_sig.m_valueList)
            {
                QColor color = colors[colorIndex % numColors]; // 循环使用颜色列表中的颜色
                editor->editColor(item,item, color);
                itemColors.append(qMakePair(item, color));
                colorIndex++;
            }
        }
        else
        {
            editor->insertSplitLine(tr("Module Setting"));
            for (auto it = itemColors.begin(); it != itemColors.end(); ++it)
            {
                editor->editColor(it->first,it->first, it->second);
            }
        }

        editor->editEnum("ShapeStyle",tr("Shape Style"),tr("circle"),shape);
        editor->editEnum("BorderShape",tr("Border Shape"),tr("Border"),borderShape);
        emit someIpSigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
    }
    else if(nullptr!=m_sysVar)
    {
        itemColors.clear();
        editor->insertSplitLine(tr("Module Setting"));
        int colorIndex = 0;
        int numColors = colors.size();
        for (const auto& item : m_sysVar->m_discreteMapping)
        {
            QColor color = colors[colorIndex % numColors]; // 循环使用颜色列表中的颜色
            auto propName{QString{"[%1]%2"}.arg(item.second).arg(item.first)};
            editor->editColor(propName,propName, color);
            itemColors.append(qMakePair(propName, color));
            colorIndex++;
        }
        editor->editEnum("ShapeStyle",tr("Shape Style"),tr("circle"),shape);
        editor->editEnum("BorderShape",tr("Border Shape"),tr("Border"),borderShape);
    }
    else
    {
        //默认显示
        editor->insertSplitLine(tr("Module Setting"));
        editor->editColor("LEDColor",tr("LED Color"),m_LEDColor);
        editor->editEnum("ShapeStyle",tr("Shape Style"),tr("circle"),shape);
        editor->editEnum("BorderShape",tr("Border Shape"),tr("Border"),borderShape);
    }
    QString showStr{layoutType == 0? "Bottom": "Left"};
    editor->editStrList("Layout type", "Layout Direction", showStr, typeList);
}

void LEDButton::setText(const QString &text)
{
    m_label->setText(text);
    PanelWidgetBase::setText(text);
}

void LEDButton::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    m_label->setStyleSheet(QString("color:%1;").arg(color2rgb(color)));

}

void LEDButton::setTextFont(const QFont &font)
{
    m_label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

int LEDButton::getBorderShape() const
{
    return m_BorderShape;
}

void LEDButton::setvalue(const SigValueInfo &sigvalue)
{    
    for(auto &p:itemColors)
    {
        if(!(p.first.contains('[') && p.first.contains(']')))
            continue;
        int lIndex{p.first.indexOf('[')};
        int rIndex{p.first.indexOf(']')};
        double phyvalue{p.first.mid(lIndex + 1, rIndex - lIndex - 1).toDouble()};
        if (sigvalue.phyValue == phyvalue)
        {
            m_light->setBgColor(p.second);
            break;
        }
    }
}

void LEDButton::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    setLightShape(attri->getAttriValue("LEDshape").toInt());
    m_LEDColor = attri->getAttriValue("LEDColor").value<QColor>();
    m_light->setBgColor(m_LEDColor);
    QString colors=attri->getAttriValue("ColorList").toString();
    QStringList colorList=colors.split(",");
    int i=0;
    for(auto& value: m_sig.m_valueList)
    {
        if(i>=colorList.size())
        {
            itemColors.append(qMakePair(value,Qt::red));
            continue;
        }
        itemColors.append(qMakePair(value,colorList.at(i++)));
    }
    m_BorderShape=attri->getAttriValue("BorderShape").toInt();
    setBorderShape(m_BorderShape);
    setLayoutType(attri->getAttriValue("LayoutType").toInt());
    preSigName = m_sig.m_sigName;
}

void LEDButton::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("LEDshape",gettLightShape());
    QVariant LEDValue = m_LEDColor;
    attri->setAttribute("LEDColor",LEDValue);
    QStringList list;
    for(auto& color:itemColors)
    {
        list.append(color.second.name());
    }
    QString colors=list.join(",");
    attri->setAttribute("ColorList", colors);
    attri->setAttribute("BorderShape", m_BorderShape);
    attri->setAttribute("LayoutType", getLayoutType());
}

void LEDButton::saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName)
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName, parentModuleName);
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    settings.beginGroup(customComponentName);
    settings.setValue("LEDshape",gettLightShape());
    QVariant LEDValue = m_LEDColor;
    settings.setValue("LEDColor",LEDValue);
    QStringList list;
    for(auto& color:itemColors)
    {
        list.append(color.second.name());
    }
    QString colors=list.join(",");
    settings.setValue("ColorList", colors);
    settings.setValue("BorderShape", m_BorderShape);
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
}

void LEDButton::loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName)
{
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    auto componentList{settings.value("panelComponentList").toStringList()};
    if(!componentList.contains(customComponentName))
    {
        return;
    }
    settings.beginGroup(customComponentName);
    //基本参数
    setLightShape(settings.value("LEDshape").toInt());
    m_LEDColor = settings.value("LEDColor").value<QColor>();
    m_light->setBgColor(m_LEDColor);
    QString colors=settings.value("ColorList").toString();
    QStringList colorList=colors.split(",");
    int i=0;
    for(auto& value: m_sig.m_valueList)
    {
        if(i>=colorList.size())
        {
            itemColors.append(qMakePair(value,Qt::red));
            continue;
        }
        itemColors.append(qMakePair(value,colorList.at(i++)));
    }
    m_BorderShape=settings.value("BorderShape").toInt();
    setBorderShape(m_BorderShape);
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
    PanelWidgetBase::loadCustomComponentPara(customComponentName, parentModuleName);
}

void LEDButton::convertToVerticalLatout()
{
    // 1. 清空原有布局中的控件（避免重复添加）
        QLayoutItem *item = nullptr;
        while ((item = p_hboxlayout->takeAt(0)) != nullptr) {
            // 保留控件所有权，仅移除布局关联
            delete item;
        }
        delete p_hboxlayout;
        p_hboxlayout = nullptr;
        p_vboxlayout = new QVBoxLayout;
        ui->widget->setLayout(p_vboxlayout);

        p_vboxlayout->addWidget(m_light);  // 先加LED（上）
        p_vboxlayout->addWidget(m_label);  // 再加标签（下）

        p_vboxlayout->setDirection(QVBoxLayout::TopToBottom); // 从上到下排列
        p_vboxlayout->setContentsMargins(0, 0, 0, 0);         // 无内边距
        p_vboxlayout->setSpacing(1);                          // 控件间距4px
        p_vboxlayout->setStretch(0, 1);                       // LED占1份（拉伸）
        p_vboxlayout->setStretch(1, 0);                       // 标签不拉伸



        // 5. 刷新布局和控件显示
        p_vboxlayout->update();
        this->updateGeometry();
        this->repaint();
}

void LEDButton::convertToHorizontalLayout()
{
    // 1. 清空原有布局中的控件
        QLayoutItem *item = nullptr;
        while ((item = p_vboxlayout->takeAt(0)) != nullptr) {
            delete item;
        }
        delete  p_vboxlayout;
        p_vboxlayout = nullptr;
        p_hboxlayout = new QHBoxLayout;
        ui->widget->setLayout(p_hboxlayout);

        p_hboxlayout->addWidget(m_label);  // 先加LED（左）
        p_hboxlayout->addWidget(m_light);  // 再加标签（右）

        p_hboxlayout->setContentsMargins(0, 0, 0, 0);        // 无内边距
        p_hboxlayout->setSpacing(1);                         // 控件间距4px
        p_hboxlayout->setStretch(0, 0);                      // LED占1份（拉伸）
        p_hboxlayout->setStretch(1, 1);                      // 标签不拉伸
        // 5. 刷新布局和控件显示
        p_hboxlayout->update();
        this->updateGeometry();
        this->repaint();
}

void LEDButton::setLayoutType(int type)
{
    if (layoutType == type)
        return;
    layoutType = type;
    int width = this->getWidth();
    int height = this->getHeight();
    int max = width > height? width: height;
    int min = width > height? height: width;
    switch (type) {
    case 0:
    {
        convertToVerticalLatout();
        this->setWidth(min);
        this->setHeight(max);
        break;
    }
    case 1:
    {
        convertToHorizontalLayout();
        this->setWidth(max);
        this->setHeight(min);
        break;
    }
    }
}

int LEDButton::getLayoutType()
{
    return layoutType;
}

void LEDButton::setItemColors(QString Colors)
{
    QStringList colorList=Colors.split(",");
    int i=0;
    for(auto& value: m_sig.m_valueList)
    {
        if(i>=colorList.size())
        {
            itemColors.append(qMakePair(value,Qt::red));
            continue;
        }
        itemColors.append(qMakePair(value,colorList.at(i++)));
    }
}

QString LEDButton::getItemColors()
{
    QStringList list;
    for(auto& color:itemColors)
    {
        list.append(color.second.name());
    }
    QString colors=list.join(",");
    return colors;
}

void LEDButton::copyControl(PanelWidgetBase *control)
{
    this->setLightShape(dynamic_cast<LEDButton*>(control)->gettLightShape());
    this->setBorderShape(dynamic_cast<LEDButton*>(control)->getBorderShape());
    this->setEDColor(dynamic_cast<LEDButton*>(control)->getLedColor());
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty() || !this->m_sig.m_fieldName.isEmpty())
    {
        preSigName = this->m_sig.m_sigName;
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
    }
    if(!m_sig.m_fieldName.isEmpty())
    {
        preFieldName = this->m_sig.m_fieldName;
        emit someIpSigSendBand(m_sig.m_fileName,QString("%1-%2").arg(m_sig.m_serviceId).arg(m_sig.m_serviceInstanceId),m_sig.m_instanceName);
    }
    this->setText(dynamic_cast<LEDButton*>(control)->getText());
    this->setTextColor(dynamic_cast<LEDButton*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<LEDButton*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<LEDButton*>(control)->getBackgroundColor());
    this->setLayoutType(dynamic_cast<LEDButton*>(control)->getLayoutType());
    this->setItemColors(dynamic_cast<LEDButton*>(control)->getItemColors());
    PanelWidgetBase::copyControl(control);
}

void LEDButton::refreshSomeIpData()
{
    double phyvalue{m_sig.m_cpp->getPhyValue().getValueNum()};
    QString key = QString("[%1]").arg(phyvalue);
    for(auto &p:itemColors)
    {
        if(p.first.contains(key))
        {
            m_light->setBgColor(p.second);
            break;
        }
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
        m_light->setBorderOutColorStart(QColor(240, 240, 240));
        m_light->setBorderInColorStart(QColor(240, 240, 240));
        m_light->setBorderOutColorEnd(QColor(240, 240, 240));
        m_light->setBorderInColorEnd(QColor(240, 240, 240));
    }
}

void LEDButton::setEDColor(QColor LEDColor)
{
    m_LEDColor = LEDColor;
    m_light->setBgColor(LEDColor);

}

void LEDButton::colorChanged(const QString &propertyName, const QColor &newColor)
{   
    auto iter=itemColors.begin();
    for(;iter!=itemColors.end();iter++)
    {
        if(iter->first==propertyName)
        {
            iter->second=newColor;
            m_LEDColor = newColor;
            m_light->setBgColor(newColor);
        }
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

void LEDButton::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void LEDButton::refreshBySysVar()
{
    QString key;
    for(const auto &pair:m_sysVar->m_discreteMapping)
    {
        if(m_sysVar->value().toDouble()==pair.second)
        {
            key=QString{"[%1]%2"}.arg(pair.second).arg(pair.first);
            break;
        }
    }
    if(key.isEmpty())
    {
        return;
    }
    for(auto &p:itemColors)
    {
        if(p.first==key)
        {
            m_light->setBgColor(p.second);
            break;
        }
    }
}

void LEDButton::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
    itemColors.clear();
    int colorIndex = 0;
    int numColors = colors.size();
    for (const auto& item : m_sysVar->m_discreteMapping)
    {
        QColor color = colors[colorIndex % numColors]; // 循环使用颜色列表中的颜色
        auto propName{QString{"[%1]%2"}.arg(item.second).arg(item.first)};
        itemColors.append(qMakePair(propName, color));
        colorIndex++;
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

