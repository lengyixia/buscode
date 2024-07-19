#pragma once
#include "canpanelwidget.h"
#include "canperiodicmessage.h"
#include "panelWidget/pixtiem.h"
#include "busdataframe.h"
#include"PanelWidgetBase.h"
#include"MediaPlayerItem.h"
#include<QGraphicsProxyWidget>
#include<QGraphicsView>
#include<QMimeData>
#include<QPointer>
#include<QMultiHash>
#include<QMediaPlayer>

class PanelWidgetBase;

class DropableGraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit DropableGraphicsView(QGraphicsScene *scene, QWidget *parent = nullptr);
    explicit DropableGraphicsView(QWidget *parent = nullptr);
    void initUI();
    void addItem();
    const QList<PanelWidgetBase*>& getAllModule()const;
    PanelWidgetBase* addModuleToScene(const int &moduleType);

    void startTimer(bool enable);
    bool isRunning() { return m_running; }
    void showDataSending(bool);

public slots:
    void sendModuleValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue);
    void onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);
    void processCachedData();
    void sigSendBand(const QString &chnName,quint32 id,const QString &signalName);
    void deleSigHasBand(const QString &chnName,quint32 id,const QString &signalName);

    //clock控制数据发送
    void StartSendData(bool);

    // 注册py回调函数
    void regisetPanelFuc(const QString &fucName,const QString &para,const QString &moduleName);
    void deleRegisteredPanelFunc(const QString &fucName,const QString &para);

signals:
    void StopchangePicture();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    //拖拽
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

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
    bool m_isCtrlPressed=false;
    //通信
    bool m_running = false;
    //QList<PanelWidgetBase*> m_moduleList; //存储wdiget
    QMap<QString ,QMap<QString ,std::shared_ptr<BusDataFrame>>> m_cacheMap; //<通道，<id,BusDataFrame>>
    QTimer m_timer;
    QList<CanPeriodicMessage*> m_periodicMessages;
    CanConfigurationWidget *m_configWidget = nullptr;
    QMap<QString ,QMap<quint32,QList<QString>>> m_signal;  //<通道,<id,信号名>>  存储发送帧
    void initConnect(PanelWidgetBase* widget);
    void setItemZValue(QGraphicsItem * item);

    //mediaplayer
    QMediaPlayer m_player;
    QGraphicsItemGroup m_group;
};

