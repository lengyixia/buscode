#pragma once
#include "panelWidget/edge.h"
#include <QGraphicsScene>
#include <QColor>
#include <QPen>
class GraphicEdge;

class PanelScene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit PanelScene(QObject *parent = nullptr);
    void addNode(QGraphicsItem *node);
    void removeNode(QGraphicsItem *node);
    void addEdge(GraphicEdge *edge);
    void removeEdge(GraphicEdge *edge);


private:
    QList<QGraphicsItem *> nodes;
    QList<GraphicEdge *> edges;
};

