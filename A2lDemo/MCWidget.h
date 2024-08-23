#pragma once
#include"lasaLog.h"
#include"a2ltreemodel.h"
#include <QWidget>
#include<QDragEnterEvent>

class MCWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MCWidget(QWidget *parent = nullptr);

    //拖拽
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragLeaveEvent(QDragLeaveEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void setA2lTreeModel(A2lTreeModel *a2lTreeModel);

public slots:
    void onDragedIndex(const QModelIndex& dragedIndex);

private:
    void showFixPar();
    bool m_isDragEnter{false};
    A2lTreeModel *mp_a2lTreeModel{nullptr};
    QModelIndex m_dragedIndex;

signals:
};
