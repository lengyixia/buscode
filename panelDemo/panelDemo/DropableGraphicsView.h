#pragma once
#include"panelWidget/pixtiem.h"
#include"panelWidget/gaugecar.h"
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
    QPointer<QGraphicsProxyWidget> m_lastNewItem=nullptr;

    void edgeDragStart(GraphicItem *item,QPointF);
    void edgeDragEnd(GraphicItem *item,QPointF);

    QGraphicsScene *gr_scene;
    bool edge_enable;
    Edge *drag_edge;
    GraphicItem *drag_start_item;
    bool m_isDragEnter=false;
};

