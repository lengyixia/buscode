#include "panelWidget/edge.h"
#include <QPainter>
#include <QGraphicsScene>
#include <cmath>

#include <QDebug>

Edge::Edge(PanelScene *scene, GraphicItem *startItem, GraphicItem *endItem)
    : scene(scene), start_item(startItem), end_item(endItem)
{
    gr_edge = new GraphicEdge(this);
    scene->addEdge(gr_edge);
    if (startItem != nullptr) {
        updatePositions();
    }
}

void Edge::store()
{
    scene->addEdge(gr_edge);
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << gr_edge->getDst() << gr_edge->getSrc();
    updatePositions();
}

void Edge::updatePositions()
{
//    if (!start_item) return;
//    float patch = start_item->getWidth() / 2;
//    QPointF src_pos = start_item->pos();
//    gr_edge->setSrc(src_pos.x() + patch, src_pos.y() + patch);
//    if (end_item != nullptr) {
//        QPointF end_pos = end_item->pos();
//        gr_edge->setDst(end_pos.x() + patch, end_pos.y() + patch);
//    } else {
//        gr_edge->setDst(src_pos.x() + patch, src_pos.y() + patch);
//    }
//    gr_edge->update();

    if (!start_item) return;
    QPointF src_pos = start_item->pos() + startOffset();
    gr_edge->setSrc(src_pos.x(), src_pos.y());
    if (end_item != nullptr) {
        QPointF end_pos = end_item->pos() + endOffset();
        gr_edge->setDst(end_pos.x(), end_pos.y());
    } else {
        gr_edge->setDst(src_pos.x(), src_pos.y());
    }
    gr_edge->update();
}

void Edge::removeFromCurrentItems()
{
    end_item = nullptr;
    start_item = nullptr;
}

void Edge::remove()
{
    removeFromCurrentItems();
    scene->removeEdge(gr_edge);
    delete gr_edge;
    gr_edge = nullptr;
}

void Edge::setStartPos(const QPointF &pos)
{
    gr_edge->setSrc(pos.x(),pos.y());
}

void Edge::setEndPos(const QPointF &pos)
{
    gr_edge->setDst(pos.x(),pos.y());
}

void Edge::setStartOffset(const QPointF &pos)
{
    start_Offset = pos;
}

void Edge::setEndOffset(const QPointF &pos)
{
    end_Offset = pos;
}

GraphicEdge::GraphicEdge(Edge *edgeWrap, QGraphicsItem *parent)
    : QGraphicsPathItem(parent), edge_wrap(edgeWrap), width(3.0), pos_src(0, 0), pos_dst(0, 0),
      m_pen(QColor("#000")), m_pen_dragging(QColor("#000")), m_mark_pen(Qt::green), m_mark_brush(Qt::SolidPattern) {
    m_pen.setWidthF(width);
    m_pen_dragging.setStyle(Qt::DashDotLine);
    m_pen_dragging.setWidthF(width);
    m_mark_pen.setWidthF(width);
    m_mark_brush.setColor(Qt::green);

    setFlag(QGraphicsItem::ItemIsSelectable);
    setZValue(2);
}

void GraphicEdge::setSrc(float x, float y) {
    pos_src = QPointF(x, y);
}

void GraphicEdge::setDst(float x, float y) {
    pos_dst = QPointF(x, y);
}

QPainterPath GraphicEdge::calcPath() const {
    //曲线
//    QPainterPath path(pos_src);
//    QPointF ctrl1((pos_src.x() + pos_dst.x()) / 2, pos_src.y());
//    QPointF ctrl2((pos_src.x() + pos_dst.x()) / 2, pos_dst.y());
//    path.cubicTo(ctrl1, ctrl2, pos_dst); // 使用三次贝塞尔曲线
//    return path;

    QPainterPath path(pos_src);
    path.lineTo(pos_dst);
    return path;
}

void GraphicEdge::drawArrow(QPainter *painter, QPointF start, QPointF end)
{
    const double arrowSize = 10.0;
    QLineF line(start, end);
    double angle = std::atan2(-line.dy(), line.dx());

    QPointF arrowP1 = end + QPointF(sin(angle + M_PI / 3) * arrowSize,
                                    cos(angle + M_PI / 3) * arrowSize);
    QPointF arrowP2 = end + QPointF(sin(angle + M_PI - M_PI / 3) * arrowSize,
                                    cos(angle + M_PI - M_PI / 3) * arrowSize);

    QPolygonF arrowHead;
    arrowHead << end << arrowP1 << arrowP2;

    painter->drawPolygon(arrowHead);
}

QRectF GraphicEdge::boundingRect() const {
    return shape().boundingRect();
}

QPainterPath GraphicEdge::shape() const {
    return calcPath();
}

void GraphicEdge::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    setPath(calcPath());
    QPainterPath path = this->path();
    if (edge_wrap->endItem() == nullptr) {
        painter->setPen(m_pen_dragging);
        painter->drawPath(path);
    } else {
        float x1 = pos_src.x();
        float y1 = pos_src.y();
        float x2 = pos_dst.x();
        float y2 = pos_dst.y();
        float radius = 5;    // marker radius
        float length = 70;   // marker length
        float k = atan2(y2 - y1, x2 - x1);
        float new_x = x2 - length * cos(k) - width;
        float new_y = y2 - length * sin(k) - width;

        painter->setPen(m_pen);
        painter->drawPath(path);

        painter->setPen(m_mark_pen);
        painter->setBrush(m_mark_brush);
        painter->drawEllipse(new_x, new_y, radius, radius);

//        painter->setPen(m_pen);
//        painter->drawPath(path);

//        QPointF src = pos_src;
//        QPointF dst = pos_dst;

//        QPointF middlePoint = path.pointAtPercent(0.5);

//        // 计算箭头方向
//        drawArrow(painter, src, middlePoint);
    }
}
