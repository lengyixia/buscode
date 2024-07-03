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
#include"AnalogGauge.h"
#include"ledbutton.h"
#include"StaticText.h"
#include"PanelWidgetBase.h"
#include"GlobalDefine.h"
#include"periodicmsgreceiver.h"
#include"appmessagebox.h"
#include"Button.h"
#include"TextEditor.h"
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

    m_configWidget = new CanConfigurationWidget(Channel(Channel::CanChannel,"CAN-1"),m_periodicMessages,true,this);
    m_configWidget->hide();
    m_configWidget->panelDisbale();

    //100ms刷新一次
    m_timer.setInterval(100);
    connect(&m_timer, &QTimer::timeout, this, &DropableGraphicsView::processCachedData);
    m_timer.start();

    //连接接收数据的信号
    connect(&AppSingleton<PeriodicMsgReceiver>::instance(),&PeriodicMsgReceiver::readyRead,this,&DropableGraphicsView::onDataFrameReadyRead);
}

DropableGraphicsView::DropableGraphicsView(QWidget *parent):DropableGraphicsView(new PanelScene,parent)
{
}

void DropableGraphicsView::initUI()
{
    setRenderHints(QPainter::Antialiasing | QPainter::HighQualityAntialiasing |
                   QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setTransformationAnchor(AnchorUnderMouse);
    setDragMode(RubberBandDrag);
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

const QList<PanelWidgetBase *> &DropableGraphicsView::getAllPanelItems() const
{
    return ItemList;
}

void DropableGraphicsView::sendModuleValue(quint32 msgId, const QString &vName, const QString &sigName, const QString &sigValue)

{
    sabug<<"sigValue:"<<sigValue;
    //qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "change value test";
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

void DropableGraphicsView::onSignalBand(const QString &chnName,const QString &idstr,const QString &sigName, PanelWidgetBase *item)
{
    qDebug() << "m_formTable:" << m_formTable;

    if (!m_formTable.contains(chnName))
    {
        m_formTable.insert(chnName, QMap<QString, QMultiHash<QString, PanelWidgetBase*>>());
    }

    QMap<QString, QMultiHash<QString, PanelWidgetBase*>> &idMap = m_formTable[chnName];

    if (!idMap.contains(idstr))
    {
        idMap.insert(idstr, QMultiHash<QString, PanelWidgetBase*>());
    }

    QMultiHash<QString, PanelWidgetBase*> &multiHash = idMap[idstr];
    multiHash.insert(sigName, item);
}

void DropableGraphicsView::processCachedData()
{
    for (auto itForm = m_formTable.begin(); itForm != m_formTable.end(); ++itForm)
    {
        const QString &chnName = itForm.key();
        const QMap<QString, QMultiHash<QString, PanelWidgetBase*>> &idMapForm = itForm.value();

        // 检查 m_cacheMap 是否包含相同的通道
        if (m_cacheMap.contains(chnName))
        {
            const QMap<QString, std::shared_ptr<BusDataFrame>> &idMapCache = m_cacheMap[chnName];

            for (auto itIdForm = idMapForm.begin(); itIdForm != idMapForm.end(); ++itIdForm)
            {
                const QString &idStr = itIdForm.key();
                const QMultiHash<QString, PanelWidgetBase*> &multiHashForm = itIdForm.value();

                // 检查 m_cacheMap 是否包含相同的 ID
                if (idMapCache.contains(idStr))
                {
                    const std::shared_ptr<BusDataFrame> &busDataFrame = idMapCache[idStr];

                    // 遍历 multiHashForm 中的信号名
                    for (auto itSigForm = multiHashForm.begin(); itSigForm != multiHashForm.end(); ++itSigForm)
                    {
                        const QString &sigName = itSigForm.key();

                        // 查找 BusDataFrame 的 sigMap 中是否有对应的信号
                        if (busDataFrame->sigMap.contains(sigName))
                        {
                            const SigValueInfo &sigValueInfo = busDataFrame->sigMap[sigName];
                            itSigForm.value()->setvalue(sigValueInfo);
                        }
                    }
                }
            }
        }
    }
}

void DropableGraphicsView::mousePressEvent(QMouseEvent *event)
{
    auto curItem=itemAt(event->pos());
    if(curItem==nullptr)
    {
        return;
    }
    qreal maxZValue=0;
    foreach(auto item,scene()->items(rect()))
    {
        if(item->zValue()>maxZValue)
        {
            maxZValue=item->zValue();
        }
    }
    curItem->setZValue(maxZValue+0.01);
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
    switch (moduleType)
    {
    case (int)ItemType::ProgressBar:
    {
        auto item=new ProgressBar();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }

    case (int)ItemType::ComboBox:
    {
        auto item=new ComboBox();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }

    case (int)ItemType::LED:
    {
        auto item=new LEDButton();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }

    case (int)ItemType::GroupBox:
    {
        auto item=new GroupBox();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }

    case (int)ItemType::Picture:
    {
        auto item=new Picture();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }
    case (int)ItemType::LCD:
    {
        auto item=new Lcd();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }
    case (int)ItemType::AnalogGauge:
    {
        auto item=new AnalogGauge();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }
    case (int)ItemType::StaticText:
    {
        auto item=new StaticText();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }
    case (int)ItemType::Clock:
    {
        auto item=new Clock();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }

        case (int)ItemType::CheckBox:
        {
            auto item=new CheckBox();
            m_lastNewItem = mp_scene->addWidget(item);
            m_lastNewItem->setPos(mapToScene(QCursor::pos()));
            initConnect(item);
            m_moduleList.append(item);
            event->acceptProposedAction();
            break;
        }
    case (int)ItemType::Button:
    {
        auto item=new Button();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }
    case (int)ItemType::TextEditor:
    {
        auto item=new TextEditor();
        m_lastNewItem = mp_scene->addWidget(item);
        m_lastNewItem->setPos(mapToScene(QCursor::pos()));
        initConnect(item);
        m_moduleList.append(item);
        event->acceptProposedAction();
        break;
    }


    default:
    {
        sawarn<<"unknow type.";
    }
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
    connect(widget,&PanelWidgetBase::sigRemoveItem,[&](PanelWidgetBase *item)
    {
        for (auto it = m_formTable.begin(); it != m_formTable.end(); ++it) {

            QMap<QString, QMultiHash<QString, PanelWidgetBase*>> &idMap = it.value();
            for (auto idIt = idMap.begin(); idIt != idMap.end(); ++idIt) {
                QMultiHash<QString, PanelWidgetBase*> &multiHash = idIt.value();


                // 查找并移除每个 QMultiHash 中的 item
                for (auto multiHashIt = multiHash.begin(); multiHashIt != multiHash.end();) {
                    if (multiHashIt.value() == item) {
                        // 移除 item
                        multiHashIt = multiHash.erase(multiHashIt);
                    } else {
                        ++multiHashIt;
                    }
                }
                // 如果多重哈希表（信号，组件）已经为空，移除 ID 层级的条目
                if (multiHash.isEmpty()) {
                    idIt = idMap.erase(idIt);
                } else {
                    ++idIt;
                }

                if(idMap.isEmpty()) break;
            }
            // 如果 ID 层级的表已经为空，移除频道层级的条目
            if (idMap.isEmpty()) {
                it = m_formTable.erase(it);
            } else {
                ++it;
            }

            if(m_formTable.isEmpty()) break;
        }
        m_moduleList.removeAll(widget);
        mp_scene->removeItem(mp_scene->focusItem());
        sabug<<"m_formTable:"<<m_formTable;
    });

    connect(widget, &PanelWidgetBase::sigValueChanged, this, &DropableGraphicsView::sendModuleValue);
    connect(widget, &PanelWidgetBase::signalBand, this, &DropableGraphicsView::onSignalBand);
}
