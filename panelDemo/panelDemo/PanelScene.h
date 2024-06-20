#ifndef GRAPHICSCENE_H
#define GRAPHICSCENE_H

#include "panelWidget/edge.h"
#include <QGraphicsScene>
#include <QColor>
#include <QPen>

class GraphicEdge;

class PanelScene : public QGraphicsScene {
    Q_OBJECT

public:
    PanelScene(QObject *parent = nullptr);
    void addNode(QGraphicsItem *node);
    void removeNode(QGraphicsItem *node);
    void addEdge(GraphicEdge *edge);
    void removeEdge(GraphicEdge *edge);

protected:
    void drawBackground(QPainter *painter, const QRectF &rect) override;

private:
    int grid_size;
    int grid_squares;
    QColor _color_background;
    QColor _color_light;
    QColor _color_dark;
    QPen _pen_light;
    QPen _pen_dark;
    QList<QGraphicsItem *> nodes;
    QList<GraphicEdge *> edges;
};

#endif // GRAPHICSCENE_H
