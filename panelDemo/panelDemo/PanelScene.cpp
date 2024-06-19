#include "PanelScene.h"
#include <QPainter>
#include <QGraphicsItem>
#include <QLineF>
#include <cmath>

PanelScene::PanelScene(QObject *parent)
    : QGraphicsScene(parent), grid_size(20), grid_squares(5),
      _color_background(QColor("#E6E6E6")), _color_light(QColor("#A2A2A2")),
      _color_dark(QColor("#A0522D")), _pen_light(QPen(_color_light)),
      _pen_dark(QPen(_color_dark)) {
    _pen_light.setWidth(1);
    _pen_dark.setWidth(2);
    setBackgroundBrush(_color_background);
    setSceneRect(0, 0, 500, 500);
}

void PanelScene::addNode(QGraphicsItem *node) {
    nodes.append(node);
    addItem(node);
}

void PanelScene::removeNode(QGraphicsItem *node) {
    nodes.removeAll(node);
    for (QGraphicsItem *edge : edges) {
        GraphicEdge *e = dynamic_cast<GraphicEdge *>(edge);
        auto Edge = e->getEdge();
        if (Edge && (Edge->startItem() == node || Edge->endItem() == node)) {
            removeEdge(e);
        }
    }
    removeItem(node);
}

void PanelScene::addEdge(GraphicEdge *edge) {
    edges.append(edge);
    addItem(edge);
}

void PanelScene::removeEdge(GraphicEdge *edge) {
    edges.removeAll(edge);
    removeItem(edge);
}

void PanelScene::drawBackground(QPainter *painter, const QRectF &rect) {
    QGraphicsScene::drawBackground(painter, rect);

    int left = std::floor(rect.left());
    int right = std::ceil(rect.right());
    int top = std::floor(rect.top());
    int bottom = std::ceil(rect.bottom());

    int first_left = left - (left % grid_size);
    int first_top = top - (top % grid_size);

    std::vector<QLineF> lines_light, lines_dark;
    for (int x = first_left; x < right; x += grid_size) {
        if (x % (grid_size * grid_squares) != 0) {
            lines_light.push_back(QLineF(x, top, x, bottom));
        } else {
            lines_dark.push_back(QLineF(x, top, x, bottom));
        }
    }

    for (int y = first_top; y < bottom; y += grid_size) {
        if (y % (grid_size * grid_squares) != 0) {
            lines_light.push_back(QLineF(left, y, right, y));
        } else {
            lines_dark.push_back(QLineF(left, y, right, y));
        }
    }

    painter->setPen(_pen_light);
    if (!lines_light.empty()) {
        painter->drawLines(lines_light.data(), lines_light.size());
    }

    painter->setPen(_pen_dark);
    if (!lines_dark.empty()) {
        painter->drawLines(lines_dark.data(), lines_dark.size());
    }
}
