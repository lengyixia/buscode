#include "controlgroupbox.h"
#include "ui_controlgroupbox.h"
#include "PanelView.h"
#include"lasaLog.h"
#include<QPainter>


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
    this->setModuleType(ItemType::ControlGroupBox,signalType::noSiganl,component::nothing);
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
    QPalette palette = ui->label->palette();
    palette.setColor(QPalette::WindowText, color);
    ui->label->setPalette(palette);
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
    //ui->widget->setStyleSheet("#"+ui->widget->objectName()+tr("{background-color:rgb(%1,%2,%3); border: 1px solid gray;border-radius: 5px;}")
                        //.arg(this->m_BkgColor.red()).arg(this->m_BkgColor.green()).arg(this->m_BkgColor.blue()));
}

void ControlGroupBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Settings"));
    editor->editColor("InnerBackgroundColor", "Outter Background Color", this->m_BkgColor);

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
    m_BkgColor.setRgb(attri->getAttriValue("InnerbkgColor").toInt());
    ui->widget->setStyleSheet("#"+ui->widget->objectName()+tr("{background-color:rgb(%1,%2,%3); border: 1px solid gray;border-radius: 5px;}")
                        .arg(this->m_BkgColor.red()).arg(this->m_BkgColor.green()).arg(this->m_BkgColor.blue()));
    QStringList childList = attri->getAttriValue("childList").toStringList();
    auto ppanelList = this->p_BelongPanelView->getModuleList();
    m_PanelList.clear();
    for(auto panel : ppanelList)
    {
        int index = childList.indexOf(panel->getModuleName());
        if(index != -1)
        {
            m_PanelList.append(panel);
        }
    }
}

void ControlGroupBox::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("InnerbkgColor",this->m_BkgColor.rgb());
    QStringList childList;
    for(auto panel : this->m_PanelList)
    {
        childList.append(static_cast<PanelWidgetBase*>(panel)->getModuleName());
    }
    attri->setAttribute("childList",childList);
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
    PanelWidgetBase::copyControl(control);
}

void ControlGroupBox::initControlGroupBox()
{
    m_PanelLoc.clear();
    p_BelongPanelView->getFollowersInsideGroupBox(this);
    if(this->m_PanelList.size() == 0)
    {
        return;
    }
    for(auto panel:this->m_PanelList)
    {
        dynamic_cast<PanelWidgetBase*>(panel)->setBelongingGb(this);
        m_PanelLoc.append(mapToGlobal(panel->pos()) - mapToGlobal(this->pos()));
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
//    sabug<<"startPoint:"<<startPoint;
//    sabug<<"mapFromParent(startPoint):"<<mapFromParent(startPoint);
//    sabug<<"endPoint:"<<endPoint;
//    sabug<<"mapFromParent(endPoint):"<<mapFromParent(endPoint);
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


