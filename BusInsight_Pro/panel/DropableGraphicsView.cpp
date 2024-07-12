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
#include"panelWidget/clock.h"
#include"panelWidget/checkbox.h"
#include"panelWidget/radiobutton.h"
#include"AnalogGauge.h"
#include"ledbutton.h"
#include"StaticText.h"
#include"PanelWidgetBase.h"
#include"GlobalDefine.h"
#include"periodicmsgreceiver.h"
#include"appmessagebox.h"
#include"Button.h"
#include"TextEditor.h"
#include"spinbox.h"
#include"doublespinbox.h"
#include"TrackBar.h"
#include"projectobject.h"
#include<QKeyEvent>
#include<QMouseEvent>
#include<QGraphicsScene>
#include<QGraphicsItem>
#include<QPainter>
#include<QProgressBar>
#include<QDebug>

DropableGraphicsView::DropableGraphicsView(QGraphicsScene *scene, QWidget *parent)
    : QGraphicsView(scene, parent), mp_scene(scene), edge_enable(false), drag_edge(nullptr), drag_start_item(nullptr)
{
    setAcceptDrops(true);
    initUI();
    //setCursor(Qt::ArrowCursor);
    m_configWidget = new CanConfigurationWidget(Channel(Channel::CanChannel,"CAN-1"),m_periodicMessages,true,this);
    m_configWidget->hide();
    m_configWidget->panelDisbale();
    //100ms刷新一次
    m_timer.setInterval(100);
    connect(&m_timer, &QTimer::timeout, this, &DropableGraphicsView::processCachedData);

    //连接接收数据的信号
    connect(&AppSingleton<PeriodicMsgReceiver>::instance(),&PeriodicMsgReceiver::readyRead,this,&DropableGraphicsView::onDataFrameReadyRead);
}

DropableGraphicsView::DropableGraphicsView(QWidget *parent):DropableGraphicsView(new PanelScene,parent)
{
}

void DropableGraphicsView::initUI()
{
    setRenderHints(QPainter::Antialiasing
                   |QPainter::TextAntialiasing
                   | QPainter::SmoothPixmapTransform);
    setViewportUpdateMode(QGraphicsView::SmartViewportUpdate);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setTransformationAnchor(AnchorViewCenter);
    setDragMode(RubberBandDrag);
    setSceneRect(rect());
}

void DropableGraphicsView::addItem()
{
    //GaugeCar *widget = new GaugeCar();
    // 创建 QGraphicsProxyWidget 并将自定义 QWidget 设置为其子部件
    // GraphicsProxyWidget *proxyWidget = new GraphicsProxyWidget(mp_scene);
    //    proxyWidget->setWidget(widget);
    //proxyWidget->setPos(0,0);

    // 将 QGraphicsProxyWidget 添加到场景
    //static_cast<PanelScene *>(mp_scene.data())->addNode(proxyWidget);
}

void DropableGraphicsView::sendModuleValue(quint32 msgId, const QString &vName, const QString &sigName, const QString &sigValue)
{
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

void DropableGraphicsView::onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame> > &dataframes)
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

void DropableGraphicsView::processCachedData()
{
    // 遍历 ItemList
    for (PanelWidgetBase* item : ItemList)
    {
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
                    item->setvalue(sigValueInfo);
                }
            }
        }
    }
}

void DropableGraphicsView::sigSendBand(const QString &chnName, quint32 id,const QString &signalName)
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

void DropableGraphicsView::deleSigHasBand(const QString &chnName, quint32 id, const QString &signalName)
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

void DropableGraphicsView::StartSendData(bool mode)
{
    if(mode)
        m_configWidget->penelEnable();
    else
        m_configWidget->panelDisbale();
}

const QList<PanelWidgetBase *>& DropableGraphicsView::getAllModule() const
{
    return m_moduleList;
}

void DropableGraphicsView::startTimer(bool enable)
{
    if(enable)
    {
        m_running = true;
        m_timer.start();

        for (PanelWidgetBase* item : ItemList)
        {
            if(item->getItemType() == ItemType::Clock)
            {
                Clock* clockItem = dynamic_cast<Clock*>(item);
                if((clockItem != nullptr) && (ClockType::Timing == clockItem->getType()))
                {
                    clockItem->startFunc(true);
                    return;
                }
            }
        }
        m_configWidget->penelEnable();
    }else
    {
        m_running = false;
        m_timer.stop();

        for (PanelWidgetBase* item : ItemList)
        {
            if(item->getItemType() == ItemType::Clock)
            {
                Clock* clockItem = dynamic_cast<Clock*>(item);
                if(clockItem != nullptr && clockItem->getType() == ClockType::Timing)
                {
                    clockItem->startFunc(false);
                    return;
                }
            }
        }
        m_configWidget->panelDisbale();
    }
}

void DropableGraphicsView::mousePressEvent(QMouseEvent *event)
{
    auto curItem=itemAt(event->pos());
    if(curItem==nullptr)
    {
        // sabug<<"curItem==nullptr";
        return;
    }
    setItemZValue(curItem);
    QGraphicsView::mousePressEvent(event);
}

//释放时可能会返回线条，导致画线失败（jyq）
QGraphicsItem *DropableGraphicsView::getReleaseItemAtClick(QMouseEvent *event)
{
    QPoint pos = event->pos();
    QGraphicsItem *item = itemAt(pos);

    // 偏移量数组，分别向上、下、左、右偏移一个像素
    QPoint offsets[] =
    {
        QPoint(1, 0),
        QPoint(-1, 0),
        QPoint(0, 1),
        QPoint(0, -1)
    };

    // 如果当前位置找到的项目是线条，则尝试偏移位置
    for (const QPoint &offset : offsets)
    {
        if (!item || dynamic_cast<QGraphicsPathItem *>(item) != nullptr)
        {
            item = itemAt(pos + offset);
        } else
        {
            break;
        }
    }

    // 确保 item 不是线条并且是 GraphicsProxyWidget 或 GraphicItem
    while (item)
    {
        if (dynamic_cast<QGraphicsPathItem *>(item) == nullptr &&
                (dynamic_cast<GraphicsProxyWidget *>(item) != nullptr ||
                 dynamic_cast<GraphicItem *>(item) != nullptr))
        {
            return item;
        }
        // 如果是线条，尝试找到其父项，直到找到有效的父项或返回nullptr
        item = item->parentItem();
    }
    return nullptr;
}

QList<QGraphicsItem *> DropableGraphicsView::getItemsAtRubber()
{
    QRect area = rubberBandRect();
    return items(area);
}

void DropableGraphicsView::mouseMoveEvent(QMouseEvent *event)
{
    QGraphicsView::mouseMoveEvent(event);
}

void DropableGraphicsView::mouseReleaseEvent(QMouseEvent *event)
{
    if (edge_enable)
    {
        edge_enable = false;
        auto *item = getReleaseItemAtClick(event);

        QPointF clickPos = mapToScene(event->pos());

        // 寻找 GraphicsProxyWidget 或 GraphicItem
        QGraphicsItem *targetItem = nullptr;
        QGraphicsItem *currentItem = item;
        while (currentItem != nullptr)
        {
            if (dynamic_cast<GraphicsProxyWidget *>(currentItem))
            {
                targetItem = currentItem;
                break;
            }
            if (dynamic_cast<GraphicItem *>(currentItem))
            {
                targetItem = currentItem;
                break;
            }
            currentItem = currentItem->parentItem();
        }
        if (targetItem && targetItem != drag_start_item)
        {
            edgeDragEnd(static_cast<GraphicItem *>(targetItem), clickPos);
        }
        else
        {
            drag_edge->remove();
            drag_edge = nullptr;
        }
    }
    else
    {
        QGraphicsView::mouseReleaseEvent(event);
    }
}

void DropableGraphicsView::dragEnterEvent(QDragEnterEvent *event)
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
    if(addModuleToScene(moduleType))
    {
        setItemZValue(m_lastNewItem);
        event->acceptProposedAction();
    }
    event->accept();
}

void DropableGraphicsView::dropEvent(QDropEvent *event)
{
    m_isDragEnter=false;
    event->acceptProposedAction();
    event->ignore();
}

void DropableGraphicsView::dragMoveEvent(QDragMoveEvent *event)
{
    if (m_lastNewItem==nullptr)
    {
        return event->ignore();
    }
    m_lastNewItem->setPos(mapToScene(event->pos()));
    event->acceptProposedAction();
}

void DropableGraphicsView::wheelEvent(QWheelEvent *event)
{
    if(m_isCtrlPressed)
    {
        int wheelValue = event->angleDelta().y();
        double ratio = (double)wheelValue / (double)1200 + 1;
        scale(ratio, ratio);
        event->accept();
    }
    else
    {
        return QGraphicsView::wheelEvent(event);
    }

}

void DropableGraphicsView::keyPressEvent(QKeyEvent *event)
{
    if(event->key()==Qt::Key_Control)
    {
        m_isCtrlPressed=true;
    }
}

void DropableGraphicsView::keyReleaseEvent(QKeyEvent *event)
{
    if(event->key()==Qt::Key_Control)
    {
        m_isCtrlPressed=false;
    }
}

void DropableGraphicsView::edgeDragStart(GraphicItem *item,QPointF clickPos)
{
    drag_start_item = item;

    QPointF itemPos = item->pos();
    QPointF offset = clickPos - itemPos;

    drag_edge = new Edge(static_cast<PanelScene *>(mp_scene.data()), drag_start_item, nullptr);
    drag_edge->setStartPos(clickPos);
    drag_edge->setStartOffset(offset);
}

void DropableGraphicsView::edgeDragEnd(GraphicItem *item,QPointF clickPos)
{
    Edge *new_edge = new Edge(static_cast<PanelScene *>(mp_scene.data()), drag_start_item, item);
    //存储结束偏移量
    QPointF offset = clickPos - item->pos();
    new_edge->setStartPos(drag_edge->startPos());
    new_edge->setStartOffset(drag_edge->startOffset());
    new_edge->setEndPos(clickPos);
    new_edge->setEndOffset(offset);
    new_edge->store();

    drag_edge->remove();
    drag_edge = nullptr;
}

void DropableGraphicsView::initConnect(PanelWidgetBase *widget)
{
    if (!ItemList.contains(widget))
    {
        ItemList.append(widget);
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

        for (auto it = ItemList.begin(); it != ItemList.end(); ++it)
        {
            if (*it == item)
            {
                ItemList.erase(it);
                break;
            }
        }

        m_moduleList.removeAll(widget);
        mp_scene->removeItem(mp_scene->focusItem());
    });

    connect(widget, &PanelWidgetBase::sigValueChanged, this, &DropableGraphicsView::sendModuleValue);
    connect(widget, &PanelWidgetBase::sigSendBand, this, &DropableGraphicsView::sigSendBand);
    connect(widget, &PanelWidgetBase::deleSigHasBand,this, &DropableGraphicsView::deleSigHasBand);
}

void DropableGraphicsView::setItemZValue(QGraphicsItem *item)
{
    qreal maxZValue=0;
    foreach(auto item,scene()->items())
    {
        if(item->zValue()>maxZValue)
        {
            maxZValue=item->zValue();
        }
    }
    item->setZValue(maxZValue+0.01);
}

PanelWidgetBase* DropableGraphicsView::addModuleToScene(const int &moduleType)
{
    switch (moduleType)
    {
    case (int)ItemType::ProgressBar:
    {
        auto item=new ProgressBar();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }

    case (int)ItemType::ComboBox:
    {
        auto item=new ComboBox();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }

    case (int)ItemType::LED:
    {
        auto item=new LEDButton();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }

    case (int)ItemType::GroupBox:
    {
        auto item=new GroupBox();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }


    case (int)ItemType::Picture:
    {
        auto item=new Picture();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }
    case (int)ItemType::LCD:
    {
        auto item=new Lcd();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }
    case (int)ItemType::AnalogGauge:
    {
        auto item=new AnalogGauge();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }
    case (int)ItemType::StaticText:
    {
        auto item=new StaticText();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }
    case (int)ItemType::Clock:
    {
        auto item=new Clock();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        connect(item,&PanelWidgetBase::StartSendData,this, &DropableGraphicsView::StartSendData);
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }

    case (int)ItemType::CheckBox:
    {
        auto item=new CheckBox();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }

    case (int)ItemType::RadioButton:
    {
        auto item=new RadioButton();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }
    case (int)ItemType::Button:
    {
        auto item=new Button();
        item->setEditMode(true);
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }
    case (int)ItemType::TextEditor:
    {
        auto item=new TextEditor();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }
    case (int)ItemType::SpinBox:
    {
        auto item=new SpinBox();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }
    case (int)ItemType::DoubleSpinBox:
    {
        auto item=new DoubleSpinBox();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }

        //    case (int)ItemType::Picture:
        //    {
        //        auto item=new Picture();
        //        m_lastNewItem = mp_scene->addWidget(item);
        //        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        //        m_lastNewItem->setZValue(0);
        //        initConnect(item);
        //        m_moduleList.append(item);
        //        return item;
        //        break;
        //    }
        //    case (int)ItemType::LCD:
        //    {
        //        auto item=new Lcd();
        //        m_lastNewItem = mp_scene->addWidget(item);
        //        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        //        initConnect(item);
        //        m_moduleList.append(item);
        //        return item;
        //        break;
        //    }
        //    case (int)ItemType::AnalogGauge:
        //    {
        //        auto item=new AnalogGauge();
        //        m_lastNewItem = mp_scene->addWidget(item);
        //        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        //        initConnect(item);
        //        m_moduleList.append(item);
        //        return item;
        //        break;
        //    }
        //    case (int)ItemType::StaticText:
        //    {
        //        auto item=new StaticText();
        //        m_lastNewItem = mp_scene->addWidget(item);
        //        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        //        initConnect(item);
        //        m_moduleList.append(item);
        //        return item;
        //        break;
        //    }
        //    case (int)ItemType::Clock:
        //    {
        //        auto item=new Clock();
        //        m_lastNewItem = mp_scene->addWidget(item);
        //        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        //        connect(item,&PanelWidgetBase::StartSendData,this, &DropableGraphicsView::StartSendData);
        //        initConnect(item);
        //        m_moduleList.append(item);
        //        return item;
        //        break;
        //    }

        //    case (int)ItemType::CheckBox:
        //    {
        //        auto item=new CheckBox();
        //        m_lastNewItem = mp_scene->addWidget(item);
        //        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        //        initConnect(item);
        //        m_moduleList.append(item);
        //        return item;
        //        break;
        //    }
        //    case (int)ItemType::Button:
        //    {
        //        auto item=new Button();
        //        item->setEditMode(true);
        //        m_lastNewItem = mp_scene->addWidget(item);
        //        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        //        initConnect(item);
        //        m_moduleList.append(item);
        //        return item;
        //        break;
        //    }
        //    case (int)ItemType::TextEditor:
        //    {
        //        auto item=new TextEditor();
        //        m_lastNewItem = mp_scene->addWidget(item);
        //        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        //        initConnect(item);
        //        m_moduleList.append(item);
        //        return item;
        //        break;
        //    }
        //    case (int)ItemType::SpinBox:
        //    {
        //        auto item=new SpinBox();
        //        m_lastNewItem = mp_scene->addWidget(item);
        //        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        //        initConnect(item);
        //        m_moduleList.append(item);
        //        return item;
        //        break;
        //    }
        //    case (int)ItemType::DoubleSpinBox:
        //    {
        //        auto item=new DoubleSpinBox();
        //        m_lastNewItem = mp_scene->addWidget(item);
        //        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        //        initConnect(item);
        //        m_moduleList.append(item);
        //        return item;
        //        break;
        //    }
    case (int)ItemType::TrackBar:
    {
        auto item=new TrackBar;
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        return item;
        break;
    }
    default:
    {
        return nullptr;
    }

    }
}

