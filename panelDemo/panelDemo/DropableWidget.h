#pragma once
#include <QWidget>
#include<QListWidget>

class DropableWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DropableWidget(QWidget* parent=nullptr);

public slots:
    void onDrawLine();

protected:
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseMoveEvent(QMouseEvent* event) override;
    virtual void dragEnterEvent(QDragEnterEvent* event) override;
    virtual void dragMoveEvent(QDragMoveEvent* event) override;
    virtual void dropEvent(QDropEvent* event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    QPoint startPos;
    int m_drawLineClickCount=2;
    QLineF* m_curLine=nullptr;
    void performDrag();

};

