#include "PanelView.h"
#include"DropableGraphicsView.h"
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
#include"StaticText.h"
#include"PanelWidgetBase.h"
#include"GlobalDefine.h"
#include"periodicmsgreceiver.h"
#include"appmessagebox.h"
#include"Button.h"
#include"TextEditor.h"
#include"doublespinbox.h"
#include"TrackBar.h"
#include"projectobject.h"
#include"MediaPlayer.h"
#include"imageitem.h"
#include"radiobutton.h"
#include<QKeyEvent>
#include<QMouseEvent>
#include<QGraphicsScene>
#include<QGraphicsItem>
#include<QPainter>
#include<QProgressBar>
#include<QDebug>
#include<QDragEnterEvent>
#include<QMimeData>
#include"lasaLog.h"
PanelView::PanelView(QWidget *parent):QWidget(parent)
{
    setAcceptDrops(true);
    initUI();

    QVBoxLayout *layout = new QVBoxLayout(this);
    m_configWidget = new CanConfigurationWidget(Channel(Channel::CanChannel,"CAN-1"),m_periodicMessages,true,this);
    m_configWidget->hide();
    m_configWidget->hideSomeAction();
    m_configWidget->panelDisbale();
    layout->addWidget(m_configWidget);

    qApp->installEventFilter(this);

    //100ms刷新一次
    m_timer.setInterval(100);
    connect(&m_timer, &QTimer::timeout, this, &PanelView::processCachedData);

    //连接接收数据的信号
    connect(&AppSingleton<PeriodicMsgReceiver>::instance(),&PeriodicMsgReceiver::readyRead,
            this,&PanelView::onDataFrameReadyRead);
    //绑定bscore
    connect(&AppSingleton<BsCore>::instance(), &BsCore::regisetPanelFuc, this, &PanelView::regisetPanelFuc);
    connect(&AppSingleton<BsCore>::instance(), &BsCore::deleRegisteredPanelFunc, this, &PanelView::deleRegisteredPanelFunc);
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
    case (int)ItemType::StaticText:
    {
        auto item=new StaticText(this);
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
        auto item=new MediaPlayer(this);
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
            //待增加mediaplyer的修改...
        }

        const signalInfo &sigInfo = item->getSigInfo();

        // 跳过信号名为空的项
        if (sigInfo.m_sigName.isEmpty()) continue;

        const QString &vchnname = sigInfo.m_vname;
        const QString slotid = Utils::Base::formatHexNum(sigInfo.m_msgId);
        const QString &signame = sigInfo.m_sigName;

        auto chnIt = m_cacheMap.find(vchnname);
        if (chnIt != m_cacheMap.end())
        {
            const QMap<QString, std::shared_ptr<BusDataFrame>> &idMapCache = chnIt.value();

            auto idIt = idMapCache.find(slotid);
            if (idIt != idMapCache.end())
            {
                const std::shared_ptr<BusDataFrame> &busDataFrame = idIt.value();

                auto sigIt = busDataFrame->sigMap.find(signame);
                if (sigIt != busDataFrame->sigMap.end())
                {
                    const SigValueInfo &sigValueInfo = sigIt.value();
                    item->recvSignalValue(sigValueInfo);
                }
            }
        }
    }
}

void PanelView::initUI()
{
    //    setRenderHints(QPainter::Antialiasing
    //                   |QPainter::TextAntialiasing
    //                   | QPainter::SmoothPixmapTransform);
    //    setViewportUpdateMode(QGraphicsView::SmartViewportUpdate);
    //    setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    //    setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    //    setTransformationAnchor(AnchorViewCenter);
    //    setDragMode(RubberBandDrag);
    //    setSceneRect(rect());
}
void PanelView::dragEnterEvent(QDragEnterEvent *event)
{
    sabug<<parentWidget()->parentWidget()->windowTitle();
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
    if(addModuleToScene(moduleType))
    {
        event->acceptProposedAction();
    }
    event->accept();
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
     sabug<<sigValue;
    //信号修改
    if(!isRunning()) return;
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
sabug<<"value:"<<value;
sabug<<"rawValue:"<<rawValue;
    QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
    for(const auto &pmsg : CanPeriodicMessage::m_allCycleMessage)
    {
        if(pmsg->getChnName() == vName && pmsg->getId() == msgId)
        {
            sig->encode((uint8_t*)pmsg->getMessageRef().data(),rawValue);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateMsgModel(pmsg,true);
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
        m_configWidget->addMessage(chnName,id);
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
                m_configWidget->delesignal(chnName,id);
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
        m_configWidget->penelEnable();
    else
    {
        m_configWidget->panelDisbale();
        emit StopchangePicture();
    }
}

void PanelView::regisetPanelFuc(const QString &fucName, const QString &para, const QString &moduleName)
{
    //  para: "panel名" ，moduleName: "组件名"
    for(auto item : m_moduleList)
    {
        if(this->parentWidget()->parentWidget()->windowTitle() == para
                && item->getModuleName() == moduleName) //待实现获取窗口名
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

const QList<PanelWidgetBase *>& PanelView::getAllModule() const
{
    return m_moduleList;
}

void PanelView::startTimer(bool enable)
{
    if(enable)
    {
        m_running = true;
        bool hasTimer = false;
        m_timer.start();

        for (PanelWidgetBase* item : m_moduleList)
        {
            if(item->getItemType() == ItemType::Clock)
            {
                Clock* clockItem = dynamic_cast<Clock*>(item);
                if((clockItem != nullptr) && (ClockType::Timing == clockItem->getType()))
                {
                    clockItem->startFunc();
                    hasTimer = true;
                }
            }
        }
        if(!hasTimer)
            m_configWidget->penelEnable();
    }else
    {
        m_running = false;
        m_timer.stop();
        m_configWidget->panelDisbale();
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
        m_configWidget->show();
    }
    else
    {
        m_configWidget->hide();
        for(auto item : m_moduleList)
        {
            item->show();
        }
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
    if (event->type() == QEvent::Wheel) {
        QWheelEvent *wheelEvent = static_cast<QWheelEvent *>(event);
        if (wheelEvent->modifiers() == Qt::ControlModifier) {
            handleZoom(wheelEvent);
            return true;
        }
    }

    if (obj == this) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);

        if (event->type() == QEvent::MouseButtonPress) {
            if (mouseEvent->button() == Qt::LeftButton) {
                if (hasSelection && dragRect.contains(mouseEvent->pos())) {
                    // 如果虚线框已经存在并且点击在其内部，则开始拖动
                    isDragging = true;
                    setCursor(Qt::SizeAllCursor);
                    dragStart = mouseEvent->pos();
                    offset = dragStart - dragRect.topLeft();
                } else {
                    // 否则，开始新的选择框
                    isSelecting = true;
                    isDragging = false;
                    dragStart = mouseEvent->pos();
                    dragRect = QRect(dragStart, QSize());
                    update();
                }
            }
        } else if (event->type() == QEvent::MouseMove) {
            if (isDragging) {
                // 移动选择框
                QPoint newPos = mouseEvent->pos() - offset;
                QPoint delta = newPos - dragRect.topLeft();
                moveSelectedFrames(delta);
                dragRect.moveTopLeft(newPos);
                dragStart = mouseEvent->pos();  // 更新dragStart以便正确计算delta
                update();
            } else if (isSelecting) {
                dragRect = QRect(dragStart, mouseEvent->pos()).normalized();
                update();
            }

            // 更改光标形状
            if (isSelecting) {
                setCursor(Qt::CrossCursor);
            } else if (!isDragging) {
                unsetCursor();
            }

        } else if (event->type() == QEvent::MouseButtonRelease) {
            if (isDragging) {
                isDragging = false;
                unsetCursor();
            } else if (isSelecting) {
                handleSelection();
                isSelecting = false;
                hasSelection = !selectedFrames.isEmpty();  // 如果有选择到组件，则标记为已经有选择框
            } else if (!dragRect.contains(mouseEvent->pos())) {
                // 如果点击在虚线框外部，则取消选择
                hasSelection = false;
                selectedFrames.clear();
                update();
            }
            unsetCursor();
            update();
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

void PanelView::initConnect(PanelWidgetBase *widget)
{
    if (!m_moduleList.contains(widget))
    {
        m_moduleList.append(widget);
    }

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
                            m_configWidget->delesignal(vname,it.key());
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
}

void PanelView::handleZoom(QWheelEvent *event)
{
    // 获取滚轮滚动的方向
    int numDegrees = event->angleDelta().y() / 8;
    int numSteps = numDegrees / 15; // 一般滚轮每步15度

    // 根据滚轮方向放大或缩小
    double scaleFactor = 1.0 + numSteps * 0.1;

    for(auto item : m_moduleList)
    {
        item->resize(item->size() * scaleFactor);
    }
}

void PanelView::handleSelection()
{
    selectedFrames.clear();
    for(auto item : m_moduleList)
    {
        if (dragRect.intersects(item->geometry())) {
            selectedFrames.append(item);
            frameStartPos[item] = item->pos();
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

