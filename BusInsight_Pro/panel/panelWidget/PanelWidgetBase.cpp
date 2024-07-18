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
    setMouseTracking(true);
    QTimer::singleShot(1,[&](){setFrameWidth(m_leaveBorderWidth);});

    //绑定bscore同base
    connect(&AppSingleton<BsCore>::instance(), &BsCore::regisetPanelFuc, this, &PanelWidgetBase::regisetPanelFuc);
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

void PanelWidgetBase::setModuleType(ItemType type,signalType sigType,component comType)
{
    m_ItemType=type;
    m_signalType=sigType;
    m_type = comType;
}

void PanelWidgetBase::enterEvent(QEvent *event)
{ 
    setFrameWidth(m_enterBorderWidth);
    if(!m_isFilterInstalled)
    {
        customInstallFilter(true);
        m_isFilterInstalled=true;
    }
    return QFrame::enterEvent(event);
}

void PanelWidgetBase::leaveEvent(QEvent *event)
{
    setFrameWidth(m_leaveBorderWidth);
    if(m_isFilterInstalled)
    {
        customInstallFilter(false);
        m_isFilterInstalled=false;
    }
    clearFocus();
    return QFrame::leaveEvent(event);
}

void PanelWidgetBase::resizeEvent(QResizeEvent *event)
{
    int width = this->width();
    int height = this->height();
    rectRightBottom = QRectF(width - pointSize, height - pointSize, pointSize, pointSize);
    rectRight = QRectF(width - pointSize, 0, pointSize, height-pointSize);
    rectBottom = QRectF(0, height - pointSize, width-pointSize, pointSize);
    return QFrame::resizeEvent(event);
}

void PanelWidgetBase::setModuleName(const QString &moduleName)
{
    setObjectName(moduleName);
//    QFrame::setStyleSheet("#"+m_moduleName+tr("{border:1px solid rgb(%1,%2,%3);background-color:transparent;}")
//                          .arg(DYColor.red()).arg(DYColor.green()).arg(DYColor.blue()));
    m_moduleName=moduleName;
}

void PanelWidgetBase::setText(const QString &text)
{
    m_text=text;
}

void PanelWidgetBase::setEnterBorderWidth(int enterBorderWidth)
{
    m_enterBorderWidth = enterBorderWidth;
    setFrameWidth(enterBorderWidth);
}

void PanelWidgetBase::setLeaveBorderWidth(int leaveBorderWidth)
{
    m_leaveBorderWidth = leaveBorderWidth;
    setFrameWidth(leaveBorderWidth);
}

void PanelWidgetBase::regisetPanelFuc(const QString &fucName,const QString & para)
{
    // 拆分para, para格式: "组件名-信号名"
    QStringList paraList = para.split('-');
    if (paraList.size() != 2)
    {
        qWarning() << "Invalid para format. Expected format: '组件名-信号名'";
        return;
    }

    QString componentName = paraList.at(0);
    QString signalName = paraList.at(1);

    // 若组件名信号名同当前组件匹配，则设定回调函数标志位
    if (componentName == m_moduleName && signalName == m_sig.m_sigName)
    {
        isRegisterFuc = true;
        SapyfuncName = fucName;
    }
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
    setModuleType(ItemType(attri->getAttriValue("itemType").toInt()),signalType(attri->getAttriValue("signalType").toInt()),
                  component(attri->getAttriValue("comType").toInt()));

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
    attri->setAttribute("positionX",pos().x());
    attri->setAttribute("positionY",pos().y());
    attri->setAttribute("width",width());
    attri->setAttribute("height",height());
    attri->setName(m_moduleName);
    attri->setAttribute("text",m_text);
    attri->setAttribute("textColor",m_textColor.rgb());
    attri->setAttribute("itemType",(int)m_ItemType);
    attri->setAttribute("signalType",(int)m_signalType);
    attri->setAttribute("comType",(int)m_type);
    //信号参数
    attri->setAttribute("bindSignal",m_sig.m_sigName);
    attri->setAttribute("chnName",m_sig.m_vname);
    attri->setAttribute("signalID",m_sig.m_msgId);
    //存储groupbox
    if(!m_groupBox.isEmpty())
    {
        attri->setAttribute("groupName",m_groupBox.keys().first());
        attri->setAttribute("groupChnName",m_groupBox.first().first().m_vname);
        attri->setAttribute("groupID",m_groupBox.first().first().m_msgId);
    }
}

void PanelWidgetBase::recvSignalValue(const SigValueInfo &signal)
{
    SigValueInfo modifiableSignal = signal;

    //对python注册函数的判断

    if(isRegisterFuc && SapyfuncName != "")
    {
        BsCore &bscore = AppSingleton<BsCore>::instance();
        BsSignalInfo msg1;
        msg1.m_sigInfo = signal;
        auto res = bscore.container()->callByModuleName(m_sig.m_vname, SapyfuncName,  QVariantList() << QVariant::fromValue(&msg1));
        bool ok;
        double ResValue = res.toDouble(&ok);
        if(ok)
        {
            modifiableSignal.rawValue = ResValue;
        }
    }

    setvalue(modifiableSignal);
}

void PanelWidgetBase::openPanelSiganelSelect()
{
    if(isRegisterFuc && SapyfuncName != "")
    {
        ButtonNames btnNames;
        btnNames<<qMakePair(tr("Continue"),ButtonValue::Yes)<<qMakePair(tr("Cancel"),ButtonValue::Cacel);
        auto ret = AppMessageBox::question(this,
                                           tr("Quit"),
                                           tr("Re selecting the signal will cause the registered callback function to become invalid. Do you want to continue?"),
                                           btnNames);
        if(ret == ButtonValue::Yes)
        {
            //重新选择信号后，清空注册的回调函数
            isRegisterFuc = false;
            SapyfuncName = "";
        }
        else if(ret == ButtonValue::Cacel)
        {
            return;
        }
    }

    DbDisplayDialog::ChannelFlag flag;
    flag = DbDisplayDialog::kCanFlag;
    auto flagSave=AppSingleton<PanelSiganalDisplayDialog>::instance().windowFlags();
    AppSingleton<PanelSiganalDisplayDialog>::instance().setWindowFlags(AppSingleton<PanelSiganalDisplayDialog>::instance().windowFlags()|Qt::WindowStaysOnTopHint);
    AppSingleton<PanelSiganalDisplayDialog>::instance().showEsPanelSiganelDisDialog(m_signalType);
    if(m_signalType != signalType::signalGroup)
    {
        if(!m_sig.m_sigName.isEmpty() && m_type == component::SendData)
        {
            emit deleSigHasBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
        }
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
        if(!m_groupBox.isEmpty())
        {
            emit deleSigHasBand(m_groupBox.constBegin().value().first().m_vname,m_groupBox.constBegin().value().first().m_msgId,m_groupBox.keys().first());
        }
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

void PanelWidgetBase::setFrameWidth(int width)
{
    QFrame::setStyleSheet("#"+m_moduleName+tr("{border:%1px ").arg(width)+tr(" solid ")+color2rgb(DYColor,"rgb")+";background-color:transparent;}");
    setTextColor(m_textColor);
    update();
}


void PanelWidgetBase::mouseMoveEvent(QMouseEvent *event)
{

    //计算当前鼠标位置是否在某个区域内,自动更新鼠标形状
    /*if (rectRight.contains(pos))
    {
        sabug<<"rectRight"<<cursor();
        if(cursor()!=Qt::SizeHorCursor)
        {
            setCursor(Qt::SizeHorCursor);
            update();
        }
    }
    else if (rectBottom.contains(pos))
    {
        sabug<<"rectBottom"<<cursor();
        if(cursor()!=Qt::SizeVerCursor)
        {
            setCursor(Qt::SizeVerCursor);
            update();
        }
    }
    else if (rectRightBottom.contains(pos))
    {
        sabug<<"rectRightBottom"<<cursor();
        if(cursor()!=Qt::SizeFDiagCursor)
        {
            setCursor(Qt::SizeFDiagCursor);
        }
    }
    else
    {
        sabug<<"other"<<cursor();
        if(cursor()!=Qt::ArrowCursor)
        {
            setCursor(Qt::ArrowCursor);
        }
    }
    */

    //    if (rectRight.contains(pos))
    //    {
    //        sabug;
    //        if(m_isArrow)
    //        {
    //            auto cur=cursor();
    //            cur.setShape(Qt::SizeHorCursor);
    //            setCursor(cur);
    //            update();
    //            m_isArrow=false;
    //            //this->setCursor(Qt::SizeHorCursor);
    //        }
    //    }
    //    else if (rectBottom.contains(pos))
    //    {
    //        sabug;
    //        if(m_isArrow)
    //        {
    //            auto cur=cursor();
    //            cur.setShape(Qt::SizeVerCursor);
    //            setCursor(cur);
    //            update();
    //            m_isArrow=false;
    //            //this->setCursor(Qt::SizeVerCursor);
    //        }
    //    }
    //    else if (rectRightBottom.contains(pos))
    //    {
    //        sabug;
    //        if(m_isArrow)
    //        {
    //            auto cur=cursor();
    //            cur.setShape(Qt::SizeFDiagCursor);
    //            setCursor(cur);
    //            update();
    //            m_isArrow=false;
    //        }
    //    }
    //    else
    //    {
    //        sabug;
    //        if(!m_isArrow)
    //        {
    //            m_isArrow=true;
    //            auto cur=cursor();
    //            cur.setShape(Qt::ArrowCursor);
    //            setCursor(cur);
    //            update();
    //        }
    //    }
    //拉伸
    if(!m_isFilterInstalled)
    {
        customInstallFilter(true);
        m_isFilterInstalled=true;
    }
    if(m_isRunningMode)//编辑模式
        return;
    QPoint pos = event->pos();
    if(lastPos==QPoint(0,0)||pos==QPoint(0,0))//偶发异常跳变会引起崩溃，过滤掉
    {
        return;
    }
    int dx = pos.x() - lastPos.x();
    int dy = pos.y() - lastPos.y();

    if (pressedRightBottom)
    {
        int resizeW = rectW + dx;
        int resizeH = rectH + dy;
        this->setGeometry(this->x(), this->y(), resizeW, resizeH);
    }
    else if (pressedRight)
    {
        this->setGeometry(rectX, rectY, rectW + dx, rectH);
    }
    else if (pressedBottom)
    {
        this->setGeometry(rectX, rectY, rectW, rectH + dy);
    }
    else if(m_isMousePress)
    {
        move(mapToParent(pos)-lastPos);
    }
    parentWidget()->repaint();
    QFrame::mouseMoveEvent(event);
}

void PanelWidgetBase::mousePressEvent(QMouseEvent *event)
{
    if(m_isRunningMode)
        return;
    raise();//被点击的部件在在上层
    if (event->button() == Qt::LeftButton)
    {
        //记住当前控件坐标和宽高以及鼠标按下的坐标
        rectX = this->x();
        rectY = this->y();
        rectW = this->width();
        rectH = this->height();
        lastPos = event->pos();

        //判断按下的手柄的区域位置
        if(rectRightBottom.contains(lastPos))
        {
            pressedRightBottom = true;
        }
        else if (rectRight.contains(lastPos))
        {
            pressedRight = true;
        }
        else if (rectBottom.contains(lastPos))
        {
            pressedBottom = true;
        }
        else
        {
            m_isMousePress = true;
        }
    }
    if(event->button()==Qt::RightButton&&(!m_hasMenu))
    {
        QMenu menu;
        m_hasMenu=true;
        menu.addAction(tr("Configure"),[&]()
        {
            auto editor=new PanelPropertyEditorDialog(this);
            connect(editor,&PanelPropertyEditorDialog::closed,[&]()
            {
                m_hasMenu=false;
            });
            editor->setWindowIcon(QIcon(":/resource/mainwindow/bs_setting.png"));
            connect(editor, &PanelPropertyEditorDialog::openPanelSiganelSelect,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::openPanelSiganelSelect);
            connect(editor, &PanelPropertyEditorDialog::refresh,
                               static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::refreshEdit); //快捷刷新属性编辑框（jyq）
            addPropToEditor(editor);
            editor->move(QCursor::pos());
            editor->resize(300,600);
            editor->show();
        });
        menu.addAction(tr("Delete"),[&]()
        {
            emit sigRemoveItem(this);
            this->deleteLater();
        });
        if(menu.exec(QCursor::pos())==nullptr)
        {
            m_hasMenu=false;
        }
    }
    return QFrame::mousePressEvent(event);//不能写
}

void PanelWidgetBase::mouseReleaseEvent(QMouseEvent *event)
{
    if(m_ItemType==ItemType::Picture)
    {
        lower();//picture在底层
    }
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = false;
        pressedRightBottom = false;
        pressedBottom = false;
        pressedRight = false;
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
    editor->editInt(tr("Enter Border Width"),m_enterBorderWidth,1,0,10);
    editor->editInt(tr("Leave Border Width"),m_leaveBorderWidth,1,0,10);
    editor->editStr(tr("Text"),m_text);
    editor->editColor(tr("Text Color"),m_textColor);

    //signal
    if(m_sig.type != signalType::signalGroup)
    {
        sabug<<"m_ItemType:"<<(int)m_ItemType;
        if(m_ItemType!= ItemType::TextEditor&&m_ItemType!= ItemType::StaticText&&m_ItemType!= ItemType::Picture)
        {
            editor->insertSplitLine(tr("Signal Setting"));
            editor->editStrByChoose(tr("Signal"),m_sig.m_sigName,true,false);
        }
//        editor->insertSplitLine(tr("Signal Setting"));
//        editor->editStrByChoose(tr("Signal"),m_sig.m_sigName,true,false);
        if(!m_sig.m_sigName.isEmpty())
        {
            editor->editStr(tr("Channel"),m_sig.m_vname,true);
            if(m_sig.type == signalType::signalDiscrete&&(!m_sig.m_valueList.isEmpty()))
            {
                editor->showStrList(tr("Value List"),m_sig.m_valueList.at(0),m_sig.m_valueList);
            }
            if(m_sig.type == signalType::signalContinuous)
            {
                editor->editStr(tr("Unit"),m_sig.m_unit,true);
                editor->editStr(tr("Minimum"),QString::number(m_sig.m_minPhyValue,'f',6),true);
                editor->editStr(tr("Maximum"),QString::number(m_sig.m_maxPhyValue,'f',6),true);
            }
            editor->editStr(tr("Default"),QString::number(m_sig.defaultValue,'f',6),true);
        }
    }else  //signal group
    {
        editor->insertSplitLine(tr("Signal Group Setting"));
        QString signalGroupName = m_groupBox.isEmpty() ? "" : m_groupBox.keys().first();
        editor->editStrByChoose(tr("Signal Group"),signalGroupName,true,false);
    }
}



