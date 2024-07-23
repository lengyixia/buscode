#pragma once
#include <QWidget>
#include"PanelWidgetBase.h"
#include"periodicmsgreceiver.h"

class PanelWidgetBase;
class BusDataFrame;

class PanelView : public QWidget
{
    Q_OBJECT
public:
    explicit PanelView(QWidget *parent=nullptr);
    const QList<PanelWidgetBase*>& getAllModule()const;
    PanelWidgetBase* addModuleToScene(const int &moduleType);

    void startTimer(bool enable);
    bool isRunning() { return m_running; }
    void showDataSending(bool);
    void processSignal(const signalInfo &sigInfo, PanelWidgetBase* item);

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
    //拖拽
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    QPointer<PanelWidgetBase> m_lastNewItem=nullptr;
    //QGraphicsItem *getReleaseItemAtClick(QMouseEvent *event);
    QList<PanelWidgetBase*> m_moduleList;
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

    //虚线选择框...
    enum Corner {
        None,
        TopLeft,
        TopRight,
        BottomLeft,
        BottomRight
    };

    void handleZoom(QWheelEvent *event);
    void handleSelection();
    void moveSelectedFrames(const QPoint &newPos);
    void resizeDragRect(const QPoint &pos);
    void resizeSelectedFrames(const QRect &newRect);
    Corner detectResizeCorner(const QPoint &pos);
    void setResizeCursor(Corner corner);

    bool isDragging;
    bool isSelecting;
    bool hasSelection;
    bool isResizing;
    QPoint dragStart;
    QPoint resizeStart;
    QPoint offset;
    QRect dragRect;
    QRect originalRect;
    Corner resizeCorner;
    QList<QFrame *> selectedFrames;
    QHash<QFrame *, QPoint> frameStartPos;
    QHash<QFrame *, QSize> frameStartSize;
};
extern PeriodicMsgReceiver* pMsgReciever;

