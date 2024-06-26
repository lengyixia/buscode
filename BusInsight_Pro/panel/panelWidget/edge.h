#ifndef EDGE_H
#define EDGE_H

#include <QGraphicsPathItem>
#include <QPen>
#include "pixtiem.h"
#include "panel/PanelScene.h"

class GraphicEdge;
class GraphicItem;
class PanelScene;

class Edge
{
public:
    explicit Edge(PanelScene *scene, GraphicItem *startItem, GraphicItem *endItem);
    void store();
    void updatePositions();
    void remove();

    void setStartPos(const QPointF &pos);
    void setEndPos(const QPointF &pos);
    void setStartOffset(const QPointF &pos);
    void setEndOffset(const QPointF &pos);

    QPointF startPos(){ return start_Pos; }
    QPointF endtPos(){ return end_Pos; }
    QPointF startOffset(){ return start_Offset; }
    QPointF endOffset(){ return end_Offset; }

    GraphicItem *startItem() const { return start_item; }
    GraphicItem *endItem() const { return end_item; }
    GraphicEdge *gr_edge;

private:
    void removeFromCurrentItems();
    PanelScene *scene;
    GraphicItem *start_item;
    GraphicItem *end_item;
    QPointF start_Pos;
    QPointF end_Pos;
    QPointF start_Offset;
    QPointF end_Offset;

};

class GraphicEdge : public QGraphicsPathItem {
public:
    GraphicEdge(Edge *edgeWrap, QGraphicsItem *parent = nullptr);
    void setSrc(float x, float y);
    void setDst(float x, float y);
    QPainterPath calcPath() const;
    QPointF getSrc(){ return pos_src; }
    QPointF getDst(){ return pos_dst; }
    Edge* getEdge(){ return edge_wrap; }

    void drawArrow(QPainter *painter, QPointF start, QPointF end);

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;
    QRectF boundingRect() const override;
    QPainterPath shape() const override;

private:
    Edge *edge_wrap;
    float width=3.0;
    QPointF pos_src=QPointF(0,0);
    QPointF pos_dst=QPointF(0,0);
    QPen m_pen=QColor("#000");
    QPen m_pen_dragging=QColor("#000");
    QPen m_mark_pen=QPen(Qt::green);
    QBrush m_mark_brush=QBrush(Qt::SolidPattern);
};

#endif // EDGE_H
