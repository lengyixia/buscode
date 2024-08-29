#include "McViewBase.h"
#include<QMouseEvent>
#include<QMenu>

McViewBase::McViewBase(QWidget *parent) : QWidget(parent)
{

}

void McViewBase::setFrameWidth(int width)
{
    if(m_isRunningMode)
    {
        width=0;
    }
    //QWidget::setStyleSheet("#"+m_moduleName+tr("{border:%1px ").arg(width)+tr(" solid ")+color2rgb(DYColor,"rgb")+";background-color:transparent;}");
    //setTextColor(m_textColor);
    update();
}

void McViewBase::mouseMoveEvent(QMouseEvent *event)
{
    //    if(!m_isFilterInstalled)
    //    {
    //        customInstallFilter(true);
    //        m_isFilterInstalled=true;
    //    }
    if(m_isRunningMode)//编辑模式
        return;
    QPoint pos = event->pos();
    //计算当前鼠标位置是否在某个区域内,自动更新鼠标形状
    if (rectRight.contains(pos))
    {
        if(cursor()!=Qt::SizeHorCursor)
        {
            setCursor(Qt::SizeHorCursor);
            update();
        }
    }
    else if (rectBottom.contains(pos))
    {
        if(cursor()!=Qt::SizeVerCursor)
        {
            setCursor(Qt::SizeVerCursor);
            update();
        }
    }
    else if (rectRightBottom.contains(pos))
    {
        if(cursor()!=Qt::SizeFDiagCursor)
        {
            setCursor(Qt::SizeFDiagCursor);
        }
    }
    else
    {
        if(cursor()!=Qt::ArrowCursor)
        {
            setCursor(Qt::ArrowCursor);
        }
    }

    if(lastPos==QPoint(0,0)||pos==QPoint(0,0))//偶发异常跳变会引起崩溃，过滤掉
    {
        return;
    }
    int dx = pos.x() - lastPos.x();
    int dy = pos.y() - lastPos.y();

    if (pressedRightBottom)
    {
        int resizeW = rectW + dx;
        int resizeH = rectH + dy;
        this->setGeometry(this->x(), this->y(), resizeW, resizeH);
    }
    else if (pressedRight)
    {
        this->setGeometry(rectX, rectY, rectW + dx, rectH);
    }
    else if (pressedBottom)
    {
        this->setGeometry(rectX, rectY, rectW, rectH + dy);
    }
    else if(m_isMousePress)
    {
        move(mapToParent(pos)-lastPos);
        //防止按钮移出父窗口
        if(this->mapToParent(this->rect().topLeft()).x() <= 0){
            this->move(0, this->pos().y());
        }
        if(this->mapToParent(this->rect().bottomRight()).x() >= this->parentWidget()->rect().width()){
            this->move(this->parentWidget()->rect().width() - this->width(), this->pos().y());
        }
        if(this->mapToParent(this->rect().topLeft()).y() <= 0){
            this->move(this->pos().x(), 0);
        }
        if(this->mapToParent(this->rect().bottomRight()).y() >= this->parentWidget()->rect().height()){
            this->move(this->pos().x(), this->parentWidget()->rect().height() - this->height());
        }
    }
    parentWidget()->repaint();
    event->accept();
}

void McViewBase::mousePressEvent(QMouseEvent *event)
{
    if(m_isRunningMode)
        return;
    //raise();//被点击的部件在在上层
    if (event->button() == Qt::LeftButton)
    {
        //记住当前控件坐标和宽高以及鼠标按下的坐标
        rectX = this->x();
        rectY = this->y();
        rectW = this->width();
        rectH = this->height();
        lastPos = event->pos();
        //判断按下的手柄的区域位置

        if(rectRightBottom.contains(lastPos))
        {
            pressedRightBottom = true;
        }
        else if (rectRight.contains(lastPos))
        {
            pressedRight = true;
        }
        else if (rectBottom.contains(lastPos))
        {
            pressedBottom = true;
        }
        else
        {
            m_isMousePress = true;
        }
    }
}

void McViewBase::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = false;
        m_isMousePress = false;
        pressedRightBottom = false;
        pressedBottom = false;
        pressedRight = false;

    }
    QWidget::mouseReleaseEvent(event);
}

// void McViewBase::enterEvent(QEvent *event)
// {
//     setFrameWidth(m_enterBorderWidth);
//     //        if(!m_isFilterInstalled)
//     //        {
//     //            customInstallFilter(true);
//     //            m_isFilterInstalled=true;
//     //        }
//     return QWidget::enterEvent(event);
// }

// void McViewBase::leaveEvent(QEvent *event)
// {
//     setFrameWidth(m_leaveBorderWidth);
//     //        if(m_isFilterInstalled)
//     //        {
//     //            customInstallFilter(false);
//     //            m_isFilterInstalled=false;
//     //        }
//     clearFocus();
//     return QWidget::leaveEvent(event);
// }

void McViewBase::resizeEvent(QResizeEvent *event)
{
    int width = this->width();
    int height = this->height();
    rectRightBottom = QRectF(width - pointSize, height - pointSize, pointSize, pointSize);
    rectRight = QRectF(width - pointSize, 0, pointSize, height-pointSize);
    rectBottom = QRectF(0, height - pointSize, width-pointSize, pointSize);
    return QWidget::resizeEvent(event);
}

void McViewBase::contextMenuEvent(QContextMenuEvent *event)
{
    Q_UNUSED(event);
    if(m_isRunningMode)
        return;
    m_contextMenuPos=event->pos();
    QMenu menu;
    menu.addAction(QIcon(":/resource/mainwindow/bs_setting.png"),tr("Configure"),[&]()
    {
//        if(m_editor==nullptr)
//        {
//            m_editor=new PanelPropertyEditorDialog(this);
//            m_editor->setWindowIcon(QIcon(":/resource/mainwindow/bs_setting.png"));
//            connect(m_editor, &PanelPropertyEditorDialog::openPanelSiganelSelect,
//                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::openPanelSiganelSelect);
//            connect(m_editor, &PanelPropertyEditorDialog::refresh,
//                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::refreshEdit); //快捷刷新属性编辑框（jyq）
//            connect(m_editor, &PanelPropertyEditorDialog::colorChanged,
//                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::colorChanged); //快捷刷新属性编辑框（jyq）
//        }

//        addPropToEditor(m_editor);
//        resizeEditor(m_editor);
//        m_editor->show();
//        m_editor->activateWindow();
    });
    menu.addAction(QIcon(":/resource/mainwindow/tb_clear.png"),tr("Delete"),[&]()
    {
//        ButtonNames btnNames;
//        btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);
//        auto ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will delete the selected module. Please operate with caution."),btnNames);
//        if(ret == ButtonValue::Yes){
//            emit sigRemoveItem(this);
//            this->deleteLater();
//        }
    });
    /// @date: 2024.07.25 change by mahg
    /// @brief:mahg添加多个组件重叠时选择组件
//    PanelView* view=qobject_cast<PanelView*>(parent());
//    auto& list=view->getModuleUnderCursor();
//    if(!list.isEmpty())
//        menu.addSeparator();
//    int maxZValue{m_zValue};
//    int minZValue{0};
//    for(auto &moduleItem:view->getAllModule())
//    {
//        auto curItemZValue{moduleItem->zValue()};
//        if(curItemZValue>maxZValue)
//        {
//            maxZValue=curItemZValue;
//        }
//        if(curItemZValue<minZValue)
//        {
//            minZValue=curItemZValue;
//        }
//    }

//    for(auto item:list)
//    {
//        if(item->zValue()>maxZValue)
//        {
//            maxZValue=item->zValue();
//        }
//        QString actionText=tr("Put %1 To Front").arg(item->objectName());
//        menu.addAction(actionText,[=]()
//        {
//            item->raise();
//            item->setZValue(maxZValue+1);
//        });

//    }

//    for(auto item:list)
//    {
//        if(item->zValue()<maxZValue)
//        {
//            maxZValue=item->zValue();
//        }
//        QString actionText=tr("Put %1 To Back").arg(item->objectName());
//        menu.addAction(actionText,[=]()
//        {
//            item->lower();
//            item->setZValue(minZValue-1);
//        });
//    }
    //=========================
    menu.exec(QCursor::pos());
}
