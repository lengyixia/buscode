#ifndef PIXTIEM_H
#define PIXTIEM_H
#include <QGraphicsItem>
#include <QGraphicsPathItem>
#include <QPixmap>
#include <QPainter>
#include <QGraphicsScene>
#include <QGraphicsProxyWidget>
#include <QInputDialog>
#include "PanelScene.h"
#include "edge.h"
#include "gaugecar.h"
#include "basicsettingdialog.h"

class GraphicItem : public QGraphicsPixmapItem {
public:
    GraphicItem(QGraphicsScene *scene = nullptr,QGraphicsItem *parent = nullptr);
    float getWidth(){ return width; }

protected:
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;

private:
    QPixmap pix;
    float width;
    float height;
    QGraphicsScene *m_scene;
};


class GraphicDashboardItem : public GraphicItem {
public:
    GraphicDashboardItem(QGraphicsScene *scene = nullptr, QGraphicsItem *parent = nullptr);

    void setValue(float newValue);

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    QRectF boundingRect() const override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override;

private:
    float value; // Gauge value (0 to 100)
};


//widget基类
class GraphicsProxyWidget : public QGraphicsProxyWidget
{
    Q_OBJECT

public:
    GraphicsProxyWidget(QGraphicsScene *scene = nullptr,QGraphicsItem *parent = nullptr);
    ~GraphicsProxyWidget();

    void setCenterWidget(QWidget * w);
    void openSettingDialog();

protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value)override;
    virtual void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)override;
    virtual QRectF boundingRect()const override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event)override;
    void hoverMoveEvent(QGraphicsSceneHoverEvent* event)override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event)override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event)override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)override;
private:
    QSizeF itemSize;
    QSizeF itemMinSize;
    bool IsInResizeArea(const QPointF& pos);
    bool isResizing;
    QPointF dragPosition;
    bool grabbedByWidget;
    QGraphicsScene *m_scene;
};

class GaugeCar;
//wdiget子类，例（仪表盘）
class CustomGraphicsProxyWidget : public GraphicsProxyWidget
{
    Q_OBJECT

public:
    CustomGraphicsProxyWidget( QGraphicsScene *scene = nullptr, QGraphicsItem *parent = nullptr)
        : GraphicsProxyWidget(scene, parent)
    {
        m_widget = new GaugeCar();
        setCenterWidget(m_widget);
        m_dialog = new basicSettingDialog();
    }
protected:
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)override;

private:
    GaugeCar *m_widget = nullptr;
    basicSettingDialog *m_dialog = nullptr;
};

#endif // PIXTIEM_H
