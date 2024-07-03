#pragma once
#include "canpanelwidget.h"
#include "canperiodicmessage.h"
#include "panelWidget/pixtiem.h"
#include "busdataframe.h"
#include"PanelWidgetBase.h"
#include<QGraphicsProxyWidget>
#include<QGraphicsView>
#include<QMimeData>
#include<QPointer>
#include<QMultiHash>

class PanelWidgetBase;

class DropableGraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit DropableGraphicsView(QGraphicsScene *scene, QWidget *parent = nullptr);
    explicit DropableGraphicsView(QWidget *parent = nullptr);
    void initUI();
    void addItem();
    const QList<PanelWidgetBase*>& getAllPanelItems()const;

public slots:
    void sendModuleValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue);
    void onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);
    void onSignalBand(const QString &chnName,const QString &idstr,const QString &sigName, PanelWidgetBase *item);
    void processCachedData();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    //拖拽
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;

private:
    QPointer<QGraphicsProxyWidget> m_lastNewItem=nullptr;
    QGraphicsItem *getReleaseItemAtClick(QMouseEvent *event);
    QList<QGraphicsItem *> getItemsAtRubber();
    QList<PanelWidgetBase*> m_moduleList;
    void edgeDragStart(GraphicItem *item,QPointF);
    void edgeDragEnd(GraphicItem *item,QPointF);

    QPointer<QGraphicsScene> mp_scene=nullptr;
    bool edge_enable;
    Edge *drag_edge;
    GraphicItem *drag_start_item;
    bool m_isDragEnter=false;
<<<<<<< HEAD

    QList<PanelWidgetBase*> ItemList;

=======
>>>>>>> 744193e159dce1195e5e3cf1bfab03c82396671f
    //通信
    QMap<QString ,QMap<QString ,QMultiHash<QString, PanelWidgetBase*>>> m_formTable; //<通道,<id,<信号，组件>>>
    QMap<QString ,QMap<QString ,std::shared_ptr<BusDataFrame>>> m_cacheMap; //<通道，<id,BusDataFrame>>
    QTimer m_timer;
    QList<CanPeriodicMessage*> m_periodicMessages;
//    QMap<quint32,QList<QString>> m_signal; //一个panel是否可以绑定多个信号？
    CanConfigurationWidget *m_configWidget = nullptr;
    void initConnect(PanelWidgetBase* widget);
};

