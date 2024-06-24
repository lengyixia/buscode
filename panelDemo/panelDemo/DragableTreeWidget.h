#pragma once
#include<QObject>
#include<QWidget>
#include<QTreeWidget>
#include<QPointer>

class DragableTreeWidget : public QTreeWidget
{
    Q_OBJECT
public:
    explicit DragableTreeWidget(QWidget* parent=nullptr);
    void clearDragMimeData();
protected:
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseMoveEvent(QMouseEvent* event) override;
    //virtual void dragEnterEvent(QDragEnterEvent* event) override;
    virtual void dragMoveEvent(QDragMoveEvent* event) override;
    //virtual void dropEvent(QDropEvent* event) override;
private:
    void performDrag();

private:
    QPoint startPos;

};

