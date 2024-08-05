#pragma once
#include <QWidget>
#include"PanelWidgetBase.h"
#include"periodicmsgreceiver.h"
#include"fxrconfigurationwidget.h"
#include"fxrperiodicmessage.h"
#include<QScrollBar>

class PanelWidgetBase;
class BusDataFrame;

class PanelView : public QWidget
{
    Q_OBJECT
public:
    explicit PanelView(QWidget *parent=nullptr);
    ~PanelView();
    const QList<PanelWidgetBase*>& getAllModule()const;
    PanelWidgetBase* addModuleToScene(const int &moduleType);

    void startTimer(bool enable);
    bool isRunning() { return m_running; }
    void showDataSending(bool);
    void processSignal(const signalInfo &sigInfo, PanelWidgetBase* item);
    void setMsgtype(msgType type);
    const QList<PanelWidgetBase*>& getModuleUnderCursor();
    void setModuleZValue(PanelWidgetBase *module);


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

    //添加scrollbar
private slots:
    void valueChangedVScrollBar(int value);
    void valueChangedHScrollBar(int value);
protected:
    void resizeEvent(QResizeEvent* event) override;

signals:
    void StopchangePicture();

protected:
    //拖拽
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragLeaveEvent(QDragLeaveEvent *event) override;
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
    std::list<int> m_list;
    bool m_isDragEnter=false;
    bool m_isCtrlPressed=false;

    //通信
    msgType m_type = msgType::canMsg;
    bool m_running = false;
    QMap<QString ,QMap<QString ,std::shared_ptr<BusDataFrame>>> m_cacheMap; //<通道，<id,BusDataFrame>>
    QTimer m_timer;
    bool isStartClock = false;

    //can通信
    QList<CanPeriodicMessage*> m_periodicMessages;
    CanConfigurationWidget *m_configWidget = nullptr;
    QMap<QString ,QMap<quint32,QList<QString>>> m_signal;  //<通道,<id,信号名>>  存储发送帧

    //flexray通信
    QList<FxrPeriodicMessage*> m_flexPeriodicMessages;
    FxrConfigurationWidget *m_FlexconfigWidget = nullptr;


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
    bool isClickOnChildWidget(const QPoint &pos) const;

    void updateScrollBarRanges();

    bool isDragging;
    bool isSelecting = false;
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

    void getItemUnderCursor(const QPoint& p );
    QList<PanelWidgetBase*> moduleUnderCursor;
    int currentFrameIndex;

private:
    QVBoxLayout *layout;
    QScrollBar* vscrollbar;
    QScrollBar* hscrollbar;
    int vscrollbar_previous_value = 0;
    int hscrollbar_previous_value = 0;
    double currentScaleFactor = 1.0;
    const double minScaleFactor = 0.1; //最小缩放比例
    const double maxScaleFactor = 10.0; //最大缩放比例
};
extern PeriodicMsgReceiver* pMsgReciever;

