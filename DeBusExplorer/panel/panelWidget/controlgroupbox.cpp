#include "controlgroupbox.h"
#include "ui_controlgroupbox.h"
#include "PanelView.h"
#include"lasaLog.h"
#include"globalconstants.h"
#include<QPainter>
#include <QDir>
#include <QSettings>


int ControlGroupBox::m_GroupBoxNumber = -1;

ControlGroupBox::ControlGroupBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::ControlGroupBox)
{
    ui->setupUi(this);
    this->p_CenterWidget = ui->widget;
    m_GroupBoxNumber++;
    //ui->widget->setStyleSheet("#"+ui->widget->objectName()+tr("{background-color:rgb(%1,%2,%3); border: 1px solid gray;border-radius: 5px;}")
    //.arg(this->m_BkgColor.red()).arg(this->m_BkgColor.green()).arg(this->m_BkgColor.blue()));
    auto name=tr("GroupBox")+QString::number(m_GroupBoxNumber);
    this->setModuleName(name);
    this->setText(name);
    this->setModuleType(ItemType::ControlGroupBox,selectInvalid,component::nothing);
    ui->label->setCursor(Qt::ArrowCursor);
    ui->widget->setCursor(Qt::ArrowCursor);
}

ControlGroupBox::~ControlGroupBox()
{
    delete ui;
}

QColor ControlGroupBox::getTextColor() const
{
    return PanelWidgetBase::getTextColor();
}

QColor ControlGroupBox::getBackGroundColor() const
{
    return this->m_BkgColor;
}

void ControlGroupBox::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void ControlGroupBox::setTextColor(const QColor &color)
{
    ui->label->setStyleSheet(QString("color:%1;").arg(color2rgb(color)));
    PanelWidgetBase::setTextColor(color);

}

void ControlGroupBox::setTextFont(const QFont& textFont)
{
    ui->label->setFont(textFont);
    PanelWidgetBase::setTextFont(textFont);
}

void ControlGroupBox::setBackGroundColor(const QColor &bkgColor)
{
    this->m_BkgColor = bkgColor;
    update();
    //    ui->widget->setStyleSheet("#"+ui->widget->objectName()+tr("{background-color:rgb(%1,%2,%3); border: 1px solid gray;border-radius: 5px;}")
    //                        .arg(this->m_BkgColor.red()).arg(this->m_BkgColor.green()).arg(this->m_BkgColor.blue()));
}

void ControlGroupBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Settings"));
    editor->editColor("InnerBackgroundColor", "Inner Background Color", this->m_BkgColor);
    if (getGroupboxLayoutType() != 0)
        editor->editInt("LayoutMargin", "Left Margin", getLayoutMargin());
}

void ControlGroupBox::clearLayout(QLayout *layout, bool keepWidgets)
{
    if (layout == nullptr) {
        return;
    }

    QLayoutItem* item = nullptr;
    while ((item = layout->takeAt(0)) != nullptr) {
        if (QWidget* widget = item->widget()) {
            if (!keepWidgets) {
                widget->setParent(this->p_BelongPanelView);
                delete widget;
            } else {
                layout->removeWidget(widget);
                // 核心修改：保留父对象为PanelView，但校准位置到PanelView全局坐标
                widget->setParent(this->p_BelongPanelView);

                // 1. 把控件在GroupBox内的局部坐标转换为PanelView的全局坐标
                QPoint localPosInGroupBox = widget->pos(); // 控件在GroupBox/ui->widget内的位置
                QPoint groupBoxPosInPanelView = this->mapToParent(QPoint(0, 0)); // GroupBox在PanelView的位置
                QPoint widgetPosInPanelView = groupBoxPosInPanelView + localPosInGroupBox + this->getBorderDifference();

                // 2. 确保控件位置在PanelView可视区域内
                if (this->p_BelongPanelView) {
                    QRect panelViewRect = this->p_BelongPanelView->rect();
                    // 限制左边界
                    widgetPosInPanelView.setX(qMax(0, widgetPosInPanelView.x()));
                    // 限制上边界
                    widgetPosInPanelView.setY(qMax(0, widgetPosInPanelView.y()));
                    // 限制右边界（不超出PanelView宽度）
                    widgetPosInPanelView.setX(qMin(panelViewRect.width() - widget->width(), widgetPosInPanelView.x()));
                    // 限制下边界（不超出PanelView高度）
                    widgetPosInPanelView.setY(qMin(panelViewRect.height() - widget->height(), widgetPosInPanelView.y()));
                }

                // 3. 重置控件位置+确保显示
                widget->move(widgetPosInPanelView);
                widget->show();
                widget->raise();
            }
        } else if (QLayout* childLayout = item->layout()) {
            clearLayout(childLayout, keepWidgets);
            delete childLayout;
        }
        delete item;
    }
    delete layout;
    layout = nullptr;
}

QList<QWidget *> ControlGroupBox::getWidgetsFromLayout(QLayout *layout)
{
    QList<QWidget*> widgets;
    if (layout == nullptr) return widgets;

    // 仅读取布局项，用itemAt(i)遍历（不修改布局）
    for (int i = 0; i < layout->count(); ++i) {
        QLayoutItem* item = layout->itemAt(i);
        if (!item) continue;

        // 提取控件：仅记录，不修改父对象/布局项
        if (QWidget* widget = item->widget()) {
            widgets.append(widget);
        }
        // 递归处理嵌套布局：仅读取子布局控件，不销毁子布局
        else if (QLayout* childLayout = item->layout()) {
            widgets << getWidgetsFromLayout(childLayout);
        }
    }
    return widgets;
}
void ControlGroupBox::paintEvent(QPaintEvent *event)
{
    QPainter painter{this};
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing);
    QPen pen{Qt::darkGray,1};
    painter.setPen(pen);
    painter.setBrush(m_BkgColor);
    painter.drawRoundedRect(ui->widget->geometry(),3,3);
    painter.restore();
    QPen pen0{QBrush{QColor{0, 128, 128}},1,Qt::DashLine};
    pen0.setWidth(1);
    painter.setPen(pen0);
    if(m_drawVerticalAlignmentLine)
    {
        painter.drawLine(m_verticalAlignmentLine.first,m_verticalAlignmentLine.second);
    }
    if(m_drawHorizontalAlignmentLine)
    {
        painter.drawLine(m_horizontalAlignmentLine.first,m_horizontalAlignmentLine.second);
    }
    PanelWidgetBase::paintEvent(event);
}

void ControlGroupBox::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_BkgColor.setRgba(attri->getAttriValue("InnerbkgColor").toUInt());
    m_ChildList = attri->getAttriValue("childList").toString().split(',');
    auto layoutType = attri->getAttriValue("LayoutType").toInt();
    setGroupboxLayoutType(layoutType);
    auto leftMargin = attri->getAttriValue("LayoutMargin").toInt();
    setLayoutMargin(leftMargin);
    update();
}

void ControlGroupBox::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("InnerbkgColor",this->m_BkgColor.rgba());
    QStringList childList;
    for(auto panel : this->m_PanelList)
    {
        childList.append(static_cast<PanelWidgetBase*>(panel)->getModuleName());
    }
    attri->setAttribute("childList",childList.join(','));
    attri->setAttribute("LayoutType", getGroupboxLayoutType());
    attri->setAttribute("LayoutMargin", getLayoutMargin());
}

void ControlGroupBox::saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName = "")
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName, parentModuleName);
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    settings.beginGroup(customComponentName);
    settings.setValue("innerBackgroundColor",m_BkgColor.rgba());
    settings.setValue("LayoutType", QString::number(getGroupboxLayoutType()));
    settings.setValue("LayoutMargin", QString::number(getLayoutMargin()));
    // ControlBox模板保存内部控件相关逻辑
    // 获取当前布局内所有控件（包含的控件类型名称即可）
    QStringList controlList;
    QStringList locateList;
    int index = 0;
    if (getGroupboxLayoutType() == 1)
    {
        std::sort(m_PanelList.begin(), m_PanelList.end(), [](QFrame* p1, QFrame *p2){
            return p1->mapToGlobal(QPoint(0, 0)).y() < p2->mapToGlobal(QPoint(0, 0)).y();
        });
    }
    if (getGroupboxLayoutType() == 2)
    {
        std::sort(m_PanelList.begin(), m_PanelList.end(), [](QFrame* p1, QFrame *p2){
            return p1->mapToGlobal(QPoint(0, 0)).x() < p2->mapToGlobal(QPoint(0, 0)).x();
        });
    }

    for (auto innterpanel: m_PanelList)
    {
        auto panel = qobject_cast<PanelWidgetBase*>(innterpanel);
        auto groupBoxPos = mapToGlobal(QPoint(0, 0));

        if (panel)
        {
            QString subcustomComponentName = QString("%1_%2").arg(index++).arg((int)panel->getItemType());
            panel->saveCustomComponentPara(subcustomComponentName, customComponentName);
            auto controlPos = panel->mapToGlobal(QPoint(0, 0));
            auto disPos = controlPos - groupBoxPos;
            QString posStr = QString("%1.%2").arg(disPos.x()).arg(disPos.y());
            qDebug() << posStr;
            locateList.append(posStr);
            controlList.append(QString::number((int)panel->getItemType()));
        }
    }
    if (locateList.size() != controlList.size())
        return;
    settings.setValue("innterControlList", controlList.join(","));
    settings.setValue("innterControlPosList", locateList.join(","));
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
}

void ControlGroupBox::loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName = "")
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
    m_BkgColor.setRgba(settings.value("innerBackgroundColor").toUInt());
    setGroupboxLayoutType(settings.value("layoutType").toString().toUInt());
    setLayoutMargin(settings.value("LayoutMargin").toInt());
    // 内部控件相关参数
    auto controlStrList = settings.value("innterControlList").toString().split(",");
    auto posStrList = settings.value("innterControlPosList").toString().split(",");
    int index = 0;
    QList<PanelWidgetBase*> innerModuleList;
    for (auto controlStr: controlStrList)
    {
        int type = controlStr.toUInt();
        QString subcustomComponentName = QString("%1_%2").arg(index).arg(type);
        PanelWidgetBase *progressbar = p_BelongPanelView->addModuleToSceneExt(type);
        qDebug() << "progressbar" << progressbar;
        progressbar->loadCustomComponentPara(subcustomComponentName, customComponentName);
        auto posInfo = posStrList[index++];
        auto posList = posInfo.split(".");
        int x = 0, y = 0;
        if (posList.size() == 2)
        {
            x = posList[0].toInt();
            y = posList[1].toInt();
        }
        auto layoutType = getGroupboxLayoutType();
        if (layoutType == 0)
        {
            progressbar->setBelongingGb(this);
            m_PanelList.append(progressbar);
            m_PanelLoc.append(QPoint(x, y));
            qDebug() << QPoint(x, y);
        }
        else
        {
            innerModuleList.append(progressbar);
        }

    }
    if (getGroupboxLayoutType() != 0)

    {
        addModules(innerModuleList);
    }
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
    PanelWidgetBase::loadCustomComponentPara(customComponentName, parentModuleName);
}

void ControlGroupBox::getPanelList(QList<PanelWidgetBase *>& list)
{
    list.clear();
    for(auto panel : this->m_PanelList)
    {
        list.append(dynamic_cast<PanelWidgetBase*>(panel));
    }
}

void ControlGroupBox::getPanelLoc(QList<QPoint>& list)
{
    list = m_PanelLoc;
}

void ControlGroupBox::setControlPanelList(QList<QFrame*> panelList)
{
    this->m_PanelList = panelList;
}

void ControlGroupBox::setControlPanelLoc(QList<QPoint> locList)
{
    this->m_PanelLoc = locList;
}

void ControlGroupBox::copyControl(PanelWidgetBase *control)
{
    this->setText(dynamic_cast<ControlGroupBox*>(control)->getText());
    this->setTextColor(dynamic_cast<ControlGroupBox*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<ControlGroupBox*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<ControlGroupBox*>(control)->getBackgroundColor());
    this->setBackGroundColor(dynamic_cast<ControlGroupBox*>(control)->getBackGroundColor());
    this->setGroupboxLayoutType(dynamic_cast<ControlGroupBox*>(control)->getGroupboxLayoutType());
    PanelWidgetBase::copyControl(control);
}

void ControlGroupBox::initControlGroupBox()
{
    auto ppanelList = this->p_BelongPanelView->getModuleList();
    m_PanelList.clear();
    for(auto panel : ppanelList)
    {
        if(m_ChildList.contains(panel->getModuleName()))
        {
            if (getGroupboxLayoutType() == 0)
            {
                m_PanelList.append(panel);
                panel->setBelongingGb(this);
            }
            else
            {
                addModule(panel->mapToGlobal(QPoint(0, 0)), panel);
            }
        }
    }
}

QSize ControlGroupBox::getSizeDifference()
{
    return this->rect().size() - ui->widget->size();
}

QPoint ControlGroupBox::getBorderDifference()
{
    return ui->widget->mapToParent(ui->widget->rect().topLeft());
}

void ControlGroupBox::setWidgetSize(QSize size)
{
    ui->widget->resize(size);
}

QRect ControlGroupBox::getWidgetRect()
{
    QRect localGeometry = ui->widget->geometry();
    QPoint globalTopLeft = this->mapToParent(localGeometry.topLeft());
    // 构建子控件相对于全局的几何信息
    QRect globalGeometry(globalTopLeft, localGeometry.size());
    return globalGeometry;
}

void ControlGroupBox::clearAlignmentLine()
{
    m_drawHorizontalAlignmentLine=false;
    m_drawVerticalAlignmentLine=false;
    this->update();
}

void ControlGroupBox::addAlignmentLine(const QPoint &startPoint, const QPoint &endPoint)
{
    auto trueStartPoint{mapFromParent(startPoint)};
    auto trueEndPoint{mapFromParent(endPoint)};
    if(trueStartPoint.x()==trueEndPoint.x())
    {
        m_verticalAlignmentLine=qMakePair(trueStartPoint,trueEndPoint);
        m_drawVerticalAlignmentLine=true;
    }
    else
    {
        m_horizontalAlignmentLine=qMakePair(trueStartPoint,trueEndPoint);
        m_drawHorizontalAlignmentLine=true;
    }
    this->update();
}

void ControlGroupBox::setGroupboxLayoutType(int type)
{
    // 临时保存布局内的控件列表（切无布局时用）
    QList<QWidget*> layoutWidgets;
    if (type == 0 && (getGroupboxLayoutType() == 1 || getGroupboxLayoutType() == 2)) {
        // 先获取当前布局内的所有控件
        if (getGroupboxLayoutType() == 1 && p_vboxLayout) {
            layoutWidgets = getWidgetsFromLayout(p_vboxLayout);
        } else if (getGroupboxLayoutType() == 2 && p_hboxLayout) {
            layoutWidgets = getWidgetsFromLayout(p_hboxLayout);
        }
    }

    switch (type) {
    case 0:
    {
        switch (getGroupboxLayoutType()) {
        case 0:
            break;
        case 1:
        {
            clearLayout(p_vboxLayout, true);
            p_vboxLayout = nullptr; // 清空布局指针
            break;
        }
        case 2:
        {
            clearLayout(p_hboxLayout, true);
            p_hboxLayout = nullptr; // 清空布局指针
            break;
        }
        m_layoutMargin = 0;
        }
        // 新增：切无布局后，将布局内的控件重新加入m_PanelList（保留管理关系）
        if (!layoutWidgets.isEmpty()) {
            m_PanelList.clear();
            m_PanelLoc.clear();
            for (auto widget : layoutWidgets) {
                PanelWidgetBase* panel = dynamic_cast<PanelWidgetBase*>(widget);
                if (panel) {
                    // 1. 加入GroupBox的管理列表
                    m_PanelList.append(panel);
                    // 2. 记录控件相对于GroupBox的位置（用于后续移动GroupBox时联动）
                    QPoint panelPosInPanelView = panel->pos();
                    QPoint groupBoxPosInPanelView = this->mapToParent(QPoint(0, 0));
                    m_PanelLoc.append(panelPosInPanelView - groupBoxPosInPanelView);
                    // 3. 保留控件归属为当前GroupBox
                    panel->setBelongingGb(this);
                    // 4. 确保控件在PanelView内显示
                    panel->show();
                    panel->raise();
                }
            }
        }
        break;
    }
    case 1:
    {
        switch (getGroupboxLayoutType()) {
        case 0:
        {
            p_vboxLayout = new QVBoxLayout;
            p_CenterWidget->setLayout(p_vboxLayout);
            for (auto control: m_PanelList)
            {
                // 从PanelView移回GroupBox的ui->widget，并加入垂直布局
                control->setParent(this->p_CenterWidget);
                control->move(0, 0); // 布局会自动管理位置，先重置
                p_vboxLayout->addWidget(control);
            }
            break;
        }
        case 1:
        {
            break;
        }
        case 2:
        {
            QList<QWidget*> widgetList  = getWidgetsFromLayout(p_hboxLayout);
            clearLayout(p_hboxLayout, true);
            p_vboxLayout = new QVBoxLayout;
            for (auto widget: widgetList)
            {
                widget->setParent(this->p_CenterWidget);
                p_vboxLayout->addWidget(widget);
            }
            p_CenterWidget->setLayout(p_vboxLayout);
            break;
        }
        }
        break;
    }
    case 2:
    {
        switch (getGroupboxLayoutType()) {
        case 0:
        {
            p_hboxLayout = new QHBoxLayout;
            p_CenterWidget->setLayout(p_hboxLayout);
            for (auto control: m_PanelList)
            {
                // 从PanelView移回GroupBox的ui->widget，并加入水平布局
                control->setParent(this->p_CenterWidget);
                control->move(0, 0); // 布局会自动管理位置，先重置
                p_hboxLayout->addWidget(control);
            }
            break;
        }
        case 1:
        {
            QList<QWidget*> widgetList = getWidgetsFromLayout(p_vboxLayout);
            clearLayout(p_vboxLayout, true);
            p_hboxLayout = new QHBoxLayout;
            for (auto widget: widgetList)
            {
                widget->setParent(this->p_CenterWidget);
                p_hboxLayout->addWidget(widget);
            }
            p_CenterWidget->setLayout(p_hboxLayout);
            break;
        }
        case 2:
            break;
        }
        break;
    }
    }
    m_groupboxLayoutType = type;
    setLayoutMargin(getLayoutMargin());
    // 强制刷新GroupBox和PanelView绘制
    this->update();
    if (this->p_BelongPanelView) {
        this->p_BelongPanelView->update();
    }
}

void ControlGroupBox::addModule(const QPoint &pos, PanelWidgetBase *control)
{
    if (getGroupboxLayoutType() == 0)
        return;
    control->setBelongingGb(this);
    if (m_PanelList.indexOf(control) == -1)
        m_PanelList.append(control);
    if (getGroupboxLayoutType() == 1)
    {
        if (p_vboxLayout)
        {
            if (p_vboxLayout->indexOf(control) != -1)
                return;
            int index = 0;
            int minDis = INT_MAX;
            auto widgetList = getWidgetsFromLayout(p_vboxLayout);
            for (auto widget: widgetList)
            {
                auto posDis = qAbs(widget->mapToGlobal(QPoint(0, 0)).y() - pos.y());
                if (posDis < minDis)
                {
                    index = p_vboxLayout->indexOf(widget);
                    minDis = posDis;
                }
            }
            p_vboxLayout->insertWidget(index + 1, control);
        }
    }
    else if (getGroupboxLayoutType() == 2)
    {
        if (p_hboxLayout)
        {
            if (p_hboxLayout->indexOf(control) != -1)
                return;
            int index = 0;
            int minDis = INT_MAX;
            auto widgetList = getWidgetsFromLayout(p_hboxLayout);
            for (auto widget: widgetList)
            {
                auto posDis = qAbs(widget->mapToGlobal(QPoint(0, 0)).x() - pos.x());
                if (posDis < minDis)
                {
                    index = p_hboxLayout->indexOf(widget);
                    minDis = posDis;
                }
            }
            p_hboxLayout->insertWidget(index + 1, control);
        }
    }
    control->show();
}

void ControlGroupBox::addModules(QList<PanelWidgetBase *> controls)
{
    if (getGroupboxLayoutType() == 0)
        return;
    for (auto control: controls)
    {
        control->setBelongingGb(this);
        if (m_PanelList.indexOf(control) == -1)
            m_PanelList.append(control);
        if (getGroupboxLayoutType() == 1)
        {
            if (p_vboxLayout)
            {
                if (p_vboxLayout->indexOf(control) != -1)
                    return;
                p_vboxLayout->addWidget(control);
            }
        }
        else if (getGroupboxLayoutType() == 2)
        {
            if (p_hboxLayout)
            {
                if (p_hboxLayout->indexOf(control) != -1)
                    return;
                p_hboxLayout->addWidget(control);
            }
        }
        control->show();
    }
}

void ControlGroupBox::removeModule(PanelWidgetBase *control)
{
    if (getGroupboxLayoutType() == 0)
        return;
    control->setBelongingGb(nullptr);
    m_PanelList.removeAll(control);
    auto globalPoint = control->mapToGlobal(QPoint(0, 0));
    if (getGroupboxLayoutType() == 1)
    {
        p_vboxLayout->removeWidget(control);
    }
    else if (getGroupboxLayoutType() == 2)
    {
        p_hboxLayout->removeWidget(control);
    }
    QPoint localPoint = p_BelongPanelView->mapFromGlobal(globalPoint);
        control->setParent(p_BelongPanelView);
    control->move(localPoint);

    control->raise();
    control->show();
}

void ControlGroupBox::removeAllModule()
{
    auto tmpPanelList{m_PanelList};
    for (auto panel: tmpPanelList)
    {
        auto control = qobject_cast<PanelWidgetBase*>(panel);
        if (control)
        {
            qDebug() << control;
            control->setBelongingGb(nullptr);
            removeModule(control);
        }
    }

}

int ControlGroupBox::getLayoutMargin()
{
    return m_layoutMargin;
}

void ControlGroupBox::setLayoutMargin(int margin)
{
    m_layoutMargin =  margin;
    if (getGroupboxLayoutType() == 0)
        return;
    else if (getGroupboxLayoutType() == 1)
    {
        if (p_vboxLayout)
        {
            p_vboxLayout->setContentsMargins(margin, 0, 0, 0);
        }
    }
    else if (getGroupboxLayoutType() == 2)
    {
        if (p_hboxLayout)
        {
            p_hboxLayout->setContentsMargins(margin, 0, 0, 0);
        }
    }
}


