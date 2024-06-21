#include "MoveableLabel.h"
#include"PanelPropertyEditorDialog.h"
#include<QMenu>
#include<QDebug>

enum class PanelProperty{
    Text=0,
    Width,
    Height
};
MoveableLabel::MoveableLabel(const QString& widgetName,QWidget *parent) :QTextEdit(parent)
  , m_drawPoint(0, 0)
  , m_mousePoint(0, 0)
  , m_isMousePress(0)
  ,m_widgetName(widgetName)

{
setContextMenuPolicy(Qt::CustomContextMenu);
//setText(m_widgetName);
}

//void MoveableLabel::paintEvent(QPaintEvent *)
//{
////    QPainter painter(this);

////    QPixmap scalePixmap;
////    QRectF target;
////    if (this->pixmap()->width() !=this->pixmap()->height()) {
////        Width = this->pixmap()->width()*m_scaleValue;
////        Height = Width / this->pixmap()->width() * this->pixmap()->height();
////    }
////    else if(this->pixmap()->width() == this->pixmap()->height()){
////        Width = std::min(this->height(), this->width())*m_scaleValue;
////        Height = Width;
////    }
////    else {
////        Width = this->width();
////        Height = Width / 5096 * 2968;
////    }

////    if (!cmove) {
////        m_drawPoint = QPointF((this->width() - Width) / 2, (this->height() - Height) / 2);

////        m_rectPixmap = QRect(m_drawPoint.x(), m_drawPoint.y(), Width, Height);  // 图片区域
////    }
////    else m_rectPixmap = QRect(m_drawPoint.x(), m_drawPoint.y(), Width, Height);
////    scalePixmap = this->pixmap()->scaled(Width, Height);
////    painter.drawPixmap(m_rectPixmap,scalePixmap);




//}

void MoveableLabel::mouseMoveEvent(QMouseEvent *event)
{
    if(m_isMousePress==true)
    move(mapToParent(event->pos())-m_mousePoint);
    QWidget::mouseMoveEvent(event);
}

void MoveableLabel::mousePressEvent(QMouseEvent *event)
{

    if (event->button() == Qt::LeftButton)
    {

        m_isMousePress = true;
        m_mousePoint = event->pos();
        cmove = true;
    }
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&](){
            PanelPropertyEditorDialog propertyEditor{LIGHT,this};
            QHash<QString,QVariant> properties;
            properties.insert("WidgetName",m_widgetName);
            //propertyEditor.setWindowFlag(Qt::ToolTip);
            propertyEditor.move(QCursor::pos());
            propertyEditor.exec();
        });
        menu.exec(QCursor::pos());
    }
    QWidget::mousePressEvent(event);
}

void MoveableLabel::mouseReleaseEvent(QMouseEvent *event)
{

    if (event->button() == Qt::RightButton)
    {
        cmove = false;
        m_drawPoint = QPointF(0, 0);
        m_scaleValue = m_scaleValue0;
        update();
    }
    if (event->button() == Qt::LeftButton) m_isMousePress = false;
    QWidget::mouseReleaseEvent(event);
}

void MoveableLabel::wheelEvent(QWheelEvent *event)
{
    changeWheelValue(event->pos(), event->delta());
    event->accept();
}

void MoveableLabel::resizeEvent(QResizeEvent *event)
{
    m_drawPoint = QPointF(0, 0);
    m_scaleValue = m_scaleValue0;
    update();
}

void MoveableLabel::changeWheelValue(QPoint event, int numSteps)
{
    qDebug()<<"numSteps:"<<numSteps;
    resize(width()+(numSteps/15),height()+numSteps/15);
}

void MoveableLabel::keyPressEvent(QKeyEvent *event)
{
    int key = event->key();
    if (key == Qt::Key_Shift)
    {
        isShiftPressed=true;
    } else if (key == Qt::Key_Control) {
        isControlPressed=true;
    }

}

void MoveableLabel::keyReleaseEvent(QKeyEvent *event)
{
    int key = event->key();
    if (key == Qt::Key_Shift)
    {
        isShiftPressed=false;
    } else if (key == Qt::Key_Control) {
        isControlPressed=false;
    }
}

void MoveableLabel::onCustomContextMenuRequested(const QPoint &pos)
{
    qDebug()<<"pos:"<<pos;
}

