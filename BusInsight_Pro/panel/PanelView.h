#pragma once
#include"PanelWidgetBase.h"
#include <QFrame>

class PanelView : public QFrame
{
    Q_OBJECT
public:
    explicit PanelView(QWidget *parent=nullptr);
    PanelWidgetBase *addModuleToScene(const int &moduleType);

private:
    bool m_isDragEnter=false;
    QPointer<PanelWidgetBase> m_lastNewItem=nullptr;
    void setItemZValue(PanelWidgetBase * item);
protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
};

