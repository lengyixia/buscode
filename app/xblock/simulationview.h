#ifndef SIMULATIONVIEW_H
#define SIMULATIONVIEW_H

#include <QGraphicsView>
#include <QMutex>
#include "xcommtype.h"
#include "iconfig.h"
#include <QSharedPointer>

//#include "saveconfiginterface.h"

//#define SUPPORT_GVMOVE
class subWindowAction;
class QGraphicsScene;
class QEvent;
class IProject;
class QAction;
class QMenu;
class XBlock;
class DbWindow;
class QPoint;
class SimulationWindow;
class SimulationAdd;
class SimulationView: public QGraphicsView
{
	Q_OBJECT

public:
	static const char *prefix;
	static const int DEL_ITEM_EVENT = 1234;
    explicit SimulationView(IProject *, int, QWidget *parent = nullptr);
	~SimulationView();
    QGraphicsScene *get_scene() {return m_mainScene;}
    void adjustScene(QSize &);
    int viewHeight(){return m_initSceneSize.height();}
	IProject *getProject() const {return pro;}
    XBlock *getRoot() {return m_rootBlock;}
//	bool alreadyHasRealnode(QString);
//  bool checkItemName(QString);
    QString getRootNodeName() {return m_rootNodeName;}
	int getIdx() const {return idx;}

    QSize getInitSize() const;
    void setInitSize(const QSize &value);

    void del(XBlock *);  // block belongs to SimulationView
    QList<XBlock *> xbs;

    void readConfig() ;
    void saveConfig() ;

    const QList<XBlock *> &getXbs() const;

    SimulationWindow *simulationWindow() const;
signals:

public slots:
    //画基线
    void PainBaseLine(QPoint start, int lineLeng);
    void repainWindow();// 绘图

    XBlock* newItem(ItemType type, QString itemName, int maybe = 0);
    XBlock* newRootItem(const QString&);
    XBlock* newVirtualItem(ItemType type, QString itemName = "Unnamed");
	XBlock* newRealItem(QStringList n);
    void customEvent(QEvent* event)Q_DECL_OVERRIDE;
    bool alreadyHasRealnode(const QString &realNode);
#ifdef SUPPORT_GVMOVE
    void zoom(float scaleFactor);
    void zoomIn();
    void zoomOut();
#endif

protected:
#ifdef SUPPORT_GVMOVE
    void wheelEvent(QWheelEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
#endif

private:
    const QString m_rootNodeName;
    QGraphicsScene *m_mainScene = NULL;
    QGraphicsLineItem* BasicLine=nullptr;
	int idx;
	IProject *pro;
    const int baseLineStartX=100;
    const int baseLineStartY=350;
    const int baseLineLengPerItem=150;
    const int baseLineWidth=4;
    int baseLineInitLeng=50;
    int m_seqNumber = -1;
    QSize m_initSceneSize;
	int rPos = 0, vPos = 0;
    QMenu *m_rootContexMenu;
    QAction *m_preDefinedNodeAction = nullptr;
    QAction *m_igbNodeAction = nullptr;
    QAction *m_replayNodeAction = nullptr;
    QAction *m_udsNodeCanAction = nullptr;
    QAction *m_panelNodeAction = nullptr;
    QAction *m_scheduleTableAction = nullptr;
//    QAction *m_diagnoseAction = nullptr;
//    QAction *m_udsNodeDoIPAction = nullptr;
	QMutex m;
    /// @date: 2023.06.16 change by mahg
    /// @brief:界面绘图逻辑修改
//不能使用智能指针，因为QGraphicsProxyWidget和 智能指针指向同一个对象，关闭时会重复释放内存
//    QSharedPointer<XBlock> m_rootBlock=nullptr;
//    QSharedPointer<SimulationAdd> SiaddButton=nullptr;
    XBlock* m_rootBlock=nullptr;

//    QList<XBlock*> virtualBlockList;//虚拟节点列表
//    QList<XBlock*> realBlockList;
    IniNode &m_iniNodeSetting;
    DbWindow *dbWin;
    SimulationWindow *m_simulationWindow = nullptr;
    SimulationAdd* SiaddButton=nullptr;
#ifdef SUPPORT_GVMOVE
    qreal m_zoomDelta = 0.1;
    qreal m_scale = 1.0;
    qreal m_translateSpeed = 1.0;
    bool m_bMouseTranslate = false;
    QPoint m_lastMousePos;
    Qt::MouseButton m_translateButton = Qt::LeftButton;

    void translate(QPointF delta);
#endif
    QGraphicsProxyWidget* AddOneBlock(XBlock *xb);

    QGraphicsProxyWidget* rootNode=nullptr;
    QGraphicsProxyWidget* addItem=nullptr;
    QList<QGraphicsProxyWidget*> virtualBlockList;
    QMap<QGraphicsProxyWidget*,XBlock*> realBlockList;
	void setupUi();
	void initLayout();
	void doContextMenu(QAction *);
    bool isNearBaseline(const QPoint &pos);
    QString configVirName(ItemType type, QString);
    XBlock* newItemFromConfigFile(ItemType itemType, QString blockName, int maybe = 0);
    XBlock* createXBlock(ItemType itemType, QString blockName, int maybe,bool fromConfig);
protected:
	void resizeEvent(QResizeEvent* evt) override;
	void contextMenuEvent(QContextMenuEvent* event) Q_DECL_OVERRIDE;
	void mouseDoubleClickEvent(QMouseEvent *)Q_DECL_OVERRIDE;
};
#endif // SIMULATION_H
