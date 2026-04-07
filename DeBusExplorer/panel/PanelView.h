#pragma once
#include <QWidget>
#include"PanelWidgetBase.h"
#include"periodicmsgreceiver.h"
#include"fxrconfigurationwidget.h"
#include"fxrperiodicmessage.h"
#include"ethernet/ecu/ethernetconfigurationwidget.h"
#include"ethernetperiodicmessage.h"
#include<QScrollBar>

class PanelWidgetBase;
class CanConfigurationWidget;
class PanelWindow;

class PanelView : public QWidget
{
    Q_OBJECT
public:
    explicit PanelView(PanelWindow *pwindow, QWidget *parent=nullptr);
    ~PanelView();
    const QList<PanelWidgetBase*>& getAllModule()const;
    PanelWidgetBase* addModuleToScene(const int &moduleType);
    PanelWidgetBase* addModuleToSceneExt(const int &moduleType);
    /// @date: 2024.08.22 change by jyq
    /// @brief:发送信号和停止发送信号，其中包含对clock组件的特殊处理
    void startTimer(bool enable);
    bool isRunning() { return m_running; }
    void setUserModeEnabled(const bool &userMode);

    /// @date: 2024.08.22 change by jyq
    /// @brief:显示panel的内部包含的发送类
    void showDataSending(bool);
    bool sendDataWidgetIsVisible();

    /// @date: 2024.08.22 change by jyq
    /// @brief:处理接收到的消息，并进行相应信号值到绑定组件的下发
    void processSignal(const signalInfo &sigInfo, PanelWidgetBase* item);

    /// @date: 2024.08.22 change by jyq
    /// @brief:设置panel数据收发类型(can/flexray)
    void configMsgWidget();
    QList<PanelWidgetBase*> getModuleUnderCursor(const QPoint& p);
    void setModuleZValue(PanelWidgetBase *module);
    void addAlignmentLine(const QPoint& startPoint,const QPoint& endPoint);
    void clearAlignmentLine();
    void setCurrentMovingWidget(PanelWidgetBase* widgetBase);
    void removeSpecifiedControl(PanelWidgetBase* widgetBase);
    QList<PanelWidgetBase*> getModuleList();
    void establishSignalControlAssociation(QString sigName, PanelWidgetBase* panelWidget);
    void destroySignalControlAssociation(QString sigName, PanelWidgetBase* panelWidget);
    QList<PanelWidgetBase*> getSignalControlAssociation(QString sigName);
    void getFollowersInsideGroupBox(PanelWidgetBase* control);
    void getFollowersInsideGroupBoxExt(PanelWidgetBase* control, QList<PanelWidgetBase*>& widgetList);
    QRect getControlWidgetRect(PanelWidgetBase* control);
    void limitControlPos(PanelWidgetBase* control);
    void getCopyControlsFromSelectedFrames(const QList<QFrame*>&srcList,QList<QFrame*>& objList);
    void getCopyControlsFromSelectedFrames1(const QList<QFrame*>&srcList,QList<QFrame*>& objList);
    PanelWindow* getBelongPanelWindow() { return p_belongwindow; }

public slots:
    /// @date: 2024.08.22 change by jyq
    /// @brief:接收组件的信号值修改信号，并进行相应值修改
    void sendModuleValue(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue);  //发送组件修改的信号值
    /// @date: 2025.04.30 change by wtf
    /// @brief: 接收组件someip信号值，并进行相应值修改
    void sendSomeIpModuleValue(quint16 serviceId, const QString &arxmlfilePath, const QString &fieldName, const QString &instanceName);
    /// @date: 2024.08.22 change by jyq
    /// @brief:储存总线接收到的信号,将其存储到m_cacheMap中，以便周期性从m_cacheMap中查找新的信号值进行对组件进行下发
    void onDataFrameReadyRead(const PDataFrames &dataframes);

    /// @date: 2024.08.22 change by jyq
    /// @brief:周期性的对存储的帧进行信号下发，下发给相对应的组件
    void processCachedData();

    /// @date: 2024.08.22 change by jyq
    /// @brief:组件信号绑定或删除，存储到m_signal中
    // SOME/IP 信号绑定
    void onSomeIpSigSendBand(const QString &arxmlfilePath, const QString &interfaceName, const QString &instanceName);
    void sigSendBand(const QString &chnName,quint32 id,const QString &signalName);
    void deleSigHasBand(const QString &chnName,quint32 id,const QString &signalName);
    void SomeIpdeleSigHasBand(const QString &arxmlfilePath, const QString &interfaceName, const QString &instanceName);

    /// @date: 2024.08.22 change by jyq
    /// @brief:clock控制数据发送
    void StartSendData(bool);

    /// @date: 2024.08.22 change by jyq
    /// @brief:注册py回调函数
    void regisetPanelFuc(const QString &fucName,const QString &para,const QString &moduleName);
    void deleRegisteredPanelFunc(const QString &fucName,const QString &para);

    void addControlToPanelView(PanelWidgetBase* panelWidgetBase);
    void addNewControlGroupBox();
    void copyControls();
    void addCopyControls(PanelWidgetBase* control);
    void setLastClickControl(PanelWidgetBase* control);
    void onRecvFieldValue(ServiceId serviceId,MethodId method,const QString& fieldName,const QByteArray& bytes,int status);

signals:
    /// @date: 2024.08.23 change by jyq
    /// @brief:clock组件控制信号发送停止，相应按钮状态也随之变更
    void StopchangePicture();

protected:
    //拖拽
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragLeaveEvent(QDragLeaveEvent *event) override;
    void dropEvent(QDropEvent *event) override;

    void dragMoveEvent(QDragMoveEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

    /// @date: 2024.08.22 change by jyq
    /// @brief:panel组件的虚线画框处理，以及放大缩小处理
    bool eventFilter(QObject *obj, QEvent *event) override;

    /// @date: 2024.08.22 change by jyq
    /// @brief:画框事件
    void paintEvent(QPaintEvent *event) override;
    // QWidget interface
    void resizeEvent(QResizeEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;

private:
    QPointer<PanelWidgetBase> m_lastNewItem=nullptr;
    //QGraphicsItem *getReleaseItemAtClick(QMouseEvent *event);
    QList<PanelWidgetBase*> m_moduleList;
    std::list<int> m_list;
    bool m_isDragEnter=false;
    bool m_isCtrlPressed=false;

    //通信
    bool m_running = false;
    bool m_isUserMode{false};
    QMap<QString ,QMap<QString ,std::shared_ptr<BusDataFrame>>> m_cacheMap; //<通道，<id,BusDataFrame>>
    QTimer m_timer;
    bool isStartClock = false;

    //can通信
    QList<CanPeriodicMessage*> m_periodicMessages;
    CanConfigurationWidget *m_configWidget = nullptr;
    QMap<QString ,QMap<quint32,QList<QString>>> m_signal;  //<通道,<id,信号名>>  存储发送帧
    QMap<QString ,QMap<QString, QStringList>> m_someipSignal;  //<文件名,<interfaceid-instanceid,instance名称>>
    //flexray通信
    QList<FxrPeriodicMessage*> m_flexPeriodicMessages;
    FxrConfigurationWidget *m_FlexconfigWidget = nullptr;

    QList<EthernetPeriodicMessage*> m_someipPeriodicMessages;
    EthernetConfigurationWidget *m_someipConfigWidget = nullptr;

    QTabWidget *m_tabWidget = nullptr;


    void initConnect(PanelWidgetBase* widget);

    //虚线选择框...
    /// @date: 2024.08.22 change by jyq
    /// @brief:下面多为虚线选择框用的成员变量和函数
    enum Corner {
        None,
        TopLeft,
        TopRight,
        BottomLeft,
        BottomRight
    };
    void handleSelection();
    void moveSelectedFrames(const QPoint &newPos);
    void resizeDragRect(const QPoint &pos);
    void resizeSelectedFrames(const QRect &newRect);
    Corner detectResizeCorner(const QPoint &pos);
    void setResizeCursor(Corner corner);
    bool isClickOnChildWidget(const QPoint &pos) const;

    void updateScrollBarRanges();

    bool isDragging = false;
    bool isSelecting = false;
    bool hasSelection = false;
    bool isResizing = false;
    bool active=true;
    QPoint dragStart;
    QPoint resizeStart;
    QPoint offset;
    QRect dragRect = QRect(QPoint(0, 0), QPoint(0, 0));
    QRect originalRect;
    Corner resizeCorner;
    QList<QFrame *> selectedFrames;
    QHash<QFrame *, QPoint> frameStartPos;
    QHash<QFrame *, QSize> frameStartSize;
    int currentFrameIndex;

    QPair<QPoint,QPoint> m_horizontalAlignmentLine{{0,0},{0,0}};
    QPair<QPoint,QPoint> m_verticalAlignmentLine{{0,0},{0,0}};
    bool m_drawVerticalAlignmentLine{false};
    bool m_drawHorizontalAlignmentLine{false};
    PanelWidgetBase* p_CurrentMovingWidget;
    QList<PanelWidgetBase*> m_LastCopyControls;
    QList<QPoint> m_LastCopyControlsdPos;
    QAction* p_ActCopy;
    QAction* p_ActPaste;
    QMenu m_Menu1;
    QMenu m_Menu2;
    QPoint pastePos;
    PanelWidgetBase* p_LastClickControl = nullptr;
    PanelWindow* p_belongwindow=nullptr;
    void getControlGroupBoxdxdy(PanelWidgetBase* controlGpBox, const QList<PanelWidgetBase*>& controls, QList<QPoint>& dxdyPos);

private:
    void initShortCut();
    void convertControlType(PanelWidgetBase* control, ItemType type);
    void setControlLayBottom(PanelWidgetBase* control);


signals:
    /// @date: 2024.08.23 change by jyq
    /// @brief:clock组件控制信号发送停止，相应按钮状态也随之变更
    void sigReloadCustomComponent();
};
extern PeriodicMsgReceiver* pMsgReciever;

