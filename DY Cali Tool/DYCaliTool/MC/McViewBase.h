#pragma once

#include <QWidget>

class McViewBase : public QWidget
{
    Q_OBJECT
public:
    explicit McViewBase(QWidget *parent = nullptr);

private:
    //拉伸相关
    QRectF rectRight{0,0,0,0};               //右侧区域
    QRectF rectBottom{0,0,0,0};              //下侧区域
    QRectF rectRightBottom{0,0,0,0};         //右下侧区域
    int pointSize=5;                  //描点的尺寸
    int rectX{0}, rectY{0}, rectW{0}, rectH{0}; //窗体坐标+宽高
    QPoint lastPos{0,0};                 //鼠标按下处坐标
    bool pressedRightBottom{false};         //鼠标按下右下侧
    bool pressedRight{false};              //鼠标按下右侧
    bool pressedBottom{false};             //鼠标按下下侧
    bool m_isMousePress{false};
    bool m_isRunningMode{false};
    QPoint m_mousePoint{0,0};//鼠标当前位置点
    int m_zValue{0};
    QPoint m_contextMenuPos{0,0};

    void setFrameWidth(int width);

protected:
    virtual void mouseMoveEvent(QMouseEvent *event) override;
    virtual void mousePressEvent(QMouseEvent *event) override;
    virtual void mouseReleaseEvent(QMouseEvent *event) override;
    // void enterEvent(QEvent *event) override;
    // void leaveEvent(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;

    int m_enterBorderWidth{1};//派生类构造函数里重新赋值可改变默认边框
    int m_leaveBorderWidth{0};
    QString m_mediaSignalName;

signals:

};

