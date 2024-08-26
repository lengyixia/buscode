#pragma once
#include<QModelIndex>
#include <QTreeView>

class A2lTreeView : public QTreeView
{
    Q_OBJECT
public:
    explicit A2lTreeView(QWidget *parent=nullptr);
    ~A2lTreeView(){}

protected:
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseMoveEvent(QMouseEvent* event) override;
    virtual void dragEnterEvent(QDragEnterEvent* event) override;
    virtual void dragMoveEvent(QDragMoveEvent* event) override;
    virtual void dropEvent(QDropEvent* event) override;
private:
    void performDrag();

    QModelIndex m_curIndex;

private:
    QPoint startPos;

signals:
    void sigDragedIndex(const QModelIndex& dragedIndex);
};
