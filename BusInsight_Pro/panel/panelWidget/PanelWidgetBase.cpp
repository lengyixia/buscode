#include"PanelWidgetBase.h"
#include"lasaLog.h"

#include"panelsiganaldisplaydialog.h"
#include"xmodule.h"
#include "PanelView.h"
#include<QDebug>
#include<QMouseEvent>
#include<QMenu>
#include<QGraphicsScene>
#include<QScreen>
#include<QApplication>
#include<QDesktopWidget>
#include<QtMath>


PanelWidgetBase::PanelWidgetBase( QWidget *parent)
    :QFrame(parent)
{
    this->p_BelongPanelView = dynamic_cast<PanelView*>(parent);
    setMouseTracking(true);
    /// @date: 2024.09.03 change by mahg
    /// @brief:此处要加上this指针，不然槽函数没绑定到对象上，如果时间到了之前对象被销毁，
    /// 会在函数中使用悬挂指针，打开项目时有可能会导致崩溃
//    QTimer::singleShot(1,[&](){setFrameWidth(m_leaveBorderWidth);});
//    改为
    QTimer::singleShot(1,this,[&](){setFrameWidth(m_leaveBorderWidth);});
    //------------------------------------------------
    setContextMenuPolicy(Qt::DefaultContextMenu);
    resize(size());//手动启动resizeEvent
    //    auto font=this->font();
    //    font.setPixelSize(40);
    //    this->setFont(font);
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

void PanelWidgetBase::contextMenuEvent(QContextMenuEvent *event)
{
    Q_UNUSED(event);
    if(m_isRunningMode)
        return;
    m_contextMenuPos=event->pos();
    QMenu menu;
    menu.addAction(QIcon(":/resource/mainwindow/bs_setting.png"),tr("Configure"),[&]()
    {
        if(m_editor==nullptr)
        {
            m_editor=new PanelPropertyEditorDialog(this);
            m_editor->setWindowIcon(QIcon(":/resource/mainwindow/bs_setting.png"));
            connect(m_editor, &PanelPropertyEditorDialog::openPanelSiganelSelect,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::openPanelSiganelSelect);
            connect(m_editor, &PanelPropertyEditorDialog::refresh,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::refreshEdit); //快捷刷新属性编辑框（jyq）
            connect(m_editor, &PanelPropertyEditorDialog::colorChanged,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::colorChanged); //快捷刷新属性编辑框（jyq）
        }

        addPropToEditor(m_editor);
        resizeEditor(m_editor);
        m_editor->show();
        m_editor->activateWindow();
    });
    menu.addAction(QIcon(":/resource/mainwindow/tb_clear.png"),tr("Delete"),[&]()
    {
        ButtonNames btnNames;
        btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);
        auto ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will delete the selected module. Please operate with caution."),btnNames);
        if(ret == ButtonValue::Yes){
            emit sigRemoveItem(this);
            this->deleteLater();
        }
    });
    /// @date: 2024.07.25 change by mahg
    /// @brief:mahg添加多个组件重叠时选择组件
    // PanelView* view=qobject_cast<PanelView*>(parent());
    QPoint globalPoint = QCursor::pos();
    auto list=this->p_BelongPanelView->getModuleUnderCursor(globalPoint);
    if(!list.isEmpty())
        menu.addSeparator();
    int maxZValue{m_zValue};
    int minZValue{0};
    for(auto &moduleItem:this->p_BelongPanelView->getAllModule())
    {
        auto curItemZValue{moduleItem->zValue()};
        if(curItemZValue>maxZValue)
        {
            maxZValue=curItemZValue;
        }
        if(curItemZValue<minZValue)
        {
            minZValue=curItemZValue;
        }
    }

    for(auto item:list)
    {
        if(item->zValue()>maxZValue)
        {
            maxZValue=item->zValue();
        }
        QString actionText=tr("Put %1 To Front").arg(item->objectName());
        menu.addAction(actionText,[=]()
        {
            item->raise();
            item->setZValue(maxZValue+1);
        });

    }

    for(auto item:list)
    {
        if(item->zValue()<maxZValue)
        {
            maxZValue=item->zValue();
        }
        QString actionText=tr("Put %1 To Back").arg(item->objectName());
        menu.addAction(actionText,[=]()
        {
            item->lower();
            item->setZValue(minZValue-1);
        });
    }
    //=========================
    menu.exec(globalPoint);
}

void PanelWidgetBase::hideEvent(QHideEvent *event)
{
    if(m_editor!=nullptr)
    {
        m_editor->close();
    }
    return QFrame::hideEvent(event);
}

bool PanelWidgetBase::event(QEvent *event)
{
    if(event->type()==QEvent::WindowActivate)
    {
        if(m_editor!=nullptr)
        {
            if(!m_editor->isActiveWindow())
            {
                m_editor->activateWindow();
            }
        }
    }
    return QFrame::event(event);
}

void PanelWidgetBase::getAllOverlappingControls(QList<PanelWidgetBase *>& overlappingControls)
{
    QPoint globalPoint = QCursor::pos();
    overlappingControls = this->p_BelongPanelView->getModuleUnderCursor(globalPoint);
}

void PanelWidgetBase::addGridContain(PanelWidgetBase *panelControl)
{
    // 首先判断该控件是否已经被添加到GroupBox当中
    for(auto controlList : this->m_GridContains)
    {
        if(controlList.contains(panelControl))
        {
            refreshGridLayout();
            return;
        }
    }

    for(int i = 0; i < this->m_FrontFreeSpace.size(); i++)
    {
        if(this->m_FrontFreeSpace[i] >= panelControl->m_OccupiedColumn)
        {
            this->m_GridContains[i].append(panelControl);
            this->m_FrontFreeSpace.replace(i, this->m_FrontFreeSpace[i] - panelControl->m_OccupiedColumn);
            panelControl->setBelongingGb(this);
            refreshGridLayout();
            return;
        }
    }

    this->m_FrontFreeSpace.append(this->m_MaxColumn - panelControl->m_OccupiedColumn);
    QList<PanelWidgetBase*> panelList;
    panelList.append(panelControl);
    this->m_GridContains.append(panelList);
    panelControl->setBelongingGb(this);
    refreshGridLayout();


//    for(int i = 0; i < this->m_FrontFreeSpace; i++)
//    bool isHasControl = false;
//    for(int i = 0; i < this->m_GridContains.size(); i++)
//    {
//        if(this->m_GridContains[i].contains(panelControl))
//        {
//            isHasControl = true;
//        }
//    }
//    bool flag = false;
//    if(!isHasControl)
//    {
//        for(int i = 0; i < this->m_FrontFreeSpace.size() - 1; i++)
//        {
//            if(this->m_FrontFreeSpace[i] >= panelControl->m_OccupiedColumn)
//            {
//                // 如果前面有空余位置可以容纳该控件，优先放在前面
//                this->m_GridContains[i].append(panelControl);
//                panelControl->setBelongingGb(this);
//                this->p_BelongPanelView->removeSpecifiedControl(panelControl);
//                int remainingSize = this->m_FrontFreeSpace[i] - panelControl->m_OccupiedColumn;
//                this->m_FrontFreeSpace.replace(i, remainingSize);
//                flag = true;
//            }
//        }
//        if(!flag)
//        {
//            // 如果前面没有空余位置，则按照当前控件的行和列进行放置
//            if(this->m_CurrentColumn == 0)
//            {
//                QList<PanelWidgetBase*> panelList;
//                panelList.append(panelControl);
//                this->m_GridContains.append(panelList);
//                panelControl->setBelongingGb(this);
//                this->p_BelongPanelView->removeSpecifiedControl(panelControl);
//                this->m_FrontFreeSpace.append(this->m_MaxColumn - panelControl->m_OccupiedColumn);
//            }
//            else
//            {
//                int total = 0;
//                for(int column = 0; column < this->m_GridContains[this->m_CurrentRow].size(); column++)
//                {
//                    total += this->m_GridContains[this->m_CurrentRow][column]->m_OccupiedColumn;
//                }
//                // 新添加的控件当前行不足以容纳
//                if(total + panelControl->m_OccupiedColumn > this->m_MaxColumn)
//                {
//                    this->m_CurrentRow++;
//                    this->m_CurrentColumn = 0;
//                    QList<PanelWidgetBase*> panelList;
//                    this->m_GridContains.append(panelList);
//                    this->m_FrontFreeSpace.append(this->m_MaxColumn - panelControl->m_OccupiedColumn);
//                }
//                else
//                {
//                    this->m_FrontFreeSpace.replace(this->m_CurrentRow, this->m_MaxColumn - total - panelControl->m_OccupiedColumn);
//                }
//                this->m_GridContains[m_CurrentRow].append(panelControl);
//                panelControl->setBelongingGb(this);
//                this->p_BelongPanelView->removeSpecifiedControl(panelControl);
//            }
//        }

//    }
//    refreshGridLayout();
//    if(flag)
//    {
//        return;
//    }
//    this->m_CurrentColumn++;
//    if(this->m_FrontFreeSpace[this->m_CurrentRow] == 0)
//    {
//        this->m_CurrentRow++;
//        this->m_CurrentColumn = 0;
//    }
}

void PanelWidgetBase::refreshGridContain(PanelWidgetBase *panelControl)
{
    // 找到控件位于哪一列
    int index = 0;
    for(; index < this->m_GridContains.size(); index++)
    {
        if(this->m_GridContains[index].contains(panelControl))
            break;
    }
    int total = 0;
    for(int i = 0; i < this->m_GridContains[index].size(); i++)
    {
        total += this->m_GridContains[index][i]->m_OccupiedColumn;
    }
    if(total > this->m_MaxColumn)
    {
        QMessageBox::warning(this,tr("Warning"),QString("Insufficient Column Space![Column Number: %1]").arg(index + 1));
        return;
    }
    else
    {
        this->m_FrontFreeSpace.replace(index, this->m_MaxColumn - total);
        if(m_CurrentRow == index && (this->m_MaxColumn - total) == 0)
        {
            m_CurrentRow ++;
            m_CurrentColumn = 0;
        }
    }
    refreshGridLayout();

}

void PanelWidgetBase::deleteGridContain(PanelWidgetBase *panelControl)
{
    bool isInGrid = false;
    // 找到控件位于GroupBox哪一行
    int index = 0;
    for(; index < this->m_GridContains.size(); index++)
    {
        if(this->m_GridContains[index].contains(panelControl))
        {
            isInGrid = true;
            break;
        }
    }
    if(!isInGrid)
    {
        return;
    }
    // 删除后当前行没有控件，就从当前行开始直至最后重新排列
    if(this->m_GridContains[index].size() == 1)
    {
        this->m_GridContains.removeAt(index);
        this->m_FrontFreeSpace.removeAt(index);
        if(m_CurrentRow == 0)
        {
            m_CurrentColumn = 0;
        }
        else
        {
            this->m_CurrentRow--;
        }
    }
    else
    {
        int total = 0;
        int tColumn = 0;
        for(int column = 0; column < this->m_GridContains[index].size(); column++)
        {
            if(this->m_GridContains[index][column] != panelControl)
            {
                total += this->m_GridContains[index][column]->m_OccupiedColumn;
                tColumn++;
            }
        }
        if(this->m_CurrentColumn == 0)
        {
            this->m_CurrentRow--;
        }
        if(index == this->m_CurrentRow)
        {
            this->m_CurrentColumn = this->m_GridContains[index].size();
        }
        this->m_GridContains[index].removeOne(panelControl);
        this->m_FrontFreeSpace.replace(index, this->m_MaxColumn - total);
        this->m_CurrentColumn = tColumn;
    }

    refreshGridLayout();
}

void PanelWidgetBase::destroyGridItems()
{
    auto tmpList = this->m_GridContains;
    for(int i = 0; i < tmpList.size(); i++)
    {
        for(int j = 0; j < tmpList[i].size(); j++)
        {
            emit sigRemoveItem(tmpList[i][j]);
        }
    }
}

int PanelWidgetBase::refreshFrontFreeSpace()
{
    qDebug() << "m_MaxControlColumn" << m_MaxControlColumn;
    if(m_MaxControlColumn > m_MaxColumn)
    {
        QMessageBox::information(this, tr("Warning"), tr("The maximum width of the control within the layout is greater than the maximum width that the layout can accommodate."));
        return -1;
    }
    auto tmplist = m_GridContains;
    m_GridContains.clear();
    m_FrontFreeSpace.clear();
    this->m_CurrentRow = 0;
    this->m_CurrentColumn = 0;
    clearGridLayout();
    for(int i = 0; i < tmplist.size(); i++)
    {
        for(int j = 0; j < tmplist[i].size(); j++)
        {
            addGridContain(tmplist[i][j]);
        }
    }
    return 0;
}

void PanelWidgetBase::clearGridLayout()
{
    QLayoutItem *child;
    while ((child = this->p_CenterWidgetLayout->takeAt(0))!= nullptr) {
        // 从布局中移除并删除布局项关联的控件
        this->p_CenterWidgetLayout->removeItem(child);
    }
}

PanelWidgetBase *PanelWidgetBase::getBelongingGb()
{
    PanelWidgetBase* tmpPanelWidgetBase = this->p_BelongingGb;
    this->p_BelongingGb = nullptr;
    return tmpPanelWidgetBase;
}

void PanelWidgetBase::setBelongingGb(PanelWidgetBase *belongingGb)
{
    this->p_BelongingGb = belongingGb;
}


void PanelWidgetBase::setModuleName(const QString &moduleName)
{
    setObjectName(moduleName);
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

void PanelWidgetBase::setOccupiedColumn(int occCol)
{
    this->m_OccupiedColumn = occCol;
    if(this->p_BelongingGb != nullptr)
    {
        this->p_BelongingGb->refreshGridContain(this);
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
    setText(attri->getAttriValue("text").toString());
    setEnterBorderWidth(attri->getAttriValue("enterBorderWidth").toInt());
    setLeaveBorderWidth(attri->getAttriValue("leaveBorderWidth").toInt());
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
    attri->setAttribute("enterBorderWidth",m_enterBorderWidth);
    attri->setAttribute("leaveBorderWidth",m_leaveBorderWidth);
}

void PanelWidgetBase::recvSignalValue(const SigValueInfo &signal,const QString &signalName)
{
    SigValueInfo modifiableSignal = signal;
    if(!signalName.isEmpty())
    {
        m_mediaSignalName=signalName;
    }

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
            modifiableSignal.phyValue = ResValue;
        }
    }

    setvalue(modifiableSignal);
}

bool PanelWidgetBase::zValueLessThan(const PanelWidgetBase *left, const PanelWidgetBase *right)
{
    return left->zValue()<right->zValue();
}

void PanelWidgetBase::openPanelSiganelSelect()
{
    DbDisplayDialog::ChannelFlag flag;

    if(m_Msgtype == msgType::canMsg)
    {
        flag = DbDisplayDialog::kCanFlag;
    }else if(m_Msgtype == msgType::FlexMsg)
    {
        flag = DbDisplayDialog::kFxrFlag;
    }
    AppSingleton<PanelSiganalDisplayDialog>::instance().showEsPanelSiganelDisDialog(m_signalType);
    if(m_signalType != signalType::signalGroup)
    {
        if(!m_sig.m_sigName.isEmpty() && m_type == component::SendData)
        {
            emit deleSigHasBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
        }

        auto [ret,sig] = AppSingleton<PanelSiganalDisplayDialog>::instance().getAllSignalInfo(flag);
        if(!ret)
                return;
        m_sig=sig;
        if(m_ItemType== ItemType::MediaPlayer)
        {
            return;
        }
        if(!m_sig.m_sigName.isEmpty())
        {
            setText(m_sig.m_sigName);
            updateAppearanceBySignal(m_sig);
            addPropToEditor(m_editor);
            resizeEditor(m_editor);
            m_editor->activateWindow();
        }
    }
    else
    {
        qDebug()<<"831信号组:";
        if(!m_groupBox.isEmpty())
        {
            emit deleSigHasBand(m_groupBox.constBegin().value().first().m_vname,m_groupBox.constBegin().value().first().m_msgId,m_groupBox.keys().first());
        }
       auto [ret,group] = AppSingleton<PanelSiganalDisplayDialog>::instance().getSignalGroupInfo(flag);
       if(!ret)
             return;
       m_groupBox.swap(group);
        if(!m_groupBox.isEmpty())
        {
            setText(m_groupBox.keys().first());
            addPropToEditor((PanelPropertyEditorDialog *)sender());
        }
    }
}

void PanelWidgetBase::setFrameWidth(int width)
{
    if(m_isRunningMode)
    {
        width=0;
    }
    QString originalStyleSheet = QFrame::styleSheet();
    if(this->getItemType() == ItemType::ControlGroupBox)
    {
        QFrame::setStyleSheet(originalStyleSheet + QString("#")+m_moduleName+tr("{border:%1px ").arg(width)+tr(" solid ")+color2rgb(DYColor,"rgb")+";}");
    }
    else
    {
        QFrame::setStyleSheet(originalStyleSheet + QString("#")+m_moduleName+tr("{border:%1px ").arg(width)+tr(" solid ")+color2rgb(DYColor,"rgb")+";background-color:transparent;}");
    }
    setTextColor(m_textColor);
    update();
}

void PanelWidgetBase::resizeEditor(PanelPropertyEditorDialog *editor)
{
    if(editor->getTableRowCount()<20)
    {
        editor->resize(300,editor->getTableRowCount()*26+100);
    }
    else
    {
        editor->resize(300,20*26+100);
    }
    QPoint editorPos{mapToGlobal(QPoint(width(),height()))};
    editorPos.ry()=editorPos.y()-editor->height();
    if(editorPos.y()<0)
    {
        editorPos.setY(0);
    }
    int curScreenWidth{0};
    auto curScreen{QApplication::screenAt(QCursor::pos())};
    auto screenList{QApplication::screens()};
    for(auto const &screenItem:screenList)
    {
        curScreenWidth+=screenItem->availableSize().width();
        if(screenItem==curScreen)
        {
            break;
        }
    }
    if((editorPos.x()+editor->width())>curScreenWidth)
    {
        editorPos.setX(editorPos.x()-editor->width()-width());
    }

    editor->move(editorPos);
}

void PanelWidgetBase::refreshGridLayout()
{
    this->clearGridLayout();
    for(int row = 0; row < this->m_GridContains.size(); row++)
    {
        int currColumn = 0;
        m_MaxControlColumn = 0;
        for(int column = 0; column < this->m_GridContains[row].size(); column++)
        {
            if(this->m_GridContains[row][column]->m_OccupiedColumn > m_MaxControlColumn)
            {
                qDebug() << this->m_GridContains[row][column]->objectName() << this->m_GridContains[row][column]->m_OccupiedColumn;
                m_MaxControlColumn = this->m_GridContains[row][column]->m_OccupiedColumn;
            }
            this->p_CenterWidgetLayout->addWidget(this->m_GridContains[row][column], row, currColumn, 1, this->m_GridContains[row][column]->m_OccupiedColumn);
            this->p_CenterWidgetLayout->setColumnStretch(currColumn, this->m_GridContains[row][column]->m_OccupiedColumn);
            currColumn += this->m_GridContains[row][column]->m_OccupiedColumn;
            this->m_GridContains[row][column]->setMinimumHeight(70);
            if(row == this->m_GridContains.size() - 1)
            {
                QSpacerItem *verticalSpacer = new QSpacerItem(20, 70, QSizePolicy::Expanding, QSizePolicy::Expanding);
                this->p_CenterWidgetLayout->addItem(verticalSpacer, row + 1, currColumn);
            }


        }
        if(currColumn < this->m_MaxColumn)
        {
            for(int i = currColumn + 1; i <= this->m_MaxColumn; i++)
            {
                this->p_CenterWidgetLayout->addWidget(new QWidget(), row, i);
                this->p_CenterWidgetLayout->setColumnStretch(i, 1);
                if(row == this->m_GridContains.size() - 1)
                {
                    QSpacerItem *verticalSpacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding);
                    this->p_CenterWidgetLayout->addItem(verticalSpacer, row + 1, i);
                }
            }
        }

    }
    this->p_CenterWidgetLayout->update();
    this->p_CenterWidget->adjustSize();
}


void PanelWidgetBase::mouseMoveEvent(QMouseEvent *event)
{
    if(!m_isFilterInstalled)
    {
        customInstallFilter(true);
        m_isFilterInstalled=true;
    }
    if(m_isRunningMode)//编辑模式
        return;
    QPoint pos = event->pos();
    //计算当前鼠标位置是否在某个区域内,自动更新鼠标形状
    if (rectRight.contains(pos))
    {
        if(cursor()!=Qt::SizeHorCursor)
        {
            setCursor(Qt::SizeHorCursor);
            update();
        }
    }
    else if (rectBottom.contains(pos))
    {
        if(cursor()!=Qt::SizeVerCursor)
        {
            setCursor(Qt::SizeVerCursor);
            update();
        }
    }
    else if (rectRightBottom.contains(pos))
    {
        if(cursor()!=Qt::SizeFDiagCursor)
        {
            setCursor(Qt::SizeFDiagCursor);
        }
    }
    else
    {
        if(cursor()!=Qt::ArrowCursor)
        {
            setCursor(Qt::ArrowCursor);
        }
    }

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
        this->show();
        //防止按钮移出父窗口
        if(this->mapToParent(this->rect().topLeft()).x() <= 0){
            this->move(0, this->pos().y());
        }
        if(this->mapToParent(this->rect().bottomRight()).x() >= this->parentWidget()->rect().width()){
            this->move(this->parentWidget()->rect().width() - this->width(), this->pos().y());
        }
        if(this->mapToParent(this->rect().topLeft()).y() <= 0){
            this->move(this->pos().x(), 0);
        }
        if(this->mapToParent(this->rect().bottomRight()).y() >= this->parentWidget()->rect().height()){
            this->move(this->pos().x(), this->parentWidget()->rect().height() - this->height());
        }
    }


    parentWidget()->repaint();
    event->accept();
    QFrame::mouseMoveEvent(event);
}

void PanelWidgetBase::mousePressEvent(QMouseEvent *event)
{

    if(m_isRunningMode)
        return;
    //raise();//被点击的部件在在上层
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
            if(this->p_BelongingGb)
            {
                QPoint loc = this->p_BelongingGb->mapToParent(this->pos());
                this->p_BelongPanelView->addControlToPanelView(this);
                this->setParent(this->p_BelongPanelView);
                this->move(loc.x() + 10, loc.y() + 35);
                this->show();
            }
        }
    }

    //return QFrame::mousePressEvent(event);//不能写
}

void PanelWidgetBase::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = false;
        m_isMousePress = false;
        pressedRightBottom = false;
        pressedBottom = false;
        pressedRight = false;
        if(this->getItemType() != ItemType::ControlGroupBox)
        {
            QList<PanelWidgetBase*> overlappingControls;
            getAllOverlappingControls(overlappingControls);
            for(auto overlappingControl:overlappingControls)
            {
                // 如果光标附近有ControlGroupBox则默认执行插入ControlGroupBox动作
                if(overlappingControl->getItemType() == ItemType::ControlGroupBox)
                {

                    if(overlappingControl->p_CenterWidgetLayout != nullptr)
                    {
                        overlappingControl->addGridContain(this);
                    }
                    QFrame::mouseReleaseEvent(event);
                    return;
                }
            }
            // 如果光标附近没有ControlGroupBox则有两种可能，一种是控件一直都没有移入ControlGroupBox，一种是控件从ControlGroupBox移除
            PanelWidgetBase* parentWidget = this->getBelongingGb();
            // parentWidget不为空则证明其父组件也是一个PanelWidgetBase类型，且只能是ControlGroupBox
            if (parentWidget != nullptr)
            {
                parentWidget->deleteGridContain(this);
            }
        }
    }

    QFrame::mouseReleaseEvent(event);
}

void PanelWidgetBase::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    editor->setWindowTitle(m_text);
    editor->clearContent();
    //basic
    editor->insertSplitLine(tr("Basic Settings"));
    editor->editStr("ModuleName",tr("Module Name"),m_moduleName,true);
    editor->editInt("Width",tr("Width"),width(),10,20);
    editor->editInt("Height",tr("Height"),height(),10,20);
    editor->editInt("LeaveBorderWidth",tr("Default Border Width"),m_leaveBorderWidth,1,0,10);
    editor->editInt("EnterBorderWidth",tr("Hover Border Width"),m_enterBorderWidth,1,0,10);
    editor->editStr("Text",tr("Text"),m_text);
    editor->editColor("TextColor",tr("Text Color"),m_textColor);
    if(this->getItemType() != ItemType::ControlGroupBox)
    {
        editor->editInt("OccupiedColumn",tr("Occupied Column"),m_OccupiedColumn,1,1,10);
    }

    //signal
    if(m_signalType != signalType::signalGroup)
    {

        if(m_ItemType!= ItemType::TextEditor
                &&m_ItemType!= ItemType::Picture
                &&m_ItemType!= ItemType::MediaPlayer
                &&m_ItemType!= ItemType::Clock
                &&m_ItemType!= ItemType::ControlGroupBox)
        {
            editor->insertSplitLine(tr("Signal Setting"));
            editor->editStrByChoose("Signal",tr("Signal"),m_sig.m_sigName,true,false);
        }
        if(!m_sig.m_sigName.isEmpty())
        {
            editor->editStr("Channel",tr("Channel"),m_sig.m_vname,true);
            if(m_sig.type == signalType::signalDiscrete&&(!m_sig.m_valueList.isEmpty()))
            {
                editor->showStrList("ValueList",tr("Value List"),m_sig.m_valueList.at(0),m_sig.m_valueList);
                auto splitted{splitSignalValueList(m_sig.m_valueList)};
                sabug<<*splitted;
                editor->editStr("Default",tr("Default"),splitted->value(qRound(m_sig.defaultValue)),true);
            }
            if(m_sig.type == signalType::signalContinuous)
            {
                editor->editStr("Unit",tr("Unit"),m_sig.m_unit,true);
                editor->editStr("Minimum",tr("Minimum"),QString::number(m_sig.m_minPhyValue,'f',6),true);
                editor->editStr("Maximum",tr("Maximum"),QString::number(m_sig.m_maxPhyValue,'f',6),true);
                editor->editStr("Default",tr("Default"),QString::number(m_sig.defaultValue,'f',6),true);
            }

        }
    }else  //signal group
    {
        editor->insertSplitLine(tr("Signal Group Setting"));
        QString signalGroupName = m_groupBox.isEmpty() ? "" : m_groupBox.keys().first();
        editor->editStrByChoose("Signal Group",tr("Signal Group"),signalGroupName,true,false);
    }
}



