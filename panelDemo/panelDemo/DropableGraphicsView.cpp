#include "DropableGraphicsView.h"
#include"lasaLog.h"
#include"panelWidget/MoveableLabel.h"
#include <QKeyEvent>
#include <QMouseEvent>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QPainter>

DropableGraphicsView::DropableGraphicsView(QGraphicsScene *scene, QWidget *parent)
    : QGraphicsView(scene, parent), gr_scene(scene), edge_enable(false), drag_edge(nullptr), drag_start_item(nullptr)
{
    setAcceptDrops(true);
    initUI();
}

DropableGraphicsView::DropableGraphicsView(QWidget *parent):DropableGraphicsView(new PanelScene,parent)
  //    QGraphicsView( parent),
  //    gr_scene( new PanelScene()),
  //    edge_enable(false),
  //    drag_edge(nullptr),
  //    drag_start_item(nullptr)
{
    //    setAcceptDrops(true);
    //    initUI();
}

void DropableGraphicsView::initUI() {
    setRenderHints(QPainter::Antialiasing | QPainter::HighQualityAntialiasing |
                   QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setTransformationAnchor(AnchorUnderMouse);
    setDragMode(RubberBandDrag);
}

//void DropableGraphicsView::addItem()
//{
//    GraphicItem *item = new GraphicItem(gr_scene);
//    item->setPos(0, 0);
//    static_cast<PanelScene *>(gr_scene)->addNode(item);
//}

void DropableGraphicsView::addItem()
{
    //    GraphicDashboardItem *item = new GraphicDashboardItem(gr_scene);
    //    item->setPos(0, 0);
    //    static_cast<PanelScene *>(gr_scene)->addNode(item);
    GaugeCar *widget = new GaugeCar();
    // 创建 QGraphicsProxyWidget 并将自定义 QWidget 设置为其子部件
    GraphicsProxyWidget *proxyWidget = new GraphicsProxyWidget(gr_scene);
    proxyWidget->setWidget(widget);
    proxyWidget->setPos(0,0);

    // 将 QGraphicsProxyWidget 添加到场景
    static_cast<PanelScene *>(gr_scene)->addNode(proxyWidget);
}

void DropableGraphicsView::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_N) {
        GraphicItem *item = new GraphicItem(gr_scene);
        item->setPos(0, 0);
        static_cast<PanelScene *>(gr_scene)->addNode(item);
    }
    if (event->key() == Qt::Key_E) {
        edge_enable = !edge_enable;
    }
}

//void DropableGraphicsView::mousePressEvent(QMouseEvent *event)
//{
//    QGraphicsItem *item = getItemAtClick(event);
//    QPointF clickPos = mapToScene(event->pos());
//    if (event->button() == Qt::RightButton)
//    {
//        if (dynamic_cast<GraphicItem *>(item))
//        {
//            static_cast<PanelScene *>(gr_scene)->removeNode(static_cast<GraphicItem *>(item));
//        }
//    } else if (edge_enable)
//    {
//        if (dynamic_cast<GraphicsProxyWidget *>(item) || dynamic_cast<GraphicItem *>(item))
//        {
//            edgeDragStart(static_cast<GraphicItem *>(item),clickPos);
//        }
//    } else
//    {
//        QGraphicsView::mousePressEvent(event);
//    }
//}

QGraphicsItem *DropableGraphicsView::getItemAtClick(QMouseEvent *event) {
    QPoint pos = event->pos();
    return itemAt(pos);
}

//释放时可能会返回线条，导致画线失败（jyq）
QGraphicsItem *DropableGraphicsView::getReleaseItemAtClick(QMouseEvent *event)
{
    QPoint pos = event->pos();
    QGraphicsItem *item = itemAt(pos);

    // 偏移量数组，分别向上、下、左、右偏移一个像素
    QPoint offsets[] = {
        QPoint(1, 0),
        QPoint(-1, 0),
        QPoint(0, 1),
        QPoint(0, -1)
    };

    // 如果当前位置找到的项目是线条，则尝试偏移位置
    for (const QPoint &offset : offsets) {
        if (!item || dynamic_cast<QGraphicsPathItem *>(item) != nullptr) {
            item = itemAt(pos + offset);
        } else {
            break;
        }
    }

    // 确保 item 不是线条并且是 GraphicsProxyWidget 或 GraphicItem
    while (item) {
        if (dynamic_cast<QGraphicsPathItem *>(item) == nullptr &&
                (dynamic_cast<GraphicsProxyWidget *>(item) != nullptr ||
                 dynamic_cast<GraphicItem *>(item) != nullptr)) {
            return item;
        }
        // 如果是线条，尝试找到其父项，直到找到有效的父项或返回nullptr
        item = item->parentItem();
    }
    return nullptr;
}

QList<QGraphicsItem *> DropableGraphicsView::getItemsAtRubber() {
    QRect area = rubberBandRect();
    return items(area);
}

void DropableGraphicsView::mouseMoveEvent(QMouseEvent *event) {
    QPoint pos = event->pos();
    if (edge_enable && drag_edge != nullptr) {
        QPointF sc_pos = mapToScene(pos);
        drag_edge->gr_edge->setDst(sc_pos.x(), sc_pos.y());
        drag_edge->gr_edge->update();
    }
    QGraphicsView::mouseMoveEvent(event);
}

void DropableGraphicsView::mouseReleaseEvent(QMouseEvent *event) {
    if (edge_enable) {
        edge_enable = false;
        auto *item = getReleaseItemAtClick(event);

        QPointF clickPos = mapToScene(event->pos());

        // 寻找 GraphicsProxyWidget 或 GraphicItem
        QGraphicsItem *targetItem = nullptr;
        QGraphicsItem *currentItem = item;
        while (currentItem != nullptr) {
            if (dynamic_cast<GraphicsProxyWidget *>(currentItem)) {
                targetItem = currentItem;
                break;
            }
            if (dynamic_cast<GraphicItem *>(currentItem)) {
                targetItem = currentItem;
                break;
            }
            currentItem = currentItem->parentItem();
        }
        if (targetItem && targetItem != drag_start_item) {
            edgeDragEnd(static_cast<GraphicItem *>(targetItem), clickPos);
        } else {
            drag_edge->remove();
            drag_edge = nullptr;
        }
    } else {
        QGraphicsView::mouseReleaseEvent(event);
    }
}

void DropableGraphicsView::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasText())
    {
        event->acceptProposedAction();
    }

}

void DropableGraphicsView::dropEvent(QDropEvent *event)
{
    qDebug()<<"dropEvent";
    if (event->mimeData()->text() == "Custom Item")
    {
        QPointF pos = mapToScene(event->pos());
        GraphicDashboardItem *item = new GraphicDashboardItem(gr_scene);
        item->setPos(pos);
        static_cast<PanelScene *>(gr_scene)->addNode(item);
        event->acceptProposedAction();
    }
    else if (event->mimeData()->text() == "Custom picture")
    {
        QPointF pos = mapToScene(event->pos());
        GraphicItem *item = new GraphicItem(gr_scene);
        item->setPos(pos);
        static_cast<PanelScene *>(gr_scene)->addNode(item);

        event->acceptProposedAction();
    }
    else if (event->mimeData()->text() == "test picture")
    {
        QPointF pos = mapToScene(event->pos());

        // 创建 QGraphicsProxyWidget 并将自定义 QWidget 设置为其子部件
        CustomGraphicsProxyWidget *proxyWidget = new CustomGraphicsProxyWidget(gr_scene);
        proxyWidget->setPos(pos);

        // 将 QGraphicsProxyWidget 添加到场景
        static_cast<PanelScene *>(gr_scene)->addNode(proxyWidget);

        event->acceptProposedAction();
    }
    else
    {
        QPointF pos = mapToScene(event->pos());
        // 创建 QGraphicsProxyWidget 并将自定义 QWidget 设置为其子部件
        auto item=new MoveableLabel(event->mimeData()->text());
        item->setStyleSheet("background-color: rgb(85, 255, 255);");
        item->resize(100,100);
        auto proxyWidget = gr_scene->addWidget(item);
        proxyWidget->setPos(pos);

        event->acceptProposedAction();

        //        QPointF pos = mapToScene(event->pos());
        //        // 创建 QGraphicsProxyWidget 并将自定义 QWidget 设置为其子部件
        //        CustomGraphicsProxyWidget *proxyWidget = new CustomGraphicsProxyWidget(gr_scene);
        //        proxyWidget->setPos(pos);
        //        // 将 QGraphicsProxyWidget 添加到场景
        //        static_cast<PanelScene *>(gr_scene)->addNode(proxyWidget);
        //        event->acceptProposedAction();
    }
}

void DropableGraphicsView::dragMoveEvent(QDragMoveEvent *event)
{
    if (event->mimeData()->hasText() && event->mimeData()->text() == "CustomItem") {
        event->acceptProposedAction();
    }
}

void DropableGraphicsView::dragLeaveEvent(QDragLeaveEvent *event)
{
    QGraphicsView::dragLeaveEvent(event);
}

void DropableGraphicsView::edgeDragStart(GraphicItem *item,QPointF clickPos) {
    drag_start_item = item;

    QPointF itemPos = item->pos();
    QPointF offset = clickPos - itemPos;

    drag_edge = new Edge(static_cast<PanelScene *>(gr_scene), drag_start_item, nullptr);
    drag_edge->setStartPos(clickPos);
    drag_edge->setStartOffset(offset);
}

void DropableGraphicsView::edgeDragEnd(GraphicItem *item,QPointF clickPos) {
    Edge *new_edge = new Edge(static_cast<PanelScene *>(gr_scene), drag_start_item, item);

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
