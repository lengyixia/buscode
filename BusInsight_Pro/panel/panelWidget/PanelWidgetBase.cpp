#include"PanelWidgetBase.h"
#include"lasaLog.h"
#include"panelsiganaldisplaydialog.h"
#include"DropableGraphicsView.h"
#include<QDebug>
#include<QMouseEvent>
#include<QMenu>
#include<QGraphicsScene>

PanelWidgetBase::PanelWidgetBase( QWidget *parent)
    :QWidget(parent)
{

}

PanelWidgetBase::PanelWidgetBase(const PAttriArray &attri, QWidget *parent):QWidget(parent)
{
   //基本参数
    m_moduleName=attri->getName();
    setGeometry(QRect(attri->getAttriValue("positionX").toInt(),
                      attri->getAttriValue("positionY").toInt(),
                      attri->getAttriValue("width").toInt(),
                      attri->getAttriValue("height").toInt()
                      ));
    m_text=attri->getAttriValue("height").toString();
    m_textColor.setRgb(attri->getAttriValue("textColor").toInt());
    m_chnType=Channel::ChannelType(attri->getAttriValue("chnType").toInt());
    m_ItemType=ItemType(attri->getAttriValue("ItemType").toInt());

    //信号参数
    m_sig.m_sigName=attri->getAttriValue("bindSignal").toInt();
    m_sig.m_msgId=attri->getAttriValue("msgId").toInt();
    m_sig.m_vname=attri->getAttriValue("chnName").toString();
}


void PanelWidgetBase::setModuleType(ItemType type)
{
    m_ItemType=type;
}

void PanelWidgetBase::setModuleName(const QString &moduleName)
{
    m_moduleName=moduleName;
}

void PanelWidgetBase::setText(const QString &text)
{
    m_text=text;
}

bool PanelWidgetBase::operator==(const PanelWidgetBase &item)
{
    return this->m_moduleName==item.m_moduleName;
}

void PanelWidgetBase::saveCfg(PAttriArray &attri)
{
  //基本参数
  attri->setAttribute("positionX",rect().x());
  attri->setAttribute("positionY",rect().y());
  attri->setAttribute("width",rect().width());
  attri->setAttribute("height",rect().height());
  attri->setAttribute("text",m_text);
  attri->setAttribute("textColor",m_textColor.rgb());
  attri->setAttribute("chnType",m_chnType);
  attri->setAttribute("ItemType",(int)m_ItemType);

  //信号参数
  attri->setAttribute("bindSignal",m_sig.m_sigName);
  attri->setAttribute("msgId",m_sig.m_msgId);
  attri->setAttribute("chnName",m_sig.m_vname);

}


void PanelWidgetBase::openPanelSiganelSelect()
{
    DbDisplayDialog::ChannelFlag flag;
    flag = DbDisplayDialog::kCanFlag;
    auto flagSave=AppSingleton<PanelSiganalDisplayDialog>::instance().windowFlags();
    AppSingleton<PanelSiganalDisplayDialog>::instance().setWindowFlags(AppSingleton<PanelSiganalDisplayDialog>::instance().windowFlags()|Qt::WindowStaysOnTopHint);
    AppSingleton<PanelSiganalDisplayDialog>::instance().showEsPanelSiganelDisDialog(m_ItemType);
    m_sig.reset();
    m_sig = AppSingleton<PanelSiganalDisplayDialog>::instance().getAllSignalInfo(flag);
    AppSingleton<PanelSiganalDisplayDialog>::instance().setWindowFlags(flagSave);
    if(!m_sig.m_sigName.isEmpty())
    {
        emit signalBand(m_sig.m_vname,
                        Utils::Base::formatHexNum(m_sig.m_msgId),
                        m_sig.m_sigName,this);
        updateAppearanceBySignal(m_sig);
        addPropToEditor((PanelPropertyEditorDialog *)sender());
    }
    //    emit sigValueChanged(sigInfo.m_msgId,sigInfo.m_vname,sigInfo.m_sigName,sigInfo.defaultText);
}


void PanelWidgetBase::mouseMoveEvent(QMouseEvent *event)
{
    if(m_isMousePress==true)
    {
        move(mapToParent(event->pos())-m_mousePoint);
    }
    else
    {
        QWidget::mouseMoveEvent(event);
    }
}

void PanelWidgetBase::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = true;
        m_mousePoint = event->pos();
        return event->accept();
    }
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&]()
        {
            auto editor=new PanelPropertyEditorDialog(this);
            connect(editor, &PanelPropertyEditorDialog::openPanelSiganelSelect,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::openPanelSiganelSelect);
            addPropToEditor(editor);
            editor->move(QCursor::pos());
            editor->resize(300,600);
            editor->show();
        });
        menu.addAction(tr("Delete"),[&](){
            emit sigRemoveItem(this);
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }
    //return QWidget::mousePressEvent(event);
}

void PanelWidgetBase::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = false;
    }
    else
    {
        QWidget::mouseReleaseEvent(event);
    }
}

void PanelWidgetBase::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    editor->setWindowIcon(QIcon(":/ICON/addSignal.png"));
    editor->setWindowTitle(m_text);
    editor->clearContent();
    editor->insertSplitLine(tr("Signal"));
    editor->editStr(tr("Signal"),"door");
    if(!m_sig.m_sigName.isEmpty())
    {
        editor->editStr(tr("Channel"),m_sig.m_vname,true);
        editor->editStr(tr("Name"),m_sig.m_sigName,true);
        editor->showStrList(tr("Value List"),m_sig.m_valueList.at(0),m_sig.m_valueList);
        editor->editStr(tr("Unit"),m_sig.m_unit,true);
        editor->editStr(tr("Minimum"),QString::number(m_sig.m_minPhyValue,'f',6),true);
        editor->editStr(tr("Maximum"),QString::number(m_sig.m_maxPhyValue,'f',6),true);
        editor->editStr(tr("Default"),QString::number(m_sig.defaultValue,'f',6),true);
        editor->editStr(tr("Default Text"),m_sig.defaultText,true);
    }
    editor->insertSplitLine(tr("BasicSettings"));
    editor->editInt(tr("Width"),width(),10,20);
    editor->editInt(tr("Height"),height(),10,20);
    editor->editStr(tr("Text"),m_text);
    editor->editColor(tr("Text Color"),m_textColor);
}

void PanelWidgetBase::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal);
}

