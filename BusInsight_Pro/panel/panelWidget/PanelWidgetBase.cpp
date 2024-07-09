#include"PanelWidgetBase.h"
#include"lasaLog.h"
#include"panelsiganaldisplaydialog.h"
#include"DropableGraphicsView.h"
#include"xmodule.h"
#include<QDebug>
#include<QMouseEvent>
#include<QMenu>
#include<QGraphicsScene>

PanelWidgetBase::PanelWidgetBase( QWidget *parent)
    :QFrame(parent)
{
    setFocusPolicy(Qt::StrongFocus);
}

QString PanelWidgetBase::getSignalGroupName()
{
    if(!m_groupBox.isEmpty())
        return m_groupBox.keys().first();
    else
        return "";
}

QString PanelWidgetBase::getSignalGroupVname()
{
    if(!m_groupBox.isEmpty())
    {
        return m_groupBox.constBegin().value().first().m_vname;
    }
    else
    {
        return "";
    }
}

void PanelWidgetBase::setModuleType(ItemType type,signalType sigType)
{
    m_ItemType=type;
    m_signalType=sigType;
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

void PanelWidgetBase::loadCfg(const PAttriArray &attri)
{
    //基本参数
    move(attri->getAttriValue("positionX").toInt(),attri->getAttriValue("positionY").toInt());
    setWidth(attri->getAttriValue("width").toInt());
    setHeight(attri->getAttriValue("height").toInt());
    setModuleName(attri->getName());
    setText(attri->getAttriValue("text").toString());
    m_textColor.setRgb(attri->getAttriValue("textColor").toInt());
    setTextColor(m_textColor);
    setModuleType(ItemType(attri->getAttriValue("itemType").toInt()),signalType(attri->getAttriValue("signalType").toInt()));

    if(m_ItemType != ItemType::GroupBox)
    {
        //信号参数
        signalInfo tmp;
        tmp.reset();
        tmp.m_sigName=attri->getAttriValue("bindSignal").toString();
        tmp.m_vname=attri->getAttriValue("chnName").toString();
        tmp.m_msgId=attri->getAttriValue("signalID").toUInt();
        m_sig.reset();
        AppSingleton<PanelSiganalDisplayDialog>::instance().fillSignalInfo(m_sig,tmp.m_vname,tmp.m_sigName,tmp.m_msgId);
        if(!m_sig.m_sigName.isEmpty())
        {
            //m_sig.printSignalInfo();
            updateAppearanceBySignal(m_sig);
        }
        else
        {
            sawarn<<"get signal from db failed.";
        }
    }else
    {
        QString groupName = attri->getAttriValue("groupName").toString();
        QString chnName = attri->getAttriValue("groupChnName").toString();
        quint32 id = attri->getAttriValue("groupID").toUInt();
        m_groupBox.clear();
        AppSingleton<PanelSiganalDisplayDialog>::instance().fillsigGroupInfo(m_groupBox,groupName,chnName,id);

        if(!m_groupBox.isEmpty())
        {
            updateAppearanceBySignal(m_sig);
        }
        else{
            qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "fail dbc load";
        }
    }
}

void PanelWidgetBase::saveCfg(PAttriArray &attri)
{
    //基本参数
    sabug<<"lasa0";
    attri->setAttribute("positionX",pos().x());
    attri->setAttribute("positionY",pos().y());
    attri->setAttribute("width",width());
    attri->setAttribute("height",height());
    attri->setName(m_moduleName);
    attri->setAttribute("text",m_text);
    attri->setAttribute("textColor",m_textColor.rgb());
    attri->setAttribute("itemType",(int)m_ItemType);
    attri->setAttribute("signalType",(int)m_signalType);
    sabug<<"lasa1";
    //信号参数
    attri->setAttribute("bindSignal",m_sig.m_sigName);
    sabug<<"lasa2";
    attri->setAttribute("chnName",m_sig.m_vname);
    sabug<<"lasa3";
    attri->setAttribute("signalID",m_sig.m_msgId);
    sabug<<"lasa4";
    //存储groupbox
    if(!m_groupBox.isEmpty())
    {
        attri->setAttribute("groupName",m_groupBox.keys().first());
        attri->setAttribute("groupChnName",m_groupBox.first().first().m_vname);
        attri->setAttribute("groupID",m_groupBox.first().first().m_msgId);
    }

}


void PanelWidgetBase::openPanelSiganelSelect()
{
    DbDisplayDialog::ChannelFlag flag;
    flag = DbDisplayDialog::kCanFlag;
    auto flagSave=AppSingleton<PanelSiganalDisplayDialog>::instance().windowFlags();
    AppSingleton<PanelSiganalDisplayDialog>::instance().setWindowFlags(AppSingleton<PanelSiganalDisplayDialog>::instance().windowFlags()|Qt::WindowStaysOnTopHint);
    AppSingleton<PanelSiganalDisplayDialog>::instance().showEsPanelSiganelDisDialog(m_signalType);
    if(m_signalType != signalType::signalGroup)
    {
        m_sig.reset();
        m_sig = AppSingleton<PanelSiganalDisplayDialog>::instance().getAllSignalInfo(flag);
        if(!m_sig.m_sigName.isEmpty())
        {
            setText(m_sig.m_sigName);
            updateAppearanceBySignal(m_sig);
            addPropToEditor((PanelPropertyEditorDialog *)sender());
        }
    }else
    {
        m_groupBox.clear();
        m_groupBox = AppSingleton<PanelSiganalDisplayDialog>::instance().getSignalGroupInfo(flag);
        if(!m_groupBox.isEmpty())
        {
            setText(m_groupBox.keys().first());
            addPropToEditor((PanelPropertyEditorDialog *)sender());
        }
    }
    AppSingleton<PanelSiganalDisplayDialog>::instance().setWindowFlags(flagSave);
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
        //return event->accept();
    }
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&]()
        {
            auto editor=new PanelPropertyEditorDialog(this);
            editor->setWindowIcon(QIcon(":/resource/mainwindow/bs_setting.png"));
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
    editor->setWindowTitle(m_text);
    editor->clearContent();
    //basic
    editor->insertSplitLine(tr("Basic Settings"));
    editor->editInt(tr("Width"),width(),10,20);
    editor->editInt(tr("Height"),height(),10,20);
    editor->editStr(tr("Text"),m_text);
    editor->editColor(tr("Text Color"),m_textColor);
    //signal
    if(m_signalType != signalType::signalGroup)
    {
        editor->insertSplitLine(tr("Signal Setting"));
        editor->editStrByChose(tr("Signal"),m_sig.m_sigName,true,false);
        if(!m_sig.m_sigName.isEmpty())
        {
            editor->editStr(tr("Channel"),m_sig.m_vname,true);
            if(!m_sig.m_valueList.isEmpty())
            {
                editor->showStrList(tr("Value List"),m_sig.m_valueList.at(0),m_sig.m_valueList);
            }
            editor->editStr(tr("Unit"),m_sig.m_unit,true);
            editor->editStr(tr("Minimum"),QString::number(m_sig.m_minPhyValue,'f',6),true);
            editor->editStr(tr("Maximum"),QString::number(m_sig.m_maxPhyValue,'f',6),true);
            editor->editStr(tr("Default"),QString::number(m_sig.defaultValue,'f',6),true);
            editor->editStr(tr("Default Text"),m_sig.defaultText,true);
        }
    }else  //signal group
    {
        editor->insertSplitLine(tr("Signal Group Setting"));
        QString signalGroupName = m_groupBox.isEmpty() ? "" : m_groupBox.keys().first();
        editor->editStrByChose(tr("Signal Group"),signalGroupName,true,false);
    }
}

void PanelWidgetBase::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal);
}

void PanelWidgetBase::focusInEvent(QFocusEvent *event)
{
    QFrame::setFrameShape(WinPanel);
    QFrame::setLineWidth(2);
    return QFrame::focusInEvent(event);
}

void PanelWidgetBase::focusOutEvent(QFocusEvent *event)
{
    QFrame::setFrameShape(NoFrame);
    return QFrame::focusInEvent(event);
}

