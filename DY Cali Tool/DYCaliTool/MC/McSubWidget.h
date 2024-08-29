#pragma once
#include"McViewBase.h"
#include <QWidget>
#include<QPointer>

class McViewBase;

class McSubWidget : public QWidget
{
    Q_OBJECT
public:
    explicit McSubWidget(QWidget *parent = nullptr);

protected:
    //拖拽
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragLeaveEvent(QDragLeaveEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    //void dragMoveEvent(QDragMoveEvent *event) override;

private:
    McViewBase* addWindow(const int &windowType);

    bool m_isDragEnter{false};
    QPointer<McViewBase> m_lastNewWindow=nullptr;

signals:

};

