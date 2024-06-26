#include "pixtiem.h"
#include "math.h"

#include <QDebug>
#include <QMouseEvent>
#include <QGraphicsSceneMouseEvent>
#include <QStyleOptionGraphicsItem>
#include <QVBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QDialogButtonBox>

GraphicItem::GraphicItem(QGraphicsScene *scene,QGraphicsItem *parent)
    : QGraphicsPixmapItem(parent),
      pix("C:/Users/姜忆秦/Desktop/Model.png"),
      width(85),
      height(85),
      m_scene(scene)
{
    setPixmap(pix);
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsMovable);
}

void GraphicItem::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsPixmapItem::mouseMoveEvent(event);
    if (isSelected())
    {
        for (auto *item : m_scene->items())
        {
            GraphicEdge *edge = dynamic_cast<GraphicEdge *>(item);
            if (edge)
            {
                edge->getEdge()->updatePositions();
            }
        }
    }
}


//仪表盘
GraphicDashboardItem::GraphicDashboardItem(QGraphicsScene *scene, QGraphicsItem *parent)
    : GraphicItem(scene, parent), value(0){
}

void GraphicDashboardItem::setValue(float newValue)
{
    value = newValue;
    update(); // Trigger a repaint
}

void GraphicDashboardItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    // Clear the background
    painter->setBrush(Qt::white);
    painter->drawRect(boundingRect());

    // Draw the gauge
    QRectF rect = boundingRect().adjusted(10, 10, -10, -10);
    painter->setBrush(Qt::NoBrush);
    painter->setPen(Qt::black);
    painter->drawEllipse(rect);

    // Draw the needle
    QLineF needleLine;
    needleLine.setP1(rect.center());
    needleLine.setAngle(value * 1.8 - 90); // Value is mapped to angle (0 to 180 degrees)
    needleLine.setLength(rect.width() / 2);
    painter->setPen(Qt::red);
    painter->drawLine(needleLine);
}

QRectF GraphicDashboardItem::boundingRect() const
{
    return QRectF(0, 0, 100, 100);
}

void GraphicDashboardItem::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event);
    bool ok;
    float newValue = QInputDialog::getDouble(nullptr, "Set Value", "Enter new value (0-100):", value, 0, 100, 1, &ok);
    if (ok) {
        setValue(newValue);
    }
}


//wdiget
const qreal g_cResizePos[] = {9, 6, 3};

GraphicsProxyWidget::GraphicsProxyWidget(QGraphicsScene *scene,QGraphicsItem *parent)
    :QGraphicsProxyWidget(parent),
      m_scene(scene)
{
    setAcceptHoverEvents(true);
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemSendsScenePositionChanges);//图形项可发送位置变化信号
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsFocusable);
    this->itemSize = QSizeF(100,100);
}

GraphicsProxyWidget::~GraphicsProxyWidget()
{

}

void GraphicsProxyWidget::setCenterWidget(QWidget *w)
{
    setWidget(w);
    itemSize = w->sizeHint();
    itemMinSize = w->minimumSize();
    update();
}

void GraphicsProxyWidget::openSettingDialog()
{
    QDialog settingsDialog;
    QVBoxLayout layout(&settingsDialog);

    QLabel sizeLabel("Set Widget Size:");
    QSpinBox widthSpinBox;
    widthSpinBox.setValue(itemSize.width());
    QSpinBox heightSpinBox;
    heightSpinBox.setValue(itemSize.height());

    layout.addWidget(&sizeLabel);
    layout.addWidget(&widthSpinBox);
    layout.addWidget(&heightSpinBox);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout.addWidget(&buttonBox);

    QObject::connect(&buttonBox, &QDialogButtonBox::accepted, [&]() {

        qreal newWidth = widthSpinBox.value();
        qreal newHeight = heightSpinBox.value();
        resize(newWidth, newHeight);
        prepareGeometryChange();
        settingsDialog.accept();
    });

    QObject::connect(&buttonBox, &QDialogButtonBox::rejected, [&]() {
        settingsDialog.reject();
    });

    settingsDialog.exec();
}

QVariant GraphicsProxyWidget::itemChange(QGraphicsItem::GraphicsItemChange change, const QVariant &value)
{

    if ((change == ItemPositionChange || change == ItemPositionHasChanged) && scene()) // 控件发生移动
    {
//        QPointF newPos = value.toPointF();
//        QRectF rect(0, 0, scene()->width(), scene()->height());
//        if (!rect.contains(newPos))//左上角
//        {
//            newPos.setX(qMin(rect.width(), qMax(newPos.x(), 0.0)));
//            newPos.setY(qMin(rect.height(), qMax(newPos.y(), 0.0)));
//            return newPos;
//        }

//        QRectF thisRectF = boundingRect();
//        QPointF nowPos = QPointF(newPos.x() + thisRectF.width(),newPos.y());
//        if(!rect.contains(nowPos))//右上角
//        {
//            newPos.setX(rect.width() - thisRectF.width());
//            this->setPos(newPos);
//            return newPos;
//        }

//        nowPos = QPointF(newPos.x(),newPos.y() + thisRectF.height());
//        if(!rect.contains(nowPos))//左下角
//        {
//            newPos.setY(rect.height() - thisRectF.height());
//            this->setPos(newPos);
//            return newPos;
//        }

        QPointF newPos = value.toPointF();
        QRectF sceneRect = scene()->sceneRect();

        // 限制控件在场景边界内移动
        newPos.setX(qBound(sceneRect.left(), newPos.x(), sceneRect.right() - boundingRect().width()));
        newPos.setY(qBound(sceneRect.top(), newPos.y(), sceneRect.bottom() - boundingRect().height()));

        return newPos;
    }
    return QGraphicsItem::itemChange(change, value);
}

void GraphicsProxyWidget::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing,true);
    painter->setRenderHint(QPainter::SmoothPixmapTransform,true);
    painter->setRenderHint(QPainter::TextAntialiasing,true);

    QRectF thisRectF = boundingRect();

    if(option->state & QStyle::State_Selected)
    {
        qreal w = thisRectF.width();
        qreal h = thisRectF.height();
        painter->setPen(Qt::red);
        for (int i = 0; i < 3; ++i)//三角形
            painter->drawLine(static_cast<int>(w - g_cResizePos[i]) , static_cast<int>(h), static_cast<int>(w), static_cast<int>(h - g_cResizePos[i]));
    }

    painter->restore();
    QGraphicsProxyWidget::paint(painter,option,widget);
}

QRectF GraphicsProxyWidget::boundingRect() const
{
    return  QRectF(0, 0, itemSize.width() + 5, itemSize.height() + 5);
}

void GraphicsProxyWidget::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        QPointF pos = event->pos();
        if(IsInResizeArea(pos))
        {
            isResizing = true;
        }
        else
        {
            if (auto alienWidget = widget()->childAt(pos.toPoint()))
            {
                QGraphicsProxyWidget::mousePressEvent(event);
                grabbedByWidget = true;
            }
            else
            {
                QGraphicsItem::mousePressEvent(event);
                grabbedByWidget = false;
            }
        }
    }
}

void GraphicsProxyWidget::hoverMoveEvent(QGraphicsSceneHoverEvent *event)
{

    if (isResizing || (IsInResizeArea(event->pos()) && isSelected()))
    {
        setCursor(Qt::SizeFDiagCursor);
        QGraphicsObject::hoverMoveEvent(event);
    }
    else
    {
        if (auto alienWidget = widget()->childAt(event->pos().toPoint()))
        {
            setCursor(alienWidget->cursor());
        }
        else
            setCursor(Qt::ArrowCursor);

        QGraphicsProxyWidget::hoverMoveEvent(event);

    }
}

void GraphicsProxyWidget::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (isResizing)
    {
        qreal w = event->pos().x();
        qreal h = event->pos().y();
        if (w > itemMinSize.width())
            itemSize.setWidth(w);
        if (h > itemMinSize.height())
            itemSize.setHeight(h);
        resize(w,h);
        prepareGeometryChange();
    }
    else
    {
        if (grabbedByWidget)
            return;
        QGraphicsItem::mouseMoveEvent(event);
        if (isSelected()) {
            for (auto *item : m_scene->items()) {
                GraphicEdge *edge = dynamic_cast<GraphicEdge *>(item);
                if (edge) {
                    edge->getEdge()->updatePositions();
                }
            }
        }
    }
}

void GraphicsProxyWidget::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isResizing)
        isResizing = false;
    else
    {
        if (grabbedByWidget)
            QGraphicsProxyWidget::mouseReleaseEvent(event);
        else
            QGraphicsItem::mouseReleaseEvent(event);
    }
    grabbedByWidget = false;
}

void GraphicsProxyWidget::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    if (auto alienWidget = widget()->childAt(event->pos().toPoint()))
    {
        QGraphicsProxyWidget::mouseDoubleClickEvent(event);
        grabbedByWidget = true;
    }
    else
    {
        QGraphicsItem::mouseDoubleClickEvent(event);
        grabbedByWidget = false;

        //打开设置wdiget窗口
        openSettingDialog();
    }
}

bool GraphicsProxyWidget::IsInResizeArea(const QPointF &pos)
{
    return (pos.x() - itemSize.width() + g_cResizePos[0]) > (itemSize.height() - pos.y());
}

void CustomGraphicsProxyWidget::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "test";
    if (m_dialog->exec() == QDialog::Accepted) {
        bool checkboxChecked = m_dialog->isCheckboxChecked();
        int sliderValue = m_dialog->getSliderValue();
        int index1 = m_dialog->getComboboxIndex();
        int index2 = m_dialog->getCombobox2Index();

        m_widget->setPieStyle((GaugeCar::PieStyle)index2);
        m_widget->setPointerStyle((GaugeCar::PointerStyle)index1);
        m_widget->setAnimation(checkboxChecked);
        m_widget->setValue(sliderValue);
    }
}
