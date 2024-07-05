#include "PanelScene.h"
#include <QPainter>
#include <QGraphicsItem>
#include <QLineF>
#include <cmath>

PanelScene::PanelScene(QObject *parent): QGraphicsScene(parent)
{
    //setSceneRect(0,0,500,500);
}

void PanelScene::addNode(QGraphicsItem *node)
{
    nodes.append(node);
    addItem(node);
}

void PanelScene::removeNode(QGraphicsItem *node)
{
    nodes.removeAll(node);
    for (QGraphicsItem *edge : edges)
    {
        GraphicEdge *e = dynamic_cast<GraphicEdge *>(edge);
        auto Edge = e->getEdge();
        if (Edge && (Edge->startItem() == node || Edge->endItem() == node))
        {
            removeEdge(e);
        }
    }
    removeItem(node);
}

void PanelScene::addEdge(GraphicEdge *edge)
{
    edges.append(edge);
    addItem(edge);
}

void PanelScene::removeEdge(GraphicEdge *edge)
{
    edges.removeAll(edge);
    removeItem(edge);
}

