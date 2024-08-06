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
#include"canconfigurationwidget.h"
#include"canperiodicmessage.h"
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

PanelView::PanelView(QWidget *parent):QWidget(parent)
{
    setAcceptDrops(true);

    //100ms刷新一次
    m_timer.setInterval(50);
    connect(&m_timer, &QTimer::timeout, this, &PanelView::processCachedData);

    //连接接收数据的信号
    connect(pMsgReciever,&PeriodicMsgReceiver::readyRead,this,&PanelView::onDataFrameReadyRead);

    //绑定bscore
    connect(&AppSingleton<BsCore>::instance(), &BsCore::regisetPanelFuc, this, &PanelView::regisetPanelFuc);
    connect(&AppSingleton<BsCore>::instance(), &BsCore::deleRegisteredPanelFunc, this, &PanelView::deleRegisteredPanelFunc);

    vscrollbar = new QScrollBar(Qt::Vertical, this);
    vscrollbar->setRange(0, 100);

    hscrollbar = new QScrollBar(Qt::Horizontal, this);
    hscrollbar->setRange(0, 100);
    connect(hscrollbar, &QScrollBar::valueChanged, this, &PanelView::valueChangedHScrollBar);
}

PanelView::~PanelView()
{
    if(m_type == msgType::canMsg)
        m_configWidget->panelDisbale();
    else
        m_FlexconfigWidget->panelDisbale();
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

void PanelView::processCachedData()
{
    // 遍历 m_moduleList
    for (PanelWidgetBase* item : m_moduleList)
    {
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

    auto moduleType=event->mimeData()->text().toInt();
    if (moduleType==0)
    {
        event->ignore();
        return;
    }
    m_isDragEnter=true;
    auto item=addModuleToScene(moduleType);
    setModuleZValue(item);
    if(item->getItemType()==ItemType::MediaPlayer)
    {
        QTimer::singleShot(50,[&](){lower();});//创建就是最上层
        QTimer::singleShot(100,[&](){raise();});//创建就是最上层
    }
    if(item)
    {
        item->installEventFilter(this);
        event->acceptProposedAction();
    }
    event->accept();
}

void PanelView::dragLeaveEvent(QDragLeaveEvent *event)
{
    if(m_lastNewItem!=nullptr)
    {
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
    event->acceptProposedAction();
    event->ignore();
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
    QWidget::dragMoveEvent(event);
}

void PanelView::sendModuleValue(quint32 msgId, const QString &vName, const QString &sigName, const QString &sigValue)
{
    //信号修改
//    if(!isRunning()) return;

    if(m_type == msgType::canMsg)
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(vName);
        if(!network) return;
        auto sig = network->findSignalByName(sigName);
        if(!sig) return;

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
    }else if(m_type == msgType::FlexMsg)
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(vName);
        if(!network) return;
        auto [sig, frame] = network->findSignalAndFrameByName(sigName);
        if(!sig)
             return;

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
        }
    }
}

void PanelView::onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame> > &dataframes)
{
    for (const auto& frame : dataframes)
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

void PanelView::sigSendBand(const QString &chnName, quint32 id,const QString &signalName)
{
    if(!m_signal.contains(chnName))
    {
        m_signal.insert(chnName, QMap<quint32,QList<QString>>());
    }

    if(!m_signal[chnName].contains(id))
    {
        m_signal[chnName].insert(id,QList<QString>());
        if(m_type == msgType::canMsg)
        {
            m_configWidget->addMessage(chnName,id);
        }
        else if(m_type == msgType::FlexMsg)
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

            m_FlexconfigWidget->addMessage(chnName, FibexFrameKey(framePtr->m_slotId, framePtr->m_baseCycle, framePtr->m_cycleRepetition));
        }
    }
    m_signal[chnName][id].append(signalName);
}

void PanelView::deleSigHasBand(const QString &chnName, quint32 id, const QString &signalName)
{
    if (m_signal.contains(chnName))
    {
        if (m_signal[chnName].contains(id))
        {
            m_signal[chnName][id].removeOne(signalName);

            // 如果信号列表为空，删除该 id
            if (m_signal[chnName][id].isEmpty())
            {
                m_signal[chnName].remove(id);

                if(m_type == msgType::canMsg)
                    m_configWidget->delesignal(chnName,id);
                else if(m_type == msgType::FlexMsg)
                    m_FlexconfigWidget->delesignal(chnName,id,signalName);
            }

            // 如果没有更多的 id，删除该 chnName
            if (m_signal[chnName].isEmpty())
            {
                m_signal.remove(chnName);
            }
        }
    }
}

void PanelView::StartSendData(bool mode)
{
    if(mode)
    {
        if(m_type == msgType::canMsg)
            m_configWidget->penelEnable();
        else if(m_type == msgType::FlexMsg)
            m_FlexconfigWidget->panelEnable();

    }
    else
    {
        if(m_type == msgType::canMsg)
            m_configWidget->panelDisbale();
        else if(m_type == msgType::FlexMsg)
            m_FlexconfigWidget->panelDisbale();
        emit StopchangePicture();
    }
}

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

void PanelView::valueChangedVScrollBar(int value)
{
    int delta = value - vscrollbar_previous_value;
    for(auto item : m_moduleList)
    {
        item->move(item->x(), item->y() - delta);
    }
    vscrollbar_previous_value = value;
}

void PanelView::valueChangedHScrollBar(int value)
{
    int delta = value - hscrollbar_previous_value;
    for(auto item : m_moduleList)
    {
        item->move(item->x() - delta, item->y());
    }
    hscrollbar_previous_value = value;
}

void PanelView::resizeEvent(QResizeEvent *event)
{
    QSize qsize = event->size();
    // 滚动条宽高都为20
    vscrollbar->setGeometry(qsize.width() - 20, 0, 20, qsize.height() - 20);
    hscrollbar->setGeometry(0, qsize.height() - 20, qsize.width() - 20, 20);

    // 更新滚动条的范围
    updateScrollBarRanges();
}

const QList<PanelWidgetBase *>& PanelView::getAllModule() const
{
    return m_moduleList;
}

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
            if(m_type == msgType::canMsg)
                m_configWidget->penelEnable();
            else if(m_type == msgType::FlexMsg)
                m_FlexconfigWidget->panelEnable();
        }
    }else
    {
        m_running = false;
        m_timer.stop();
        if(m_type == msgType::canMsg)
            m_configWidget->panelDisbale();
        else if(m_type == msgType::FlexMsg)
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
                        clockItem->timerStop();
                }
            }
        }
    }
}

void PanelView::showDataSending(bool state)
{
    if(state)
    {
        for(auto item : m_moduleList)
        {
            item->hide();
        }
        if(m_type == msgType::canMsg)
            m_configWidget->show();
        else if(m_type == msgType::FlexMsg)
            m_FlexconfigWidget->show();
    }
    else
    {
        if(m_type == msgType::canMsg)
            m_configWidget->hide();
        else if(m_type == msgType::FlexMsg)
            m_FlexconfigWidget->hide();

        for(auto item : m_moduleList)
        {
            item->show();
        }
    }
}

void PanelView::processSignal(const signalInfo &sigInfo, PanelWidgetBase *item)
{
    const QString &vchnname = sigInfo.m_vname;
    const QString slotid = Utils::Base::formatHexNum(sigInfo.m_msgId);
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
            auto sigIt = foundValue->sigMap.find(signame);
            if (sigIt != foundValue->sigMap.end())
            {
                const SigValueInfo &sigValueInfo = sigIt.value();
                item->recvSignalValue(sigValueInfo,signame);
            }
        }

//        auto idIt = idMapCache.find(slotid);
//        if (idIt != idMapCache.end())
//        {
//            const std::shared_ptr<BusDataFrame> &busDataFrame = idIt.value();

//            auto sigIt = busDataFrame->sigMap.find(signame);
//            if (sigIt != busDataFrame->sigMap.end())
//            {
//                const SigValueInfo &sigValueInfo = sigIt.value();
//                item->recvSignalValue(sigValueInfo,signame);
//            }
//        }
    }
}

void PanelView::wheelEvent(QWheelEvent *event)
{
    //    if(m_isCtrlPressed)
    //    {
    //        int wheelValue = event->angleDelta().y();
    //        double ratio = (double)wheelValue / (double)1200 + 1;
    //        scale(ratio, ratio);
    //        event->accept();
    //    }
    //    else
    //    {
    //        return QWidget::wheelEvent(event);
    //    }
    QWidget::wheelEvent(event);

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
    if(!m_running)
    {
        if (event->type() == QEvent::Wheel)
        {
            QWheelEvent *wheelEvent = static_cast<QWheelEvent *>(event);
            QPoint globalPos = wheelEvent->globalPos();
            QPoint localPos = this->mapFromGlobal(globalPos);

            if (this->rect().contains(localPos) && QApplication::widgetAt(globalPos) == this)
            {
                if (wheelEvent->modifiers() == Qt::ControlModifier)
                {
                    handleZoom(wheelEvent);
                    return true;
                }
                else
                {
                    int delta = wheelEvent->angleDelta().y();
                    if (wheelEvent->modifiers() == Qt::ShiftModifier)
                    {
                        // 水平滚动
                        int newHValue = hscrollbar->value() - delta;
                        hscrollbar->setValue(newHValue);
                    }
                    else
                    {
                        // 垂直滚动
                        int newVValue = vscrollbar->value() - delta;
                        vscrollbar->setValue(newVValue);
                    }
                    return true;
                }
            }
        }

        if (obj == this) {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);

            if (event->type() == QEvent::MouseButtonPress) {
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
                QMouseEvent* e= static_cast<QMouseEvent*>(event);
                 if(e->button()==Qt::RightButton)
                 {
                     auto pos=e->pos();
                     getItemUnderCursor(pos);
                 }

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
    QWidget::paintEvent(event);
    if (isSelecting || hasSelection) {
        QPainter painter(this);
        painter.setPen(Qt::DashLine);
        painter.drawRect(dragRect);
    }
}

void PanelView::setMsgtype(msgType type)
{
    m_type = type;
    layout = new QVBoxLayout(this);
    if(m_type == msgType::canMsg)
    {
        m_configWidget = new CanConfigurationWidget(Channel(Channel::CanChannel,"CAN-1"),m_periodicMessages,true,this);
        m_configWidget->hide();
        m_configWidget->hideSomeAction();
        m_configWidget->panelDisbale();
        layout->addWidget(m_configWidget);
    }else if(m_type == msgType::FlexMsg)
    {
        m_FlexconfigWidget = new FxrConfigurationWidget(Channel(Channel::FxrChannel,"FlexRay-1"),m_flexPeriodicMessages,false,this);
        m_FlexconfigWidget->hide();
        m_FlexconfigWidget->hideSomeAction();
        m_FlexconfigWidget->panelDisbale();
        layout->addWidget(m_FlexconfigWidget);
    }

    qApp->installEventFilter(this);
}

const QList<PanelWidgetBase *> &PanelView::getModuleUnderCursor()
{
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

void PanelView::initConnect(PanelWidgetBase *widget)
{
    if (!m_moduleList.contains(widget))
    {
        m_moduleList.append(widget);
    }

    //设置Msg是CAN或者Flexray类型
    widget->setMsgTYpe(m_type);

    connect(widget,&PanelWidgetBase::sigRemoveItem,[&](PanelWidgetBase *item)
    {
        if(item->getComType() == component::SendData)
        {
            QString vname = item->getSigInfo().m_vname;
            QString signame = item->getSigInfo().m_sigName;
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
                            if(m_type == msgType::canMsg)
                                m_configWidget->delesignal(vname,it.key());
                            else if(m_type == msgType::FlexMsg)
                                m_FlexconfigWidget->delesignal(vname,it.key(),signame);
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
        }
        m_moduleList.removeAll(item);
        //mp_scene->removeItem(mp_scene->focusItem());
    });

    connect(widget, &PanelWidgetBase::sigValueChanged, this, &PanelView::sendModuleValue);
    connect(widget, &PanelWidgetBase::sigSendBand, this, &PanelView::sigSendBand);
    connect(widget, &PanelWidgetBase::deleSigHasBand,this, &PanelView::deleSigHasBand);
    widget->raise();
}

void PanelView::handleZoom(QWheelEvent *event)
{   
    // 获取滚轮滚动的方向
    int numDegrees = event->angleDelta().y() / 8;
    int numSteps = numDegrees / 15; // 一般滚轮每步15度

    // 计算缩放比例
    double scaleFactor = 1.0 + numSteps * 0.1;
    double newScaleFactor = currentScaleFactor * scaleFactor;

    // 限制最小和最大缩放比例
    if (newScaleFactor < minScaleFactor) {
        scaleFactor = minScaleFactor / currentScaleFactor;
        newScaleFactor = minScaleFactor;
    } else if (newScaleFactor > maxScaleFactor) {
        scaleFactor = maxScaleFactor / currentScaleFactor;
        newScaleFactor = maxScaleFactor;
    }

    QPointF cursorPos = event->pos();

    for(auto item : m_moduleList)
    {
        // 获取相对于item的鼠标位置
        QPointF relativePos = item->mapFromParent(cursorPos.toPoint());

        // 缩放组件
        item->resize(item->size() * scaleFactor);

        // 计算缩放后的位置，使其保持相对于鼠标位置不变
        QPointF newRelativePos = relativePos * scaleFactor;
        QPointF offset = newRelativePos - relativePos;

        item->move(item->pos() - offset.toPoint());
    }

    // 更新当前缩放比例
    currentScaleFactor = newScaleFactor;

    // 更新滚动条的范围和当前值
    updateScrollBarRanges();

    // 调整滚动条的值，以适应新的组件大小
    vscrollbar->setValue(static_cast<int>(vscrollbar->value() * scaleFactor));
    hscrollbar->setValue(static_cast<int>(hscrollbar->value() * scaleFactor));
}

void PanelView::handleSelection()
{
    selectedFrames.clear();

    for(auto item : m_moduleList)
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

void PanelView::updateScrollBarRanges()
{
    // 计算所有组件的边界
    QRect boundingRect;
    for (auto item : m_moduleList)
    {
        QRect itemRect = item->geometry();
        itemRect.moveTopLeft(itemRect.topLeft() * currentScaleFactor);
        itemRect.setSize(itemRect.size() * currentScaleFactor);
        boundingRect = boundingRect.united(itemRect);
    }

        qDebug() << "boundingRect range : "<<boundingRect;
        qDebug() << "this : "<< this->height() << "  " << this->width();
    // 考虑到视图窗口的大小，调整滚动条的最大范围
    int vMaxRange = std::max(
        boundingRect.height() - this->height(),
        100
    ) + 20;
    int hMaxRange = std::max(
        boundingRect.width() - this->width(),
        100
    ) + 20;
    vscrollbar->setRange(0, vMaxRange);
    hscrollbar->setRange(0, hMaxRange);

    qDebug() << "vmaxrange : "<< vMaxRange;
    qDebug() << "hmaxrange : " << hMaxRange;

    // 根据缩放后的边界框和视图大小，计算滚动条的合适位置
    int vScrollPos = std::max(
        0,
        std::min(
            boundingRect.center().y() - this->height() / 2,
            vMaxRange
        )
    );
    int hScrollPos = std::max(
        0,
        std::min(
            boundingRect.center().x() - this->width() / 2,
            hMaxRange
        )
    );

    vscrollbar->setValue(vScrollPos);
    hscrollbar->setValue(hScrollPos);

    qDebug() << "vmaxrange : "<< vScrollPos;
    qDebug() << "hmaxrange : " << hScrollPos;
}

void PanelView::getItemUnderCursor(const QPoint &p)
{
    moduleUnderCursor.clear();
    for(auto item:m_moduleList)
    {
        auto pos=item->geometry();
        if(pos.contains(p))
        {
            moduleUnderCursor<<item;
        }
    }
}

