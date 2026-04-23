#include"PanelView.h"
#include"lasaLog.h"
#include"panelWidget/ProgressBar.h"
#include"panelWidget/ComboBox.h"
#include"panelWidget/Picture.h"
#include"panelWidget/lcd.h"
#include"ProgressBar.h"
#include"ComboBox.h"
#include"groupbox.h"
#include"Picture.h"
#include"panelWidget/thermometer.h"
#include"panelWidget/clock.h"
#include"panelWidget/checkbox.h"
#include"AnalogGauge.h"
#include"ledbutton.h"
#include"DisplayValue.h"
#include"PanelWidgetBase.h"
#include"GlobalDefine.h"
#include"periodicmsgreceiver.h"
#include"appmessagebox.h"
#include"Button.h"
#include"TextEditor.h"
#include"doublespinbox.h"
#include"TrackBar.h"
#include"projectobject.h"
#include"player.h"
#include"imageitem.h"
#include"radiobutton.h"
#include"lasaLog.h"
#include"controlgroupbox.h"
#include"canconfigurationwidget.h"
#include"canperiodicmessage.h"
#include"VerticalTrackBar.h"
#include"someipmanager.h"
#include"SysVar.h"
#include"PanelWindow.h"
#include"someiphelp.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"
#include<QKeyEvent>
#include<QMouseEvent>
#include<QGraphicsScene>
#include<QGraphicsItem>
#include<QPainter>
#include<QProgressBar>
#include<QDebug>
#include<QDragEnterEvent>
#include<QMimeData>
#include<QApplication>
#include<QDrag>

PanelView::PanelView(PanelWindow *pwindow,QWidget *parent):QWidget(parent),p_belongwindow(pwindow)
{
    setAcceptDrops(true);
    qRegisterMetaType<PanelNeedPara*>("PanelNeedPara*");
    //100ms刷新一次
    m_timer.setInterval(50);
    connect(&m_timer, &QTimer::timeout, this, &PanelView::processCachedData);

    //连接接收数据的信号
    connect(pMsgReciever,&PeriodicMsgReceiver::readyRead,this,&PanelView::onDataFrameReadyRead);

    //绑定bscore
    connect(&AppSingleton<BsCore>::instance(), &BsCore::regisetPanelFuc, this, &PanelView::regisetPanelFuc);  //注册bscore python脚本
    connect(&AppSingleton<BsCore>::instance(), &BsCore::deleRegisteredPanelFunc, this, &PanelView::deleRegisteredPanelFunc); //删除bscore 中的python脚本
    connect(&AppSingleton<BsCore>::instance(),&BsCore::eventTrigger,this,[this](BsCore::eventType type, const QVariant &para){
        if(type==BsCore::eventType::eFrame)
        {
            PanelNeedPara *panelPara=para.value<PanelNeedPara*>();
            if(!panelPara)
                return;
            for(auto &module:m_moduleList)
            {
                // 只有发送控件需要刷新
                if(module->getComType()==component::SendData)
                {
                    auto &sigInfo=module->getSigInfo();
                    if(sigInfo.m_vname==panelPara->chnName&&sigInfo.m_sigName==panelPara->sigName&&sigInfo.m_msgId==panelPara->msgId)
                    {
                        module->setInputValue(panelPara->rawvalue);
                    }
                }
            }
        }
        else if(type==BsCore::eventType::eSysVar)
        {
            auto sysVar=para.value<SysVar*>();
            if(!sysVar)
                return;
            for(auto &module:m_moduleList)
            {
                // 只有发送控件需要刷新
                if(module!=sysVar->getBelongControl()&&module->getComType()==component::SendData)
                {
                     if(sysVar==module->getSysVar())
                     {
                         QVariant value=sysVar->value();
                         switch (value.type())
                         {
                         case QVariant::Type::Bool:
                         {
                             module->setInputValue(value.toBool());
                             break;
                         }
                         case QVariant::Type::Int:
                         {
                             module->setInputValue(value.toInt());
                             break;
                         }
                         case QVariant::Type::UInt:
                         {
                             module->setInputValue(value.toUInt());
                             break;
                         }
                         case QVariant::Type::LongLong:
                         {
                             module->setInputValue(value.toLongLong());
                             break;
                         }
                         case QVariant::Type::ULongLong:
                         {
                             module->setInputValue(value.toULongLong());
                             break;
                         }
                         case QVariant::Type::Double:
                         {
                             module->setInputValue(value.toDouble());
                             break;
                         }
                         default:
                             break;
                         }
                     }
                }
            }
        }
        else if(type==BsCore::eventType::ePanelInputControl)
        {
            PanelNeedPara *panelPara=para.value<PanelNeedPara*>();
            if(!panelPara||!panelPara->pPanelControl)
                return;
            for(auto &module:m_moduleList)
            {
                if(panelPara->pPanelControl->getItemType()==ItemType::RadioButton&&module->getItemType()==ItemType::RadioButton)
                    continue;
                if(module!=panelPara->pPanelControl)
                {
                    if(panelPara->chnName=="Eth")
                    {
                        if(panelPara->sigName==module->getSigInfo().m_itemInfo)
                            module->refreshSomeIpData();
                    }
                    else
                    {
                        if(panelPara->chnName==module->getSigInfo().m_vname
                                &&panelPara->sigName==module->getSigInfo().m_sigName
                                &&panelPara->msgId==module->getSigInfo().m_msgId)
                        {
                            module->setInputValue(panelPara->rawvalue);
                        }
                    }
                }
            }
        }
    });
    connect(SomeIpManager::Instance(),&SomeIpManager::sigRecvFieldValue,this,&PanelView::onRecvFieldValue);
    QTimer::singleShot(5,this,[&](){
        m_tabWidget->setGeometry(this->geometry());
        m_tabWidget->hide();
    });
    connect(SomeIpManager::Instance(), &SomeIpManager::sigUpDateFieldData, this, [=](ServiceId serviceId,MethodId method,const QString& fieldName,int status){
        for(auto &module:m_moduleList)
        {
            auto sigInfo{module->getSigInfo()};
            if (sigInfo.m_serviceId == serviceId && sigInfo.m_fieldName == fieldName)
            {
                module->refreshSomeIpData();
            }
        }
    });
    dragRect = QRect(0, 0, 0, 0);

    initShortCut();
}

PanelView::~PanelView()
{
    m_configWidget->panelDisbale();
    m_FlexconfigWidget->panelDisbale();
    m_someipConfigWidget->disableAll();
}

PanelWidgetBase *PanelView::addModuleToScene(const int &moduleType)
{
    switch (moduleType)
    {
    case (int)ItemType::ProgressBar:
    {
        auto item=new ProgressBar(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::ControlGroupBox:
    {
        auto item=new ControlGroupBox(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::ComboBox:
    {
        auto item=new ComboBox(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::LED:
    {
        auto item=new LEDButton(this);
        item->show();
        m_lastNewItem =item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::GroupBox:
    {
        auto item=new GroupBox(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::Picture:
    {
        auto item=new Picture(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::ImageItem:
    {
        auto item=new ImageItem(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::Thermometer:
    {
        auto item=new Thermometer(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::LCD:
    {
        auto item=new Lcd(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::AnalogGauge:
    {
        auto item=new AnalogGauge(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::DisplayValue:
    {
        auto item=new DisplayValue(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::Clock:
    {
        auto item=new Clock(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        connect(item,&PanelWidgetBase::StartSendData,this, &PanelView::StartSendData);
        initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::CheckBox:
    {
        auto item=new CheckBox(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::Button:
    {
        auto item=new Button(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::RadioButton:
    {
        auto item=new RadioButton(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::TextEditor:
    {
        auto item=new TextEditor(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::SpinBox:
    {
        auto item=new DoubleSpinBox(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::TrackBar:
    {
        auto item=new TrackBar(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::VerticalTrackBar:
    {
        auto item=new VerticalTrackBar(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::MediaPlayer:
    {
        auto item=new Player(this);
        item->show();
        m_lastNewItem = item;
        m_lastNewItem->move(QCursor::pos());
        initConnect(item);
        return item;
        break;
    }
    default:
    {
        return nullptr;
    }
    }

}

PanelWidgetBase *PanelView::addModuleToSceneExt(const int &moduleType)
{
    switch (moduleType)
    {
    case (int)ItemType::ProgressBar:
    {
        auto item=new ProgressBar(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::ControlGroupBox:
    {
        auto item=new ControlGroupBox(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::ComboBox:
    {
        auto item=new ComboBox(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::LED:
    {
        auto item=new LEDButton(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::GroupBox:
    {
        auto item=new GroupBox(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::Picture:
    {
        auto item=new Picture(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::ImageItem:
    {
        auto item=new ImageItem(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::Thermometer:
    {
        auto item=new Thermometer(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::LCD:
    {
        auto item=new Lcd(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::AnalogGauge:
    {
        auto item=new AnalogGauge(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::DisplayValue:
    {
        auto item=new DisplayValue(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::Clock:
    {
        auto item=new Clock(this);
        item->show();
        connect(item,&PanelWidgetBase::StartSendData,this, &PanelView::StartSendData);
        initConnect(item);
        return item;
        break;
    }

    case (int)ItemType::CheckBox:
    {
        auto item=new CheckBox(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::Button:
    {
        auto item=new Button(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::RadioButton:
    {
        auto item=new RadioButton(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::TextEditor:
    {
        auto item=new TextEditor(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::SpinBox:
    {
        auto item=new DoubleSpinBox(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::TrackBar:
    {
        auto item=new TrackBar(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::VerticalTrackBar:
    {
        auto item=new VerticalTrackBar(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    case (int)ItemType::MediaPlayer:
    {
        auto item=new Player(this);
        item->show();
        initConnect(item);
        return item;
        break;
    }
    default:
    {
        return nullptr;
    }
    }
}

void PanelView::processCachedData()
{
    // 遍历 m_moduleList
    for (PanelWidgetBase* item : std::as_const(m_moduleList))
    {
        //对mdiaplayer组件的特殊处理
        if(item->getItemType() == ItemType::MediaPlayer)
        {
            Player* mediaPlayer = dynamic_cast<Player*>(item);
            if(mediaPlayer)
            {
                const signalInfo &playSignal = mediaPlayer->getPlaySignal();
                const signalInfo &nextSignal = mediaPlayer->getNextSignal();
                const signalInfo &volumeSignal = mediaPlayer->getVolumeSignal();

                // 处理 playSignal
                if (!playSignal.m_sigName.isEmpty()) {
                    processSignal(playSignal, item);
                }

                // 处理 nextSignal
                if (!nextSignal.m_sigName.isEmpty()) {
                    processSignal(nextSignal, item);
                }

                // 处理 volumeSignal
                if (!volumeSignal.m_sigName.isEmpty()) {
                    processSignal(volumeSignal, item);
                }
            }
        }

        const signalInfo &sigInfo = item->getSigInfo();

        // 跳过信号名为空的项
        if (sigInfo.m_sigName.isEmpty()) continue;
        processSignal(sigInfo, item);
    }
}

void PanelView::onSomeIpSigSendBand(const QString &arxmlfilePath, const QString &interfaceName, const QString &instanceName)
{
    if (!m_someipSignal.contains(arxmlfilePath))
    {
        m_someipSignal.insert(arxmlfilePath, QMap<QString, QStringList>());
    }
    if (!m_someipSignal[arxmlfilePath].contains(interfaceName))
    {
        m_someipConfigWidget->addMessage(arxmlfilePath, instanceName.split('.').at(0));
    }
    m_someipSignal[arxmlfilePath][interfaceName].append(instanceName);
}

void PanelView::dragEnterEvent(QDragEnterEvent *event)
{
    if(m_isDragEnter==true)//二次进出
    {
        event->accept();
        return;
    }
    if (!event->mimeData()->hasText())
    {
        event->ignore();
        return;
    }
    auto dataList{event->mimeData()->text().split(';')};
    if(dataList.length()<2)
    {
        event->ignore();
        return;
    }

    auto moduleType=dataList[0].toInt();
    if (moduleType==0)
    {
        event->ignore();
        return;
    }
    m_isDragEnter=true;
    auto item=addModuleToScene(moduleType);
    if(item->getItemType() != ItemType::ControlGroupBox)
    {
        setModuleZValue(item);
    }
    m_lastNewItem->loadCustomComponentPara(dataList[1], "");
    setModuleZValue(item);
    if(item->getItemType()==ItemType::MediaPlayer)
    {
        QTimer::singleShot(50,[&](){lower();});//创建就是最上层
        QTimer::singleShot(100,[&](){raise();});//创建就是最上层
    }
    if(item && item->getItemType() != ItemType::ControlGroupBox)
    {
        item->installEventFilter(this);
        event->acceptProposedAction();
    }
    else
    {
        if (item->getGroupboxLayoutType() == 0)
        {
            auto controlBox = qobject_cast<ControlGroupBox*>(item);
            if (controlBox)
            {
                QList<PanelWidgetBase *> panelList;
                QList<QPoint> panelLoc;
                controlBox->getPanelList(panelList);
                controlBox->getPanelLoc(panelLoc);
                if (panelList.size() != panelLoc.size())
                {
                    return;
                }
                for (int i = 0; i < panelList.size(); i++)
                {
                    panelList[i]->move(panelLoc[i] + QPoint(item->pos().x(), item->pos().y()));
                }
            }
        }
    }
    event->accept();
}

void PanelView::dragLeaveEvent(QDragLeaveEvent *event)
{
    if(m_lastNewItem!=nullptr)
    {
        if (m_lastNewItem->getItemType() == ItemType::ControlGroupBox)
        {
            // 如果将拖入工作区的ControlBox控件重新拖入控件栏，先将其子节点析构，再将其析构
            auto groupbox = qobject_cast<ControlGroupBox*>(m_lastNewItem);
            if (groupbox)
            {
                QList<PanelWidgetBase*> controlList;
                groupbox->getPanelList(controlList);
                for(auto panel : controlList)
                {
                    emit panel->sigRemoveItem(panel);
                    panel->deleteLater();
                }
            }
        }
        emit m_lastNewItem->sigRemoveItem(m_lastNewItem);
        m_lastNewItem->deleteLater();
    }
    event->accept();
    m_isDragEnter=false;
    m_lastNewItem->decreaseModuleCount(1);
    // QDrag::cancel();
    QWidget::dragLeaveEvent(event);
}

void PanelView::dropEvent(QDropEvent *event)
{
    m_isDragEnter=false;
    clearAlignmentLine();
    event->acceptProposedAction();
    event->ignore();
    if(m_lastNewItem->getBelongingGb()!=nullptr)
    {
        QList<PanelWidgetBase*> childComponentList;
        auto controlBox{dynamic_cast<ControlGroupBox*>(m_lastNewItem->getBelongingGb())};
        controlBox->clearAlignmentLine();

    }

    bool locFlag = false;
    if(m_lastNewItem != nullptr)
    {
        for(auto& panel : this->m_moduleList)
        {
            // 便利区域内所有控件只有当前控件类型不是ControlBox并且区域内存在Controlbox，才调用Controlbox的addModule方法
            if(panel->getItemType() == ItemType::ControlGroupBox && m_lastNewItem->getItemType() != ItemType::ControlGroupBox)
            {
                if (panel->getGroupboxLayoutType() == 0)
                {
                    QRect mainRect = getControlWidgetRect(panel);
                    QRect rect = m_lastNewItem->geometry();
                    if(mainRect.contains(rect))
                    {
                        m_lastNewItem->setBelongingGb(panel);
                        panel->extendPanelList(m_lastNewItem);
                        locFlag = true;
                        break;
                    }
                }
                else
                {
                    QRect mainRect = getControlWidgetRect(panel);
                    QRect rect = m_lastNewItem->geometry();
                    if(mainRect.contains(rect))
                    {
                        auto controlBox = qobject_cast<ControlGroupBox*>(panel);
                        if (controlBox)
                        {
                            m_lastNewItem->setBelongingGb(panel);
                            controlBox->addModule(m_lastNewItem->mapToGlobal(QPoint(0,0)), m_lastNewItem);
                            locFlag = true;
                        }
                    }
                }
            }
        }
        if(!locFlag)
        {
            if(m_lastNewItem->getBelongingGb() != nullptr)
            {
                m_lastNewItem->getBelongingGb()->deletePanelList(m_lastNewItem);
            }
            m_lastNewItem->setBelongingGb(nullptr);
        }
    }

    QWidget::dropEvent(event);

}

void PanelView::dragMoveEvent(QDragMoveEvent *event)
{
    if (m_lastNewItem==nullptr)
    {
        return event->ignore();
    }
    m_lastNewItem->move(event->pos());
    event->acceptProposedAction();
    update();

    //移动在ControlGroupBox内的组件
    if(m_lastNewItem->getBelongingGb()!=nullptr)
    {
        QList<PanelWidgetBase*> childComponentList;
        auto controlBox{dynamic_cast<ControlGroupBox*>(m_lastNewItem->getBelongingGb())};
        controlBox->getPanelList(childComponentList);

        if(childComponentList.length()>1)
        {
            controlBox->clearAlignmentLine();
            for(auto module:childComponentList)
            {
                if(module==m_lastNewItem)
                {
                    continue;
                }
                //中间对齐
                auto x{module->x()+module->width()/2};
                auto y{module->y()+module->height()/2};
                auto newX{m_lastNewItem->x()+m_lastNewItem->width()/2};
                auto newY{m_lastNewItem->y()+m_lastNewItem->height()/2};
                if(qAbs(x-newX)<5)
                {
                    newX=x;
                    m_lastNewItem->move(newX-m_lastNewItem->width()/2,newY-m_lastNewItem->height()/2);
                    controlBox->addAlignmentLine(QPoint{x,y},QPoint{newX,newY});
                }
                if(qAbs(y-newY)<5)
                {
                    newY=y;
                    m_lastNewItem->move(newX-m_lastNewItem->width()/2,newY-m_lastNewItem->height()/2);
                    controlBox->addAlignmentLine(QPoint{x,y},QPoint{newX,newY});
                }

                //右对齐
                x=module->x()+module->width();
                y=module->y();
                newX=m_lastNewItem->x()+m_lastNewItem->width();
                newY=m_lastNewItem->y();
                if(qAbs(x-newX)<5)
                {
                    newX=x;
                    m_lastNewItem->move(newX-m_lastNewItem->width(),newY);
                    if(y>newY)
                    {
                        controlBox->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{newX,newY-15});
                    }
                    else if(y<newY)
                    {
                        controlBox->addAlignmentLine(QPoint{x,y-15},QPoint{newX,newY+m_lastNewItem->height()+15});
                    }
                    else if(y==newY)
                    {
                        int longesWidth=module->width()>m_lastNewItem->width()?module->width():m_lastNewItem->width();
                        int longesHeight=module->height()>m_lastNewItem->height()?module->height():m_lastNewItem->height();
                        controlBox->addAlignmentLine(QPoint{x,y-15},QPoint{x,y+longesHeight+15});
                        controlBox->addAlignmentLine(QPoint{x-longesWidth-15,y},QPoint{x+15,y});
                    }
                }
                //右下角对齐
                x=module->x()+module->width();
                y=module->y()+module->height();
                newX=m_lastNewItem->x()+m_lastNewItem->width();
                newY=m_lastNewItem->y()+m_lastNewItem->height();
                if(qAbs(y-newY)<5)
                {
                    newY=y;
                    m_lastNewItem->move(newX-m_lastNewItem->width(),newY-m_lastNewItem->height());
                    if(x>newX)
                    {
                        controlBox->addAlignmentLine(QPoint{x+15,y},QPoint{newX-15-m_lastNewItem->width(),newY});
                    }
                    else if(x<newX)
                    {
                        controlBox->addAlignmentLine(QPoint{x-15-module->width(),y},QPoint{newX+15,newY});
                    }
                    else if(y==newY)
                    {
                        controlBox->addAlignmentLine(QPoint{x,y-module->height()-15},QPoint{x,y+15});
                        controlBox->addAlignmentLine(QPoint{x+15,y},QPoint{x-module->width()-15,y});
                    }
                }

                //左上角对齐
                x=module->x();
                y=module->y();
                newX=m_lastNewItem->x();
                newY=m_lastNewItem->y();
                if(qAbs(x-m_lastNewItem->x())<6)
                {
                    newX=x;
                    m_lastNewItem->move(newX,newY);
                    if(y>newY)
                    {
                        controlBox->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{newX,newY-15});
                    }
                    else if(y<newY)
                    {
                        controlBox->addAlignmentLine(QPoint{x,y-15},QPoint{newX,newY+m_lastNewItem->height()+15});
                    }
                    else if(y==newY)
                    {
                        int longesWidth=module->width()>m_lastNewItem->width()?module->width():m_lastNewItem->width();
                        int longesHeight=module->height()>m_lastNewItem->height()?module->height():m_lastNewItem->height();
                        controlBox->addAlignmentLine(QPoint{x,y+longesHeight+15},QPoint{x,y-15});
                        controlBox->addAlignmentLine(QPoint{x-15,y},QPoint{x+longesWidth+15,y});
                    }
                }
                if(qAbs(y-m_lastNewItem->y())<6)
                {
                    newY=y;
                    m_lastNewItem->move(newX,newY);
                    if(x>newX)
                    {
                        controlBox->addAlignmentLine(QPoint{x+module->width()+15,y},QPoint{newX-15,newY});
                    }
                    else if(x<newX)
                    {
                        controlBox->addAlignmentLine(QPoint{x-15,y},QPoint{newX+m_lastNewItem->width()+15,newY});
                    }
                    else if(y==newY)
                    {
                        controlBox->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{x,y-15});
                        controlBox->addAlignmentLine(QPoint{x-15,y},QPoint{x+module->width()+15,y});
                    }
                }
            }
        }

    }
    else
    {
        auto allModules{this->getAllModule()};
        if(allModules.length()>1)
        {
            this->clearAlignmentLine();
            for(auto module:allModules)
            {
                if(module==m_lastNewItem)
                {
                    continue;
                }

                //中间对齐
                auto x{module->x()+module->width()/2};
                auto y{module->y()+module->height()/2};
                auto newX{m_lastNewItem->x()+m_lastNewItem->width()/2};
                auto newY{m_lastNewItem->y()+m_lastNewItem->height()/2};
                if(qAbs(x-newX)<5)
                {
                    newX=x;
                    m_lastNewItem->move(newX-m_lastNewItem->width()/2,newY-m_lastNewItem->height()/2);
                    this->addAlignmentLine(QPoint{x,y},QPoint{newX,newY});
                }
                if(qAbs(y-newY)<5)
                {
                    newY=y;
                    m_lastNewItem->move(newX-m_lastNewItem->width()/2,newY-m_lastNewItem->height()/2);
                    this->addAlignmentLine(QPoint{x,y},QPoint{newX,newY});
                }

                //右上角对齐
                x=module->x()+module->width();
                y=module->y();
                newX=m_lastNewItem->x()+m_lastNewItem->width();
                newY=m_lastNewItem->y();
                if(qAbs(x-newX)<6)
                {
                    newX=x;
                    m_lastNewItem->move(newX-m_lastNewItem->width(),newY);
                    if(y>newY)
                    {
                        this->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{newX,newY-15});
                    }
                    else if(y<newY)
                    {
                        this->addAlignmentLine(QPoint{x,y-15},QPoint{newX,newY+m_lastNewItem->height()+15});
                    }
                    else if(y==newY)
                    {
                        int longesWidth=module->width()>m_lastNewItem->width()?module->width():m_lastNewItem->width();
                        int longesHeight=module->height()>m_lastNewItem->height()?module->height():m_lastNewItem->height();
                        this->addAlignmentLine(QPoint{x,y+longesHeight+15},QPoint{x,y-15});
                        this->addAlignmentLine(QPoint{x-15,y},QPoint{x+longesWidth+15,y});
                    }
                }

                //右下角对齐
                x=module->x()+module->width();
                y=module->y()+module->height();
                newX=m_lastNewItem->x()+m_lastNewItem->width();
                newY=m_lastNewItem->y()+m_lastNewItem->height();
                if(qAbs(y-newY)<6)
                {
                    newY=y;
                    m_lastNewItem->move(newX-m_lastNewItem->width(),newY-m_lastNewItem->height());
                    if(x>newX)
                    {
                        this->addAlignmentLine(QPoint{x+15,y},QPoint{newX-15-m_lastNewItem->width(),newY});
                    }
                    else if(x<newX)
                    {
                        this->addAlignmentLine(QPoint{x-15-module->width(),y},QPoint{newX+15,newY});
                    }
                    else if(y==newY)
                    {
                        this->addAlignmentLine(QPoint{x,y-module->height()-15},QPoint{x,y+15});
                        this->addAlignmentLine(QPoint{x+15,y},QPoint{x-module->width()-15,y});
                    }
                }

                //左上角对齐
                x=module->x();
                y=module->y();
                newX=m_lastNewItem->x();
                newY=m_lastNewItem->y();
                if(qAbs(x-newX)<6)
                {
                    newX=x;
                    m_lastNewItem->move(newX,newY);
                    if(y>newY)
                    {
                        this->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{newX,newY-15});
                    }
                    else if(y<newY)
                    {
                        this->addAlignmentLine(QPoint{x,y-15},QPoint{newX,newY+m_lastNewItem->height()+15});
                    }
                    else if(y==newY)
                    {
                        int longesWidth=module->width()>m_lastNewItem->width()?module->width():m_lastNewItem->width();
                        int longesHeight=module->height()>m_lastNewItem->height()?module->height():m_lastNewItem->height();
                        this->addAlignmentLine(QPoint{x,y+longesHeight+15},QPoint{x,y-15});
                        this->addAlignmentLine(QPoint{x-15,y},QPoint{x+longesWidth+15,y});
                    }
                }
                if(qAbs(y-newY)<6)
                {
                    newY=y;
                    m_lastNewItem->move(newX,newY);
                    if(x>newX)
                    {
                        this->addAlignmentLine(QPoint{x+module->width()+15,y},QPoint{newX-15,newY});
                    }
                    else if(x<newX)
                    {
                        this->addAlignmentLine(QPoint{x-15,y},QPoint{newX+m_lastNewItem->width()+15,newY});
                    }
                    else if(y==newY)
                    {
                        this->addAlignmentLine(QPoint{x,y+module->height()+15},QPoint{x,y-15});
                        this->addAlignmentLine(QPoint{x-15,y},QPoint{x+module->width()+15,y});
                    }
                }
            }
        }
    }
    if (m_lastNewItem->getItemType() == ItemType::ControlGroupBox)
    {
        if (m_lastNewItem->getGroupboxLayoutType() == 0)
        {
            auto controlBox = qobject_cast<ControlGroupBox*>(m_lastNewItem);
            if (controlBox)
            {
                QList<PanelWidgetBase *> panelList;
                QList<QPoint> panelLoc;
                controlBox->getPanelList(panelList);
                controlBox->getPanelLoc(panelLoc);
                if (panelList.size() != panelLoc.size())
                {
                    return;
                }
                for (int i = 0; i < panelList.size(); i++)
                {
                    panelList[i]->move(panelLoc[i] + QPoint(m_lastNewItem->pos().x(), m_lastNewItem->pos().y()));
                }
            }
        }
    }

    QWidget::dragMoveEvent(event);
}

void PanelView::sendModuleValue(quint32 msgId, const QString &vName, const QString &sigName, const QString &sigValue)
{
    //信号修改
    //    if(!isRunning()) return;

    if(vName.contains("CAN"))
    {
        auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,vName));
        if(isArxml)
        {
            auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(vName);
            if(!AutosarArxmlHandle)
                return;
            auto signal=AutosarArxmlHandle->getCanSignalByName(sigName.toUtf8().data());
            if(!signal)
                return;
            bool ok;
            double value=sigValue.toDouble(&ok);
            double rawValue=0;
            if(ok)
            {
                rawValue=signal->convertPhysicalToRaw(value);
            }
            else
            {
                QString sigText=sigValue;
                int pos=sigText.indexOf(']');
                if(pos!=-1)
                    sigText=sigText.mid(pos+1);
                auto valuePairs=signal->getSignalDescriptionValues();
                for(const auto &valuePair:valuePairs)
                {
                    auto value=valuePair.first;
                    auto description=valuePair.second;
                    if(QString(description.data())==sigText)
                        rawValue=value;
                }
            }
            QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
            for(const auto &pmsg:CanPeriodicMessage::m_allCycleMessage)
            {
                if(pmsg->getChnName()==vName&&pmsg->getId()==msgId)
                {
                    auto pduPtr=signal->belongPdu.lock();
                    if(pduPtr)
                    {
                        auto tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(pmsg->getMessageRef().data(),pmsg->getMessageRef().data()+pmsg->getMessageRef().size()));
                        signal->encodeRawToPduData(tmpData.data(),tmpData.size(),rawValue);
                        pduPtr->encodeDataToFrameData(tmpData,(uint8_t*)pmsg->getMessageRef().data(),pmsg->getMessageRef().size());
                        //为了刷新对应的界面
                        emit AppSingleton<ProjectObject>::instance().updateMsgModel(pmsg,true);
                    }

                    if(m_running)
                        pmsg->setEnable(true);
                }
            }
        }
        else
        {
            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(vName);
            if(!network) return;
            auto sig = network->findSignalByName(sigName);
            if(!sig) return;

            //由于参数sigvalue是string类型，建议保留此处的转化
            //当sigvalue是[value]+description时也可以进行处理
            bool ok;
            double value = sigValue.toDouble(&ok);
            double rawValue = 0;
            if(ok)
            {
                rawValue = sig->physicalToRawValue(value);
            }else
            {
                QString sigText = sigValue;
                int pos = sigText.indexOf(']');
                if(pos != -1) sigText = sigText.mid(pos+1);
                sig->getValueDescriptionValue(sigText,rawValue);
            }

            QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
            for(const auto &pmsg : CanPeriodicMessage::m_allCycleMessage)
            {
                if(pmsg->getChnName() == vName && pmsg->getId() == msgId)
                {
                    sig->encode((uint8_t*)pmsg->getMessageRef().data(),rawValue);
                    //为了刷新对应的界面
                    emit AppSingleton<ProjectObject>::instance().updateMsgModel(pmsg,true);

                    if(m_running)
                        pmsg->setEnable(true);
                }
            }
        }
    }
    else if(vName.contains("FlexRay"))
    {
        auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,vName));
        if(isArxml)
        {
            auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(vName);
            if(!AutosarArxmlHandle)
                return;
            auto [signal,frame]=AutosarArxmlHandle->findFlexraySignalAndFrameByName(sigName.toUtf8().data());
            if(!signal||!frame)
                return;
            bool ok;
            double value=sigValue.toDouble(&ok);
            double rawValue=0;
            if(ok)
            {
                rawValue=signal->convertPhysicalToRaw(value);
            }
            else
            {
                QString sigText=sigValue;
                int pos=sigText.indexOf(']');
                if(pos!=-1)
                    sigText=sigText.mid(pos+2);
                auto valueDescriptions=signal->getSignalDescriptionValues();
                for(const auto &valueDescription:valueDescriptions)
                {
                    if(QString(valueDescription.second.data())==sigText)
                        rawValue=valueDescription.first;
                }
            }
            auto msg=m_flexPeriodicMessages.begin();
            while(msg!=m_flexPeriodicMessages.end())
            {
                if((*msg)->getId()==msgId&&(*msg)->getChnName()==vName&&(*msg)->getOffset()==frame->offset
                        &&(*msg)->getRepetition()==frame->repetation)
                {
                    QByteArray ba = (*msg)->getMessage();
                    auto pduPtr=signal->belongPdu.lock();
                    if(pduPtr)
                    {
                        auto tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(ba.data(),ba.data()+ba.size()));
                        signal->encodeRawToPduData(tmpData.data(),tmpData.size(),rawValue);
                        pduPtr->encodeDataToFrameData(tmpData,(uint8_t*)ba.data(),ba.size());
                    }
                    (*msg)->setMessage(ba);
                    if(m_running)
                    {
                        (*msg)->setEnable(true);
                    }
                    break;
                }
                msg++;
            }
        }
        else
        {
            auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(vName);
            if(!network) return;
            auto [sig, frame] = network->findSignalAndFrameByName(sigName);
                    if(!sig)
                    return;

                    //由于参数sigvalue是string类型，建议保留此处的转化
                    //当sigvalue是[value]+description时也可以进行处理
                    bool ok;
                    double value = sigValue.toDouble(&ok);
                    double rawValue = 0;
                    if(ok) //滑动条
            {
                rawValue = sig->physicalToRawValue(value);
            }
            else //下拉框
            {
                /// 格式改为了:[值]信号描述，如[9]Reserve.
                /// 所以要去掉sigValue前面的[值]
                QString sigText = sigValue;
                int pos = sigText.indexOf(']');
                if(pos != -1) sigText = sigText.mid(pos+2);
                sig->getValueDescriptionValue(sigText,rawValue);
            }

            auto msg = m_flexPeriodicMessages.begin();
            while(msg != m_flexPeriodicMessages.end())
            {
                if((*msg)->getId() == msgId && (*msg)->getChnName() == vName && (*msg)->getOffset() == frame->m_baseCycle
                        && (*msg)->getRepetition() == frame->m_cycleRepetition)
                {
                    QByteArray ba = (*msg)->getMessage();
                    sig->encode((quint8*)ba.data(),rawValue);
                    (*msg)->setMessage(ba);
                    if(m_running)
                    {
                        (*msg)->setEnable(true);
                    }

                    break;
                }
                msg++;
            }
        }
    }

}

void PanelView::sendSomeIpModuleValue(quint16 serviceId, const QString &arxmlfilePath, const QString &fieldName, const QString &instanceName)
{
    // 如果项目未开始不能修改field数值
    if(!AppSingleton<ProjectObject>::instance().isRunning())
        return;
    auto someIpManager{SomeIpManager::Instance()};
    CharVector rawdata;
    someIpManager->makeRawdatafromDatabase(arxmlfilePath, instanceName, fieldName, rawdata);
    FieldValue value;
    value.value = rawdata.data();
    value.len = rawdata.size();
    someIpManager->setServiceFieldValue(serviceId, fieldName.toStdString().data(), &value);
}

void PanelView::onDataFrameReadyRead(const PDataFrames &dataframes)
{
    for (const auto& frame : *dataframes)
    {
        // 获取通道名和帧ID字符串
        const QString& vChnName = frame->vChnName;
        const QString& idStr = frame->getIdStr();

        if (!m_cacheMap.contains(vChnName))
        {
            m_cacheMap.insert(vChnName, QMap<QString, std::shared_ptr<BusDataFrame>>());
        }

        m_cacheMap[vChnName].insert(idStr, frame);
    }
}

//组件信号的绑定
void PanelView::sigSendBand(const QString &chnName, quint32 id,const QString &signalName)
{
    if(!m_signal.contains(chnName))
    {
        m_signal.insert(chnName, QMap<quint32,QList<QString>>());
    }

    if(!m_signal[chnName].contains(id))
    {
        m_signal[chnName].insert(id,QList<QString>());
        if(chnName.contains("CAN"))
        {
            //在can发送类中添加绑定的该帧消息
            m_configWidget->addMessage(chnName,id);
        }
        else if(chnName.contains("FlexRay"))
        {
            auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnName));
            if(isArxml)
            {
                auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnName);
                if(!AutosarArxmlHandle)
                    return;
                const auto [signal,frame]=AutosarArxmlHandle->findFlexraySignalAndFrameByName(signalName.toUtf8().data());
                if(!signal||!frame)
                    return;
                m_FlexconfigWidget->addMessage(chnName, FibexFrameKey(frame->slotId,frame->offset,frame->repetation));
            }
            else
            {
                    //不频繁调用，对性能影响不大，通过存储通道名+id+信号名应该可以确定一帧flexray消息
                    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnName);
                    if(!network)
                        return;

                    const auto [sig, frame] = network->findSignalAndFrameByName(signalName);
                            const ASAM::FIBEX::FBFrame* framePtr = frame;
                            if (!sig) {
                        framePtr = network->getFrameByName(signalName);
                        if (!framePtr)
                            return;
                    }

                    //在Flexray发送类中添加绑定的该帧消息
                    m_FlexconfigWidget->addMessage(chnName, FibexFrameKey(framePtr->m_slotId, framePtr->m_baseCycle, framePtr->m_cycleRepetition));
            }
        }
//        if(m_type == msgType::canMsg)
//        {
//            //在can发送类中添加绑定的该帧消息
//            m_configWidget->addMessage(chnName,id);
//        }
//        else if(m_type == msgType::FlexMsg)
//        {
//            //不频繁调用，对性能影响不大，通过存储通道名+id+信号名应该可以确定一帧flexray消息
//            auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnName);
//            if(!network)
//                return;

//            const auto [sig, frame] = network->findSignalAndFrameByName(signalName);
//                    const ASAM::FIBEX::FBFrame* framePtr = frame;
//                    if (!sig) {
//                framePtr = network->getFrameByName(signalName);
//                if (!framePtr)
//                    return;
//            }

//            //在Flexray发送类中添加绑定的该帧消息
//            m_FlexconfigWidget->addMessage(chnName, FibexFrameKey(framePtr->m_slotId, framePtr->m_baseCycle, framePtr->m_cycleRepetition));
//        }
    }
    m_signal[chnName][id].append(signalName);
}

//删除绑定的信号
//每当panelWidgetBase中绑定新的信号时，会将原来绑定的信号删除
void PanelView::deleSigHasBand(const QString &chnName, quint32 id, const QString &signalName)
{
//    if(chnName == "Eth")
//    {
//        auto fileName = signalName.split(":").at(0);
//        auto instanceName = signalName.split(":").at(1).split(".").at(0);
//        m_someipConfigWidget->delMessage(fileName, instanceName);
//        auto someIpManager = SomeIpManager::Instance();
//        auto instanceRole = someIpManager->getInstanceRole(winId(), fileName, instanceName);
//        if(instanceRole == Server)
//        {
//            someIpManager->rmOfferService(winId(), id);
//        }
//        else
//        {
//            someIpManager->rmRequiredService(winId(), id);
//        }
//    }
    if (m_signal.contains(chnName))
    {
        if (m_signal[chnName].contains(id))
        {
            m_signal[chnName][id].removeOne(signalName);

            // 如果信号列表为空，删除该 id
            if (m_signal[chnName][id].isEmpty())
            {
                m_signal[chnName].remove(id);
                if(chnName.contains("CAN"))
                {
                    m_configWidget->delesignal(chnName,id);
                }
                else if(chnName.contains("FlexRay"))
                {
                    m_FlexconfigWidget->delesignal(chnName,id,signalName);
                }
            }

            // 如果没有更多的 id，删除该 chnName
            if (m_signal[chnName].isEmpty())
            {
                m_signal.remove(chnName);
            }
        }
    }
}

void PanelView::SomeIpdeleSigHasBand(const QString &arxmlfilePath, const QString &interfaceName, const QString &instanceName)
{
    if(m_someipSignal.contains(arxmlfilePath))
    {
        if(m_someipSignal[arxmlfilePath].contains(interfaceName))
        {
            m_someipSignal[arxmlfilePath][interfaceName].removeOne(instanceName);
            if(m_someipSignal[arxmlfilePath][interfaceName].isEmpty())
            {
                m_someipConfigWidget->delMessage(arxmlfilePath, instanceName);
                m_someipSignal[arxmlfilePath].remove(interfaceName);
            }
        }
        if(m_someipSignal[arxmlfilePath].isEmpty())
        {
            m_someipSignal.remove(arxmlfilePath);
        }
    }
}

void PanelView::StartSendData(bool mode)
{
    if(mode)
    {
        m_configWidget->penelEnable();
        m_FlexconfigWidget->panelEnable();
    }
    else
    {
        m_configWidget->panelDisbale();
        m_FlexconfigWidget->panelDisbale();
        emit StopchangePicture();
    }
}

//向绑定bscore即python脚本指定的组件注册回调函数,可以让py进行数据处理
void PanelView::regisetPanelFuc(const QString &fucName, const QString &para, const QString &moduleName)
{
    //  para: "panel名" ，moduleName: "组件名"
    if(this->parentWidget()->parentWidget()->windowTitle() != para)
        return;

    for(auto item : m_moduleList)
    {
        if(item->getModuleName() == moduleName)
        {
            item->registerSapyFuc(fucName);
        }
    }
}

void PanelView::deleRegisteredPanelFunc(const QString &fucName, const QString &para)
{
    for(auto item : m_moduleList)
    {
        if(item->getModuleName() == para && item->getSapyFucName() == fucName)
        {
            item->deleteSapyFuc();
        }
    }
}

void PanelView::addControlToPanelView(PanelWidgetBase *panelWidgetBase)
{
    if(!this->m_moduleList.contains(panelWidgetBase))
    {
        this->m_moduleList.append(panelWidgetBase);
    }
}

const QList<PanelWidgetBase *>& PanelView::getAllModule() const
{
    return m_moduleList;
}

//开始发送数据
void PanelView::startTimer(bool enable)
{
    if(enable)
    {
        isStartClock = false;
        m_running = true;
        bool hasTimer = false;
        m_timer.start();

        for (PanelWidgetBase* item : m_moduleList)
        {
            //若有clock组件,则对clock组件进行特殊处理,延迟开始延迟关闭或计时等功能
            if(item->getItemType() == ItemType::Clock)
            {
                Clock* clockItem = dynamic_cast<Clock*>(item);
                if(clockItem != nullptr)
                {
                    if(ClockType::Timing == clockItem->getType())
                    {
                        if(clockItem->getTimingType() == TimingType::StartAct)
                        {
                            isStartClock = true;
                        }
                        clockItem->startFunc();
                        hasTimer = true;
                    }
                    else if(ClockType::TimerNumber == clockItem->getType())
                    {
                        clockItem->stratTimerCount(true);
                    }
                }
            }
        }
        if(!hasTimer || !isStartClock)
        {
            m_configWidget->penelEnable();
            m_FlexconfigWidget->panelEnable();
        }
    }else
    {
        m_running = false;
        m_timer.stop();
        m_configWidget->panelDisbale();
        m_FlexconfigWidget->panelDisbale();
        for (PanelWidgetBase* item : m_moduleList)
        {
            if(item->getItemType() == ItemType::Clock)
            {
                Clock* clockItem = dynamic_cast<Clock*>(item);
                if((clockItem != nullptr))
                {
                    if(ClockType::TimerNumber == clockItem->getType())
                        clockItem->stratTimerCount(false);
                    if(ClockType::Timing == clockItem->getType())
                        clockItem->stopTimer();
                }
            }
        }
    }
}

void PanelView::setUserModeEnabled(const bool &userMode)
{
    m_isUserMode=userMode;
}

//penel收发数据可视化
void PanelView::showDataSending(bool state)
{
    if(state)
    {
        for(auto item : m_moduleList)
        {
            item->hide();
        }
        m_tabWidget->show();
    }
    else
    {
        m_tabWidget->hide();
        for(auto item : m_moduleList)
        {
            item->show();
        }
    }
}

bool PanelView::sendDataWidgetIsVisible()
{
    return m_tabWidget->isVisible();
}

void PanelView::processSignal(const signalInfo &sigInfo, PanelWidgetBase *item)
{
    const QString &vchnname = sigInfo.m_vname;
    QString slotid;
    if (sigInfo.m_vname.contains("FlexRay"))
    {
        slotid = Utils::Base::formatHexNum(sigInfo.m_msgId)+QString(" [%1,%2]").arg(sigInfo.m_baseCycle).arg(sigInfo.m_cycleRepetition);
    }
    else
    {
        slotid = Utils::Base::formatHexNum(sigInfo.m_msgId);
    }
    const QString &signame = sigInfo.m_sigName;

    auto chnIt = m_cacheMap.find(vchnname);
    if (chnIt != m_cacheMap.end())
    {
        const QMap<QString, std::shared_ptr<BusDataFrame>> &idMapCache = chnIt.value();

        bool found = false;
        std::shared_ptr<BusDataFrame> foundValue;

        for (auto it = idMapCache.begin(); it != idMapCache.end(); ++it) {
            QString key = it.key();
            if (key.contains(slotid)) {

                found = true;
                foundValue = it.value();
                break;
            }
        }

        if (found) {
            auto& mp=foundValue->getSigMap();
            auto sigIt = mp.find(signame);
            if (sigIt != mp.end())
            {
                const SigValueInfo &sigValueInfo = sigIt.value();
                item->recvSignalValue(sigValueInfo,signame);
            }
        }

    }
}

void PanelView::keyPressEvent(QKeyEvent *event)
{
    if(event->key()==Qt::Key_Control)
    {
        m_isCtrlPressed=true;
    }
    return QWidget::keyPressEvent(event);
}

void PanelView::keyReleaseEvent(QKeyEvent *event)
{
    if(event->key()==Qt::Key_Control)
    {
        m_isCtrlPressed=false;
    }
    return QWidget::keyReleaseEvent(event);
}

bool PanelView::eventFilter(QObject *obj, QEvent *event)
{
    if(!m_running&&!m_isUserMode)
    {
        if (obj == this)
        {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
            if (event->type() == QEvent::MouseButtonPress) {
                this->setFocus();
                if (mouseEvent->button() == Qt::LeftButton) {
                    resizeCorner = detectResizeCorner(mouseEvent->pos());
                    if (resizeCorner != None) {
                        isResizing = true;
                        resizeStart = mouseEvent->pos();
                        originalRect = dragRect;
                        setResizeCursor(resizeCorner);
                    } else if (hasSelection && dragRect.contains(mouseEvent->pos())) {
                        isDragging = true;
                        setCursor(Qt::SizeAllCursor);
                        dragStart = mouseEvent->pos();
                        offset = dragStart - dragRect.topLeft();
                    } else if (!isClickOnChildWidget(mouseEvent->pos()) && !isSelecting){
                        isSelecting = true;
                        isDragging = false;
                        isResizing = false;
                        dragStart = mouseEvent->pos();
                        dragRect = QRect(dragStart, QSize());
                        update();
                    }/*else if(isClickOnChildWidget(mouseEvent->pos()))
                    {
                        getItemUnderCursor(mouseEvent->pos());
                        if (!moduleUnderCursor.isEmpty()) {
                            currentFrameIndex = (currentFrameIndex + 1) % moduleUnderCursor.size();
                            moduleUnderCursor[currentFrameIndex]->raise();
                        }
                    }*/
                }
            } else if (event->type() == QEvent::MouseMove) {
                if (isDragging) {
                    QPoint newPos = mouseEvent->pos() - offset;
                    QPoint delta = newPos - dragRect.topLeft();
                    moveSelectedFrames(delta);
                    dragRect.moveTopLeft(newPos);
                    dragStart = mouseEvent->pos();
                    update();
                } else if (isSelecting) {
                    dragRect = QRect(dragStart, mouseEvent->pos()).normalized();
                    update();
                } else if (isResizing) {
                    resizeDragRect(mouseEvent->pos());
                    update();
                } else if(!selectedFrames.isEmpty()){
                    Corner corner = detectResizeCorner(mouseEvent->pos());
                    setResizeCursor(corner);
                }
            } else if (event->type() == QEvent::MouseButtonRelease) {
                if (isDragging) {
                    isDragging = false;
                    unsetCursor();
                } else if (isSelecting) {
                    handleSelection();
                    isSelecting = false;
                    hasSelection = !selectedFrames.isEmpty();
                } else if (isResizing)
                {
                    isResizing = false;
                    unsetCursor();
                } else if (!dragRect.contains(mouseEvent->pos())) {
                    hasSelection = false;
                    selectedFrames.clear();
                }
                update();
            }
        }
    }
    return QWidget::eventFilter(obj, event);
}

void PanelView::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QPen pen{QBrush{QColor{0, 128, 128}},1,Qt::DashLine};
    painter.setPen(pen);

    if(m_drawVerticalAlignmentLine)
    {
        painter.drawLine(m_verticalAlignmentLine.first,m_verticalAlignmentLine.second);
    }
    if(m_drawHorizontalAlignmentLine)
    {
        painter.drawLine(m_horizontalAlignmentLine.first,m_horizontalAlignmentLine.second);
    }
    QWidget::paintEvent(event);
    if (isSelecting || hasSelection)
    {
        painter.drawRect(dragRect);
    }
}

void PanelView::resizeEvent(QResizeEvent *event)
{
    m_tabWidget->setGeometry(this->geometry());
    QWidget::resizeEvent(event);
}

void PanelView::contextMenuEvent(QContextMenuEvent *event)
{
    // 如果鼠标右键在dragRect区域内，创建groupBox或者复制一组组件
    QPoint pos = event->pos();
    QPoint globalPos = this->mapToGlobal(pos);
    if(dragRect.contains(pos))
    {
        if(selectedFrames.isEmpty())
        {
            return;
        }
        QMenu menu;
        QAction* act = menu.addAction(QIcon(":/resource/images/panelIcon/CreatGroupBox.svg"),tr("Create GroupBox"));
        connect(act, &QAction::triggered, [=](){
            QList<QFrame*> tmpSelectedFrames;
            getCopyControlsFromSelectedFrames1(selectedFrames, tmpSelectedFrames);
            ControlGroupBox* gb = new ControlGroupBox(this);
            gb->show();
            gb->hide();
            QList<QPoint> panelLoc;
            gb->addControlToGroupBox(tmpSelectedFrames);
            QSize borderDsize = gb->getSizeDifference();
            QPoint borderDpos = gb->getBorderDifference();
            gb->resize(dragRect.size() + borderDsize);
            initConnect(gb);
            // 获取最小Z值，为了能够让其他控件不被GroupBox覆盖
            int minZValue{0};
            for(auto &moduleItem:this->getAllModule())
            {
                auto curItemZValue{moduleItem->zValue()};
                if(curItemZValue<minZValue)
                {
                    minZValue=curItemZValue;
                }
            }
            gb->setZValue(minZValue - 1);
            gb->lower();
            gb->move(dragRect.topLeft() - borderDpos);
            for(auto& frame : tmpSelectedFrames)
            {
                static_cast<PanelWidgetBase*>(frame)->setBelongingGb(gb);
                panelLoc.append(frame->pos() - gb->pos());
            }
            gb->setControlPanelLoc(panelLoc);
            gb->show();
            isSelecting = false;
            selectedFrames.clear();
            hasSelection = false;
            dragRect = QRect();
            update();
        });
        QAction* act1 = menu.addAction(QIcon(":/resource/images/mainwindow/deletewindow.png"),tr("Delete All"));
        connect(act1, &QAction::triggered, [=](){
            ButtonNames btnNames;
            btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);
            auto ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will delete all the controls in the selected area. Please operate with caution."),btnNames);
            if(ret == ButtonValue::Yes){
                QList<QFrame*> tmpSelectedFrames;
                getCopyControlsFromSelectedFrames(selectedFrames, tmpSelectedFrames);
                for(auto& ele : std::as_const(tmpSelectedFrames))
                {
                    if(static_cast<PanelWidgetBase*>(ele)->getItemType() == ItemType::ControlGroupBox)
                    {
                        QList<PanelWidgetBase*> panelList;
                        static_cast<ControlGroupBox*>(ele)->getPanelList(panelList);
                        for(auto& panel : std::as_const(panelList))
                        {
                            panel->destroyPanelWidget();
                        }
                    }
                    static_cast<PanelWidgetBase*>(ele)->destroyPanelWidget();
                }
                isSelecting = false;
                selectedFrames.clear();
                hasSelection = false;
                dragRect = QRect();
                update();
            }

        });

        QAction* act2 = menu.addAction(QIcon(":/resource/images/panelIcon/copy.svg"),tr("Copy"));
        connect(act2, &QAction::triggered, [=](){
            m_LastCopyControls.clear();
            m_LastCopyControlsdPos.clear();
            QList<QFrame*> tmpSelectedFrames;
            getCopyControlsFromSelectedFrames(selectedFrames, tmpSelectedFrames);
            if(tmpSelectedFrames.isEmpty())
            {
                act2->setEnabled(false);
            }
            else
            {
                for(auto &ele : tmpSelectedFrames)
                {
                    if(m_LastCopyControls.isEmpty())
                    {
                        m_LastCopyControlsdPos.append(QPoint(0, 0));
                    }
                    else
                    {
                        m_LastCopyControlsdPos.append(ele->pos() - m_LastCopyControls.back()->pos());
                    }
                    m_LastCopyControls.append(dynamic_cast<PanelWidgetBase*>(ele));
                }
            }
            isSelecting = false;
            selectedFrames.clear();
            hasSelection = false;
            dragRect = QRect();
            update();
        });
        menu.exec(globalPos);
        return;
    }
    if(!isClickOnChildWidget(pos))
    {
        QMenu menu;
        QAction* act = menu.addAction(QIcon(":/resource/images/panelIcon/paste.svg"),tr("Paste"));
        if(m_LastCopyControls.isEmpty())
        {
            act->setEnabled(false);
        }
        connect(act, &QAction::triggered, this, [=](){
            int index = 0;
            QPoint dxdy = QPoint(0, 0);
            for(auto& ele : m_LastCopyControls)
            {
                ItemType type = ele->getItemType();
                PanelWidgetBase* control = addModuleToScene(int(type));
                convertControlType(control, type);
                control->copyControl(ele);
                if(!m_LastCopyControlsdPos.isEmpty())
                {
                    dxdy += m_LastCopyControlsdPos[index++];
                    control->move(pos + dxdy);
                }
                else
                {
                    control->move(pos);
                    control->show();
                }
                if(ele->getItemType() == ItemType::ControlGroupBox)
                {
                    if (ele->getGroupboxLayoutType() == 0)
                    {
                        setControlLayBottom(ele);
                        QList<PanelWidgetBase*> panelList;
                        QList<QPoint> dxdyPos;
                        QList<QFrame*> frameList;
                        QList<QPoint> panelLoc;
                        dynamic_cast<ControlGroupBox*>(ele)->getPanelLoc(panelLoc);
                        dynamic_cast<ControlGroupBox*>(ele)->getPanelList(panelList);
                        getControlGroupBoxdxdy(ele, panelList, dxdyPos);

                        int index = 0;
                        for(auto& panel : panelList)
                        {
                            ItemType type = panel->getItemType();
                            PanelWidgetBase* childControl = addModuleToScene(int(type));
                            childControl->setBelongingGb(control);
                            frameList.append(static_cast<QFrame*>(childControl));
                            convertControlType(childControl, type);
                            childControl->copyControl(panel);
                            childControl->move(control->pos() + dxdyPos[index++]);
                            childControl->show();
                        }
                        dynamic_cast<ControlGroupBox*>(control)->setControlPanelList(frameList);
                        dynamic_cast<ControlGroupBox*>(control)->setControlPanelLoc(panelLoc);
                    }
                    else
                    {
                        auto controlBox = qobject_cast<ControlGroupBox*>(ele);
                        auto objGroupBox = qobject_cast<ControlGroupBox*>(control);
                        if (objGroupBox && controlBox)
                        {
                            QList<PanelWidgetBase*> panelList;
                            controlBox->getPanelList(panelList);
                            if (controlBox->getGroupboxLayoutType() == 1)
                            {
                                std::sort(panelList.begin(), panelList.end(), [=](PanelWidgetBase* a1, PanelWidgetBase *a2){
                                    return a1->mapToGlobal(QPoint(0,0)).y() < a2->mapToGlobal(QPoint(0,0)).y();
                                });
                            }
                            if (controlBox->getGroupboxLayoutType() == 2)
                            {
                                std::sort(panelList.begin(), panelList.end(), [=](PanelWidgetBase* a1, PanelWidgetBase *a2){
                                    return a1->mapToGlobal(QPoint(0,0)).x() < a2->mapToGlobal(QPoint(0,0)).x();
                                });
                            }
                            QList<PanelWidgetBase*> innerModuleList;
                            for (auto& panel: panelList)
                            {
                                ItemType type = panel->getItemType();
                                PanelWidgetBase* childControl = addModuleToScene(int(type));
                                childControl->copyControl(panel);
                                innerModuleList.append(childControl);
                            }
                            objGroupBox->addModules(innerModuleList);
                        }
                    }
                }
                //防止按钮移出父窗口
                limitControlPos(control);
            }
        });
        menu.exec(globalPos);
        return;
    }
}

//设置panel是使用can收发消息还是使用flexray收发消息
void PanelView::configMsgWidget()
{
    m_configWidget = new CanConfigurationWidget(Channel(CAN,"CAN-1"),m_periodicMessages,active,true,this);
    m_FlexconfigWidget = new FxrConfigurationWidget(Channel(FLEXRAY,"FlexRay-1"),m_flexPeriodicMessages,active,false,this);
    m_someipConfigWidget = new EthernetConfigurationWidget(m_someipPeriodicMessages, this);
    m_tabWidget = new QTabWidget(this);
    m_tabWidget->addTab(m_configWidget, "CAN");
    m_tabWidget->addTab(m_FlexconfigWidget, "Flexray");
    m_tabWidget->addTab(m_someipConfigWidget, "SomeIp");
    qApp->installEventFilter(this);
}

QList<PanelWidgetBase *> PanelView::getModuleUnderCursor(const QPoint &p)
{
    auto mpos=mapFromGlobal(p);
    QList<PanelWidgetBase*> moduleUnderCursor;
    for(auto& item:m_moduleList)
    {
        auto pos=item->geometry();
        if(pos.contains(mpos))
        {
            moduleUnderCursor<<item;
        }
    }
    return moduleUnderCursor;
}

void PanelView::setModuleZValue(PanelWidgetBase *module)
{
    int maxZValue{0};
    for(auto &item:m_moduleList)
    {
        if(item->zValue()>maxZValue)
        {
            maxZValue=item->zValue();
        }
    }
    module->setZValue(maxZValue+1);
}

void PanelView::clearAlignmentLine()
{
    m_drawHorizontalAlignmentLine=false;
    m_drawVerticalAlignmentLine=false;
    this->update();
}

void PanelView::addAlignmentLine(const QPoint &startPoint, const QPoint &endPoint)
{
    if(startPoint.x()==endPoint.x())
    {
        m_verticalAlignmentLine=qMakePair(startPoint,endPoint);
        m_drawVerticalAlignmentLine=true;
    }
    else
    {
        m_horizontalAlignmentLine=qMakePair(startPoint,endPoint);
        m_drawHorizontalAlignmentLine=true;
    }
    this->update();
}

void PanelView::setCurrentMovingWidget(PanelWidgetBase *widgetBase)
{
    this->p_CurrentMovingWidget = widgetBase;
}

void PanelView::removeSpecifiedControl(PanelWidgetBase* widgetBase)
{
    for(int i = 0; i < this->m_moduleList.size(); i++)
    {
        if(m_moduleList[i] == widgetBase)
        {
            this->m_moduleList.removeAt(i);
        }
    }
}

QList<PanelWidgetBase*> PanelView::getModuleList()
{
    return this->m_moduleList;
}

void PanelView::getFollowersInsideGroupBox(PanelWidgetBase* control)
{
    QRect mainRect = dynamic_cast<ControlGroupBox*>(control)->getWidgetRect();
    for(auto panel:getModuleList())
    {
        QRect followerRect = panel->geometry();
        if(mainRect.contains(followerRect) && panel->getItemType() != ItemType::ControlGroupBox && ((panel->getBelongingGb() == dynamic_cast<PanelWidgetBase*>(control)) || (panel->getBelongingGb() == nullptr)))
        {
            if(panel->getBelongingGb() == nullptr)
            {
                panel->setBelongingGb(control);
            }
            control->extendPanelList(panel);
        }
    }
}

void PanelView::getFollowersInsideGroupBoxExt(PanelWidgetBase *control, QList<PanelWidgetBase *> &widgetList)
{
    QRect mainRect = dynamic_cast<ControlGroupBox*>(control)->getWidgetRect();
    for(auto panel:getModuleList())
    {
        QRect followerRect = panel->geometry();
        if(mainRect.contains(followerRect) && panel->getItemType() != ItemType::ControlGroupBox && ((panel->getBelongingGb() == dynamic_cast<PanelWidgetBase*>(control)) || (panel->getBelongingGb() == nullptr)))
        {
            widgetList.append(panel);
        }
    }
}

QRect PanelView::getControlWidgetRect(PanelWidgetBase *control)
{
    return dynamic_cast<ControlGroupBox*>(control)->getWidgetRect();
}

void PanelView::limitControlPos(PanelWidgetBase *control)
{
    if(control->mapToParent(control->rect().topLeft()).x() <= 0){
        if(control->getItemType() == ItemType::ControlGroupBox && control->getGroupboxLayoutType() == 0)
        {
            QList<PanelWidgetBase*> ppList;
            dynamic_cast<ControlGroupBox*>(control)->getPanelList(ppList);
            QList<QPoint> ppLoc;
            dynamic_cast<ControlGroupBox*>(control)->getPanelLoc(ppLoc);
            if(ppList.size() != 0)
            {
                for(int i = 0; i < ppList.size(); i++)
                {
                    ppList[i]->move(ppLoc[i] + QPoint(0, this->pos().y()));
                }
            }
        }
        control->move(0, control->pos().y());
    }
    if(control->mapToParent(control->rect().bottomRight()).x() >= control->parentWidget()->rect().width()){
        if(control->getItemType() == ItemType::ControlGroupBox && control->getGroupboxLayoutType() == 0)
        {
            QList<PanelWidgetBase*> ppList;
            dynamic_cast<ControlGroupBox*>(control)->getPanelList(ppList);
            QList<QPoint> ppLoc;
            dynamic_cast<ControlGroupBox*>(control)->getPanelLoc(ppLoc);
            if(ppList.size() != 0)
            {
                for(int i = 0; i < ppList.size(); i++)
                {
                    ppList[i]->move(ppLoc[i] + QPoint(control->parentWidget()->rect().width() - control->width(), control->pos().y()));
                }
            }
        }
        control->move(control->parentWidget()->rect().width() - control->width(), control->pos().y());
    }
    if(control->mapToParent(control->rect().topLeft()).y() <= 0){
        if(control->getItemType() == ItemType::ControlGroupBox && control->getGroupboxLayoutType() == 0)
        {
            QList<PanelWidgetBase*> ppList;
            dynamic_cast<ControlGroupBox*>(control)->getPanelList(ppList);
            QList<QPoint> ppLoc;
            dynamic_cast<ControlGroupBox*>(control)->getPanelLoc(ppLoc);
            if(ppList.size() != 0)
            {
                for(int i = 0; i < ppList.size(); i++)
                {
                    ppList[i]->move(ppLoc[i] + QPoint(control->pos().x(), 0));
                }
            }
        }
        control->move(control->pos().x(), 0);
    }
    if(control->mapToParent(control->rect().bottomRight()).y() >= control->parentWidget()->rect().height()){
        if(control->getItemType() == ItemType::ControlGroupBox && control->getGroupboxLayoutType() == 0)
        {
            QList<PanelWidgetBase*> ppList;
            dynamic_cast<ControlGroupBox*>(control)->getPanelList(ppList);
            QList<QPoint> ppLoc;
            dynamic_cast<ControlGroupBox*>(control)->getPanelLoc(ppLoc);
            if(ppList.size() != 0)
            {
                for(int i = 0; i < ppList.size(); i++)
                {
                    ppList[i]->move(ppLoc[i] + QPoint(control->pos().x(), control->parentWidget()->rect().height() - control->height()));
                }
            }
        }
        control->move(control->pos().x(), control->parentWidget()->rect().height() - control->height());
    }
}

void PanelView::getCopyControlsFromSelectedFrames(const QList<QFrame*> &srcList, QList<QFrame*> &objList)
{
    objList.clear();
    for(auto srcPanel : srcList)
    {
        if(static_cast<PanelWidgetBase*>(srcPanel)->getBelongingGb() != nullptr)
        {
            continue;
        }
        objList.append(srcPanel);
    }
}

void PanelView::getCopyControlsFromSelectedFrames1(const QList<QFrame *> &srcList, QList<QFrame *> &objList)
{
    objList.clear();
    for(auto srcPanel : srcList)
    {
        if(static_cast<PanelWidgetBase*>(srcPanel)->getBelongingGb() != nullptr)
        {
            continue;
        }
        if(static_cast<PanelWidgetBase*>(srcPanel)->getItemType() == ItemType::ControlGroupBox)
        {
            continue;
        }
        objList.append(srcPanel);
    }
}

//在组件被删除时，清理掉与该组件相关联的信号绑定，更新信号列表，并从模块列表中移除该组件。
void PanelView::initConnect(PanelWidgetBase *widget)
{
    if (!m_moduleList.contains(widget))
    {
        m_moduleList.append(widget);
    }


    //删除组件时，删除其绑定的相应的信号
    connect(widget,&PanelWidgetBase::sigRemoveItem,[&](PanelWidgetBase *item)
    {
        if(item->getComType() == component::SendData)
        {
            QString vname = item->getSigInfo().m_vname;
            QString signame = item->getSigInfo().m_sigName;
            auto sig = item->getSigInfo();
            QString fileName = sig.m_fileName;
            QString interfaceName = QString("%1-%2").arg(sig.m_serviceId).arg(sig.m_serviceInstanceId);
            QString fieldName = sig.m_fieldName;
            QString instanceName = sig.m_instanceName;
            if(item->getItemType() == ItemType::GroupBox)
            {
                vname = item->getSignalGroupVname();
                signame = item->getSignalGroupName();
            }
            if(m_signal.contains(vname))
            {
                auto it = m_signal[vname].begin();
                while(it != m_signal[vname].end())
                {
                    if(it.value().contains(signame))
                    {
                        if(it.value().size() == 1)
                        {
                            if(vname.contains("CAN"))
                            {
                                m_configWidget->delesignal(vname,it.key());
                            }
                            else if(vname.contains("FlexRay"))
                            {
                                m_FlexconfigWidget->delesignal(vname,it.key(),signame);
                            }
//                            if(m_type == msgType::canMsg)
//                                m_configWidget->delesignal(vname,it.key());
//                            else if(m_type == msgType::FlexMsg)
//                                m_FlexconfigWidget->delesignal(vname,it.key(),signame);
                            it = m_signal[vname].erase(it);
                        }else
                        {
                            it.value().removeOne(signame);
                            ++it;
                        }
                    }else
                    {
                        ++it;
                    }
                }
            }
            if(m_someipSignal.contains(fileName))
            {
                if(m_someipSignal[fileName].contains(interfaceName))
                {
                    m_someipSignal[fileName][interfaceName].pop_back();
                    if(m_someipSignal[fileName][interfaceName].isEmpty())
                    {
                        m_someipConfigWidget->delMessage(fileName, instanceName);
                        m_someipSignal[fileName].remove(interfaceName);
                    }
                    if(m_someipSignal[fileName].isEmpty())
                    {
                        m_someipSignal.remove(fileName);
                    }
                }
            }
        }

        m_moduleList.removeAll(item);
        if(item->getItemType() == ItemType::ControlGroupBox)
        {
            QList<PanelWidgetBase*> panelList;
            dynamic_cast<ControlGroupBox*>(item)->getPanelList(panelList);
            for(auto& panel : panelList)
            {
                panel->setBelongingGb(nullptr);
            }
        }
        if(item == p_LastClickControl)
        {
            p_LastClickControl = nullptr;
        }
        for(int i = 0; i < m_LastCopyControls.size(); i++)
        {
            if(m_LastCopyControls[i] == item)
            {
                m_LastCopyControls.removeAt(i);
                m_LastCopyControlsdPos.removeAt(i);
            }
        }
        if(item->getItemType()==ItemType::RadioButton)
        {
            if(!item->getSigInfo().m_itemInfo.isEmpty())
                PanelWindow::destroySignalControlAssociation(item->getSigInfo().m_itemInfo,item);
            if(!item->getSigInfo().m_sigName.isEmpty())
                PanelWindow::destroySignalControlAssociation(item->getSigInfo().m_sigName,item);
        }
        if(item->getBelongingGb() != nullptr)
        {
            item->getBelongingGb()->deletePanelList(item);
        }
        item->setBelongingGb(nullptr);
        //mp_scene->removeItem(mp_scene->focusItem());
    });

    // SOME/IP
    connect(widget, SIGNAL(sigSomeIpValueChanged(quint16,const QString &, const QString &, const QString &)), this, SLOT(sendSomeIpModuleValue(quint16,const QString &, const QString &,const QString &)));
    connect(widget, SIGNAL(sigValueChanged(quint32,const QString &,const QString &,const QString &)), this, SLOT(sendModuleValue(quint32,const QString &,const QString &,const QString &)));
    connect(widget, SIGNAL(sigSendBand(const QString &,quint32,const QString &)), this, SLOT(sigSendBand(const QString &,quint32,const QString &)));
    connect(widget, SIGNAL(someIpSigSendBand(const QString &,const QString &,const QString &)), this, SLOT(onSomeIpSigSendBand(const QString &,const QString &,const QString &)));
    connect(widget, SIGNAL(deleSigHasBand(const QString &,quint32,const QString &)),this, SLOT(deleSigHasBand(const QString &,quint32,const QString &)));
    connect(widget, SIGNAL(someIpdeleSigHasBand(const QString &,const QString &,const QString &)), this, SLOT(SomeIpdeleSigHasBand(const QString &,const QString &,const QString &)));
    connect(widget, &PanelWidgetBase::sigReloadCustomComponent,this, &PanelView::sigReloadCustomComponent);
    widget->raise();
}

void PanelView::handleSelection()
{
    selectedFrames.clear();

    for(auto& item : m_moduleList)
    {
        QRect itemGeometry = item->geometry();

        // 检查项目的几何范围是否被拖拽矩形区域完全覆盖
        if (dragRect.contains(itemGeometry)) {
            // 如果完全覆盖，将该项目添加到选中帧列表中
            selectedFrames.append(item);
            // 记录该项目的起始位置和起始大小
            frameStartPos[item] = item->pos();
            frameStartSize[item] = item->size();
        }
    }
}

void PanelView::moveSelectedFrames(const QPoint &delta)
{
    for (QFrame *frame : selectedFrames) {
        frame->move(frameStartPos[frame] + delta);
        frameStartPos[frame] += delta;
    }
}

void PanelView::resizeDragRect(const QPoint &pos)
{
    QRect newRect = originalRect;
    switch (resizeCorner) {
    case TopLeft:
        newRect.setTopLeft(pos);
        break;
    case TopRight:
        newRect.setTopRight(pos);
        break;
    case BottomLeft:
        newRect.setBottomLeft(pos);
        break;
    case BottomRight:
        newRect.setBottomRight(pos);
        break;
    default:
        break;
    }
    resizeSelectedFrames(newRect);
    dragRect = newRect.normalized();
}

void PanelView::resizeSelectedFrames(const QRect &newRect)
{
    double xScale = static_cast<double>(newRect.width()) / originalRect.width();
    double yScale = static_cast<double>(newRect.height()) / originalRect.height();
    for (QFrame *frame : selectedFrames) {
        int newWidth = static_cast<int>(frameStartSize[frame].width() * xScale);
        int newHeight = static_cast<int>(frameStartSize[frame].height() * yScale);
        frame->resize(newWidth, newHeight);
    }
}

PanelView::Corner PanelView::detectResizeCorner(const QPoint &pos)
{
    const int cornerSize = 10;
    if (dragRect.topLeft().x() - cornerSize <= pos.x() && pos.x() <= dragRect.topLeft().x() + cornerSize &&
            dragRect.topLeft().y() - cornerSize <= pos.y() && pos.y() <= dragRect.topLeft().y() + cornerSize) {
        return TopLeft;
    }
    if (dragRect.topRight().x() - cornerSize <= pos.x() && pos.x() <= dragRect.topRight().x() + cornerSize &&
            dragRect.topRight().y() - cornerSize <= pos.y() && pos.y() <= dragRect.topRight().y() + cornerSize) {
        return TopRight;
    }
    if (dragRect.bottomLeft().x() - cornerSize <= pos.x() && pos.x() <= dragRect.bottomLeft().x() + cornerSize &&
            dragRect.bottomLeft().y() - cornerSize <= pos.y() && pos.y() <= dragRect.bottomLeft().y() + cornerSize) {
        return BottomLeft;
    }
    if (dragRect.bottomRight().x() - cornerSize <= pos.x() && pos.x() <= dragRect.bottomRight().x() + cornerSize &&
            dragRect.bottomRight().y() - cornerSize <= pos.y() && pos.y() <= dragRect.bottomRight().y() + cornerSize) {
        return BottomRight;
    }
    return None;
}

void PanelView::setResizeCursor(PanelView::Corner corner)
{
    switch (corner) {
    case TopLeft:
    case BottomRight:
        setCursor(Qt::SizeFDiagCursor);
        break;
    case TopRight:
    case BottomLeft:
        setCursor(Qt::SizeBDiagCursor);
        break;
    case None:
        unsetCursor();
        break;
    }
}

bool PanelView::isClickOnChildWidget(const QPoint &pos) const
{
    // 检查点击位置是否在PanelView的子组件上
    QWidget *childWidget = this->childAt(pos);
    return (childWidget != nullptr && childWidget != this);
}

void PanelView::getControlGroupBoxdxdy(PanelWidgetBase* controlGpBox, const QList<PanelWidgetBase *> &controls, QList<QPoint> &dxdyPos)
{
    dxdyPos.clear();
    for(auto ele : controls)
    {
        dxdyPos.append(ele->pos() - controlGpBox->pos());
    }
}

void PanelView::initShortCut()
{
    //    QAction* act = m_Menu1.addAction("Add to ControlBox");
    //    connect(act, &QAction::triggered, [=](){
    //        ControlGroupBox* gb = new ControlGroupBox(this);
    //        QList<QPoint> panelLoc;
    //        gb->addControlToGroupBox(selectedFrames);
    //        gb->resize(dragRect.size());
    //        initConnect(gb);
    //        int minZValue{0};
    //        for(auto &moduleItem:this->getAllModule())
    //        {
    //            auto curItemZValue{moduleItem->zValue()};
    //            if(curItemZValue<minZValue)
    //            {
    //                minZValue=curItemZValue;
    //            }
    //        }
    //        gb->setZValue(minZValue - 1);
    //        gb->lower();
    //        gb->move(dragRect.topLeft());
    //        for(auto frame : selectedFrames)
    //        {
    //            dynamic_cast<PanelWidgetBase*>(frame)->setBelongingGb(gb);
    //            panelLoc.append(frame->pos() - gb->pos());
    //        }
    //        gb->setControlPanelLoc(panelLoc);
    //        gb->show();
    //        isSelecting = false;
    //        selectedFrames.clear();
    //        hasSelection = false;
    //        dragRect = QRect();
    //        update();
    //    });

    p_ActCopy = m_Menu1.addAction("Copy");
    p_ActCopy->setShortcut(Qt::CTRL + Qt::Key_C);
    addAction(p_ActCopy);
    connect(p_ActCopy, &QAction::triggered, [=](){
        m_LastCopyControls.clear();
        m_LastCopyControlsdPos.clear();
        if(selectedFrames.isEmpty())
        {
            if(p_LastClickControl != nullptr)
            {
                m_LastCopyControls.append(p_LastClickControl);
            }
        }
        else
        {
            QList<QFrame*> tmpSelectedFrames;
            getCopyControlsFromSelectedFrames(selectedFrames, tmpSelectedFrames);
            for(auto& ele : tmpSelectedFrames)
            {
                if(m_LastCopyControls.isEmpty())
                {
                    m_LastCopyControlsdPos.append(QPoint(0, 0));
                }
                else
                {
                    m_LastCopyControlsdPos.append(ele->pos() - m_LastCopyControls.back()->pos());
                }
                m_LastCopyControls.append(dynamic_cast<PanelWidgetBase*>(ele));
            }
        }
        isSelecting = false;
        selectedFrames.clear();
        hasSelection = false;
        dragRect = QRect();
        update();
    });
    p_ActPaste = m_Menu2.addAction("Paste");
    p_ActPaste->setShortcut(Qt::CTRL + Qt::Key_V);
    addAction(p_ActPaste);
    connect(p_ActPaste, &QAction::triggered, this, [=](){
        if(m_LastCopyControls.size() == 0)
        {
            m_LastCopyControlsdPos.clear();
            return;
        }
        QList<PanelWidgetBase*> tmpCopyControls = m_LastCopyControls;
        m_LastCopyControls.clear();
        for(auto ele : tmpCopyControls)
        {
            ItemType type = ele->getItemType();
            PanelWidgetBase* control = addModuleToScene(int(type));
            convertControlType(control, type);
            control->copyControl(ele);
            control->move(ele->pos() + QPoint(20, 20));
            m_LastCopyControls.append(control);
            control->show();
            if(ele->getItemType() == ItemType::ControlGroupBox)
            {
                if (ele->getGroupboxLayoutType() == 0)
                {
                    setControlLayBottom(ele);
                    QList<PanelWidgetBase*> panelList;
                    QList<QPoint> dxdyPos;
                    QList<QFrame*> frameList;
                    QList<QPoint> panelLoc;
                    dynamic_cast<ControlGroupBox*>(ele)->getPanelLoc(panelLoc);
                    dynamic_cast<ControlGroupBox*>(ele)->getPanelList(panelList);
                    getControlGroupBoxdxdy(ele, panelList, dxdyPos);

                    int index = 0;
                    for(auto& panel : panelList)
                    {
                        ItemType type = panel->getItemType();
                        PanelWidgetBase* childControl = addModuleToScene(int(type));
                        childControl->setBelongingGb(control);
                        frameList.append(static_cast<QFrame*>(childControl));
                        convertControlType(childControl, type);
                        childControl->copyControl(panel);
                        childControl->move(control->pos() + dxdyPos[index++]);
                        childControl->show();
                    }
                    dynamic_cast<ControlGroupBox*>(control)->setControlPanelList(frameList);
                    dynamic_cast<ControlGroupBox*>(control)->setControlPanelLoc(panelLoc);
                }
                else
                {
                    auto controlBox = qobject_cast<ControlGroupBox*>(ele);
                    auto objGroupBox = qobject_cast<ControlGroupBox*>(control);
                    if (objGroupBox && controlBox)
                    {
                        QList<PanelWidgetBase*> panelList;
                        controlBox->getPanelList(panelList);
                        if (controlBox->getGroupboxLayoutType() == 1)
                        {
                            std::sort(panelList.begin(), panelList.end(), [=](PanelWidgetBase* a1, PanelWidgetBase *a2){
                                return a1->mapToGlobal(QPoint(0,0)).y() < a2->mapToGlobal(QPoint(0,0)).y();
                            });
                        }
                        if (controlBox->getGroupboxLayoutType() == 2)
                        {
                            std::sort(panelList.begin(), panelList.end(), [=](PanelWidgetBase* a1, PanelWidgetBase *a2){
                                return a1->mapToGlobal(QPoint(0,0)).x() < a2->mapToGlobal(QPoint(0,0)).x();
                            });
                        }
                        QList<PanelWidgetBase*> innerModuleList;
                        for (auto& panel: panelList)
                        {
                            ItemType type = panel->getItemType();
                            PanelWidgetBase* childControl = addModuleToScene(int(type));
                            childControl->copyControl(panel);
                            innerModuleList.append(childControl);
                        }
                        objGroupBox->addModules(innerModuleList);
                    }
                }
            }
            limitControlPos(control);
        }
    });
}

void PanelView::convertControlType(PanelWidgetBase *control, ItemType type)
{
    switch(type)
    {
    case ItemType::AnalogGauge:
    {
        control = dynamic_cast<AnalogGauge*>(control);
        break;
    }
    case ItemType::TrackBar:
    {
        control = dynamic_cast<TrackBar*>(control);
        break;
    }
    case ItemType::RadioButton:
    {
        control = dynamic_cast<RadioButton*>(control);
        break;
    }
    case ItemType::CheckBox:
    {
        control = dynamic_cast<CheckBox*>(control);
        break;
    }
    case ItemType::SpinBox:
    {
        control = dynamic_cast<DoubleSpinBox*>(control);
        break;
    }
    case ItemType::Button:
    {
        control = dynamic_cast<Button*>(control);
        break;
    }
    case ItemType::GroupBox:
    {
        control = dynamic_cast<GroupBox*>(control);
        break;
    }
    case ItemType::ComboBox:
    {
        control = dynamic_cast<ComboBox*>(control);
        break;
    }
    case ItemType::Thermometer:
    {
        control = dynamic_cast<Thermometer*>(control);
        break;
    }
    case ItemType::ImageItem:
    {
        control = dynamic_cast<ImageItem*>(control);
        break;
    }
    case ItemType::TextEditor:
    {
        control = dynamic_cast<TextEditor*>(control);
        break;
    }
    case ItemType::Clock:
    {
        control = dynamic_cast<Clock*>(control);
        break;
    }
    case ItemType::LCD:
    {
        control = dynamic_cast<Lcd*>(control);
        break;
    }
    case ItemType::Picture:
    {
        control = dynamic_cast<Picture*>(control);
        break;
    }
    case ItemType::LED:
    {
        control = dynamic_cast<LEDButton*>(control);
        break;
    }
    case ItemType::ProgressBar:
    {
        control = dynamic_cast<ProgressBar*>(control);
        break;
    }
    case ItemType::ControlGroupBox:
    {
        control = dynamic_cast<ControlGroupBox*>(control);
        break;
    }
    case ItemType::VerticalTrackBar:
    {
        control = dynamic_cast<VerticalTrackBar*>(control);
        break;
    }
    default:
        break;
    }
}

void PanelView::setControlLayBottom(PanelWidgetBase *control)
{
    int minZValue{0};
    for(auto &moduleItem:this->getAllModule())
    {
        auto curItemZValue{moduleItem->zValue()};
        if(curItemZValue<minZValue)
        {
            minZValue=curItemZValue;
        }
    }
    control->setZValue(minZValue - 1);
    control->lower();
}

void PanelView::addNewControlGroupBox()
{
    ControlGroupBox* gb = new ControlGroupBox(this);
    gb->addControlToGroupBox(selectedFrames);
    gb->resize(dragRect.size());
    initConnect(gb);
    int minZValue{0};
    for(auto &moduleItem:this->getAllModule())
    {
        auto curItemZValue{moduleItem->zValue()};
        if(curItemZValue<minZValue)
        {
            minZValue=curItemZValue;
        }
    }
    gb->setZValue(minZValue - 1);
    gb->lower();
    gb->move(dragRect.topLeft());
    gb->show();
    isSelecting = false;
    selectedFrames.clear();
    hasSelection = false;
    update();
}

void PanelView::copyControls()
{
    m_LastCopyControls.clear();
    for(auto& ele : selectedFrames)
    {
        m_LastCopyControls.append(dynamic_cast<PanelWidgetBase*>(ele));
    }
}

void PanelView::addCopyControls(PanelWidgetBase *control)
{
    m_LastCopyControls.clear();
    m_LastCopyControls.append(control);
}

void PanelView::setLastClickControl(PanelWidgetBase *control)
{
    p_LastClickControl = control;
}

void PanelView::onRecvFieldValue(ServiceId serviceId, MethodId method, const QString &fieldName, const QByteArray &bytes,int status)
{
    Q_UNUSED(method);
    Q_UNUSED(bytes);
    Q_UNUSED(status);
    // 遍历 m_moduleList
    for (PanelWidgetBase* item : m_moduleList)
    {
        const signalInfo &sigInfo{item->getSigInfo()};
        if (sigInfo.m_fieldName == fieldName && sigInfo.m_serviceId == serviceId)
        {
            if (item->getComType() == component::Display)
                item->refreshSomeIpData();
        }
    }
}



