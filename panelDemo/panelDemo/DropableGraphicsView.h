#pragma once
#include"panelWidget/pixtiem.h"
//#include"panelWidget/gaugecar.h"
#include<QGraphicsProxyWidget>
#include<QGraphicsView>
#include<QMimeData>
#include<QPointer>

class DropableGraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit DropableGraphicsView(QGraphicsScene *scene, QWidget *parent = nullptr);
    explicit DropableGraphicsView(QWidget *parent = nullptr);
    void initUI();
    void addItem();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    //拖拽
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;

private:
    QPointer<QGraphicsProxyWidget> m_lastNewItem=nullptr;

    QGraphicsItem *getReleaseItemAtClick(QMouseEvent *event);
    QList<QGraphicsItem *> getItemsAtRubber();
    void edgeDragStart(GraphicItem *item,QPointF);
    void edgeDragEnd(GraphicItem *item,QPointF);

    QPointer<QGraphicsScene> mp_scene=nullptr;
    bool edge_enable;
    Edge *drag_edge;
    GraphicItem *drag_start_item;
    bool m_isDragEnter=false;
};

