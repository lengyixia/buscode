#pragma once
#include <QLabel>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QPixmap>
#include <QPainter>
#include<QProgressBar>
#include<QTextEdit>

class MoveableLabel :public QTextEdit
{
    Q_OBJECT
public:
    MoveableLabel(const QString& widgetName,QWidget *parent = nullptr);
    bool cmove=false;
    double Width0;
    double Height0;
    double Width;
    double Height;
    double m_scaleValue0 = 2;

protected:
    //void paintEvent(QPaintEvent *) override;
    void mouseMoveEvent(QMouseEvent *ev) override;
    void mousePressEvent(QMouseEvent *ev) override;
    void mouseReleaseEvent(QMouseEvent *ev) override;
    void wheelEvent(QWheelEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void changeWheelValue(QPoint event, int value);
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void onCustomContextMenuRequested(const QPoint&pos);


    double m_scaleValue;      // 图片缩放倍数
    QPointF m_drawPoint;      // 绘图起点
    QPoint m_mousePoint;     // 鼠标当前位置点
    QRect m_rectPixmap;       // 被绘图片的矩形范围
    bool m_isMousePress;      // 鼠标是否按下
    QLabel* infoLabel;
    const double SCALE_MAX_VALUE = 20.0;//最大放大到原来的20倍
    const double SCALE_MIN_VALUE = 0.1;//最小缩小到原来的0.1倍

    QString m_widgetName;

private:
    bool isShiftPressed{false};
    bool isControlPressed{false};
};



