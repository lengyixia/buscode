#ifndef GRAPHICVIEW_H
#define GRAPHICVIEW_H
#include <QGraphicsView>
#include <QMimeData>
#include "panelWidget/pixtiem.h"
#include "panelWidget/gaugecar.h"
#include <QGraphicsProxyWidget>

class DropableGraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit DropableGraphicsView(QGraphicsScene *scene, QWidget *parent = nullptr);
    explicit DropableGraphicsView(QWidget *parent = nullptr);
    void initUI();

    void addItem();

protected:
    //void keyPressEvent(QKeyEvent *event) override;
    //void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dragLeaveEvent(QDragLeaveEvent *event) override;

private:
    QGraphicsItem *getItemAtClick(QMouseEvent *event);
    QGraphicsItem *getReleaseItemAtClick(QMouseEvent *event);
    QList<QGraphicsItem *> getItemsAtRubber();

    void edgeDragStart(GraphicItem *item,QPointF);
    void edgeDragEnd(GraphicItem *item,QPointF);

    QGraphicsScene *gr_scene;
    bool edge_enable;
    Edge *drag_edge;
    GraphicItem *drag_start_item;
};

#endif // GRAPHICVIEW_H
