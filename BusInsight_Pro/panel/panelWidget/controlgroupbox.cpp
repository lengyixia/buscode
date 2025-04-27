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
}

void ControlGroupBox::saveCustomComponentPara(const QString &customComponentName)
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName);
    const QString fileName = QDir::homePath() + "/AppData/Local/SapaProject/"+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    settings.beginGroup(customComponentName);
    settings.setValue("innerBackgroundColor",m_BkgColor.rgba());
    settings.endGroup();
}

void ControlGroupBox::loadCustomComponentPara(const QString &customComponentName)
{
    const QString fileName = QDir::homePath() + "/AppData/Local/SapaProject/"+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    auto componentList{settings.value("panelComponentList").toStringList()};
    if(!componentList.contains(customComponentName))
    {
        return;
    }
    settings.beginGroup(customComponentName);
    //基本参数
    m_BkgColor.setRgba(settings.value("innerBackgroundColor").toUInt());
    PanelWidgetBase::loadCustomComponentPara(customComponentName);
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
    auto ppanelList = this->p_BelongPanelView->getModuleList();
    m_PanelList.clear();
    for(auto panel : ppanelList)
    {
        if(m_ChildList.contains(panel->getModuleName()))
        {
            m_PanelList.append(panel);
            panel->setBelongingGb(this);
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


