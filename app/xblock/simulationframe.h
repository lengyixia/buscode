#ifndef SIMULATION_FRAME_H
#define SIMULATION_FRAME_H

#include <QtWidgets/QAction>
#include <QtWidgets/QFrame>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLabel>
#include <QGraphicsProxyWidget>
#include <QPoint>
#include <QEvent>
#include <QMenu>
#include "xcommtype.h"
//#include "inputname.h"
#include "iconfig.h"
//#include "replayfilter.h"
#include "saveconfiginterface.h"
//#include "xreplayworker.h"



class SimulationLink;
class SimulationView;
class MdiWindow;
class InputName;
class IProject;
class QGraphicsProxyWidget;
class XBlock;
class ReplayDialog;
class XIGBlockConfig;
class FR_XIGBlockConfig;
class QHBoxLayout;
class QVBoxLayout;
class LogViewDialog;
class PanelDialog;
class subWindowAction;
class ScheduleTableDialog;
class Lin_XIGBlockConfig;
class DiagnosticWindow;
class XDiagnosticBlock;

class FlatButton : public QPushButton
{
	Q_OBJECT

public:
	FlatButton(QWidget * parent = 0);
	int fattable = 1;

protected:
	void enterEvent(QEvent *e);
	void leaveEvent(QEvent *e);
#ifndef FRAME_PIC_WRAP
	void paintEvent(QPaintEvent *);
#endif
};
/// @date: 2023.06.02 change by mahg
/// @brief:添加一个背景Frame 类
class BackGraphicFrame final:public QFrame
{
   Q_OBJECT
public:
   explicit BackGraphicFrame(const QString&path,QWidget* parent=nullptr);
    void setPixPath(const QString& path);
    void paintEvent(QPaintEvent *)override;
private:
    QString graphicPath;
signals:
    void contextClicked(QContextMenuEvent* event);
    void doubleClicked(QMouseEvent *event);
private slots:
    void contextMenuEvent(QContextMenuEvent* event) Q_DECL_OVERRIDE;
    void mouseDoubleClickEvent(QMouseEvent *event) Q_DECL_OVERRIDE;
};

enum FrameType{
    RootFrame=0,
    LineUpFrame=1, //在线上方的Frame
    LineDownFrame=2 //在线下方的Frame
};

/// @date: 2023.06.02 change by mahg
/// @brief:修改此类的实现，把线和图标做为一体
class SimulationFrame : public QWidget
{
	Q_OBJECT
public:
    static QString multi_real;
    static const int grawidth =110, graheight = 145;
    static const int lineheight = 100,lintWidth=3;;
    explicit SimulationFrame(SimulationView *, XBlock *, QString,FrameType type, QString l2 = "", QString l3 = "", ItemType = ItemType::NULLITEM, QString bg=":images/frame.jpg", QWidget *parent = 0);
    virtual ~SimulationFrame();

    MdiWindow* NewMdiWindow(enum MdiWindowType w, QString prename = "");
	ItemType getType() {return type;}

    QPoint centerPos() {return pos() + QPoint(grawidth /2 , graheight /2);}
	void setPw(QGraphicsProxyWidget *p) {pw = p;}
    QGraphicsProxyWidget *getPw() {return pw;}
	void movePosition(QPoint);
    XBlock *getXb() {return m_xb;}
	bool isSimulator();
    int getLogger() {return m_isLogging;}
    void isConfigNamed(int i) {m_isConfigured = i;}
	bool isActived();

	virtual void fillMenu(QString, QString) {}
    virtual void fillMenu(MdiWindow *) {}
	virtual bool getIsPaused() {return true;}
	virtual void setLight(int){}
    void setCycleType(int type);

    const QList<MdiWindow *> &getMdiWindowList() const;
    void showMdiWindow(bool show);

    virtual void readConfig() {};
    virtual void saveConfig() {};

    void fileSaved(QString fileName);

    virtual void createMdiWindow(MdiWindowType mdiType, QString menuname = ""){}
private slots:
    virtual void on_firstButton_clicked();
    virtual void on_secondButton_clicked();
    virtual void on_thirdButton_clicked();
    virtual void on_button_clicked();

private:
	void drawSlFrameBackgroud(QStyleOption *option, QPainter *painter,ItemType type, bool isEnabled);

    QString m_currentLogFormat;    
protected:
    static QRect Labels[3], Buttons[3], Labels_main[3];
    static QString ButtonName[3], ButtonPic[3];
    QPushButton *pushButton[3];
	QGraphicsProxyWidget *pw;
	QLabel *label[3];
	MdiWindow *mdi[3] = {NULL, NULL, NULL};
	QMenu mainMenu;
	QAction *configurationAction = NULL, *traceW = NULL, *dataW = NULL, *graphicW = NULL;

	SimulationView *view;
    IProject *m_pro;
    XBlock *m_xb;
	ItemType type;
    BackGraphicFrame* backFrame;
    bool m_isLogging = false;
    int m_isConfigured = 1;
    QHBoxLayout *buttonLayout;
    QVBoxLayout *mainLayout;
    IniNode &m_sectionConfig;

	void addButton(int);
    void docontextMenuEvent(QContextMenuEvent* event);
    void domouseDoubleClickEvent(QMouseEvent *event);
	void Del();
	virtual void createContextmenu();
	virtual void doContext(QAction *selectedAction);
	virtual void doConfigWindow() {}
	void triggerLogger();

    QList <subWindowAction *> actionList;
    QList <MdiWindow *> mdiWindowList;
    void addWindowList(MdiWindow *w);
    void delFromWindowList(MdiWindow *w);


signals:

public slots:
	virtual void modifyWinName(QString, QString){}
	virtual void handle_rootDevNameUpdate(const QString &) {}
};

//根节点图标
class SimulationRootFrame: public SimulationFrame
{
	Q_OBJECT

private:
    QMenu dataMenu, m_delDataMenu, graphicMenu, m_delGraphicMenu;
    QAction *newDataW = nullptr, *newGraphicW = nullptr, *delGraphicW = nullptr;
	InputName *in;
	QIcon iconData, iconGraphic;
    QMap <QAction *, MdiWindow *>m_actionToMdiWindowMap;
    // delAction, action
    //显示按键和删除按键
    QMap <QAction *, QAction *> m_delActionMap;

    void preWindow(QMenu*, QAction*, QString);

private slots:
    void on_firstButton_clicked() override;
    void on_secondButton_clicked() override;
    void on_thirdButton_clicked() override;


    //根据右键菜单选择的事件删除窗口
    void removeMdiWindow(bool checked);
    void removeMdiWindowHelp(QAction *action);


public:
	explicit SimulationRootFrame(SimulationView*, XBlock *, QString, QString l2 = "Network", QWidget *parent = 0);
	~SimulationRootFrame(){}
    virtual void createContextmenu() override;
    virtual void doContext(QAction *selectedAction) override;
    virtual void doConfigWindow() override;
    virtual void fillMenu(MdiWindow *)override;
    virtual void fillMenu(QString, QString) override;
    void setLight(int v) override;




    void readConfig() override;
    void saveConfig() override;

    void createMdiWindow(MdiWindowType mdiType, QString menuname = "");

public slots:
	virtual void modifyWinName(QString, QString);
	virtual int modifyWinName(QMenu &, QString, QString);
	virtual void handle_rootDevNameUpdate(const QString &);
};

class SimulationRealFrame: public SimulationFrame
{
	Q_OBJECT

protected:
	QAction *pause = NULL;
	int maybe = 0;
	QList<QAction *> otherActions;
	int isPaused = 0;
	QIcon iconEn, iconDis;

private slots:
    void on_firstButton_clicked();
    void on_secondButton_clicked();
    void on_thirdButton_clicked();

public:
	explicit SimulationRealFrame(SimulationView *, XBlock *, QString, int maybe = 0, QString l2 = "ECU", QWidget *parent = 0);
	explicit SimulationRealFrame(SimulationView *, XBlock *, QStringList, QString l2 = "ECU", QWidget *parent = 0);
	~SimulationRealFrame(){}
	virtual void createContextmenu();
	virtual void doContext(QAction *selectedAction);
	virtual void doConfigWindow(){}
	SimulationRealFrame *container = NULL;
	bool getIsPaused() {return isPaused ? true : false;}

public slots:
	void setOtherActions(QStringList);
};

class SimulationVirtualFrame: public SimulationFrame
{
    Q_OBJECT
protected:
    QAction *remove = NULL, *changeName = nullptr;

public:
	SimulationVirtualFrame(SimulationView *, XBlock *, QString, QString, ItemType, QWidget *parent = 0);
	~SimulationVirtualFrame(){}

	virtual void createContextmenu();
	virtual void doContext(QAction *selectedAction);
	virtual void doConfigWindow();

signals:
    void nameChanged(QString newName);
};

//CAN预定义节点
class SimulationCanNodeFrame: public SimulationVirtualFrame
{
    Q_OBJECT
private:
	int isPaused = 0;

protected:
    QAction *status = NULL;

public:
    SimulationCanNodeFrame(SimulationView *, XBlock *, QString, QString l2 = "", QWidget *parent = 0);
    ~SimulationCanNodeFrame();

    virtual void createContextmenu() override;
    virtual void doContext(QAction *selectedAction) override;
    virtual void doConfigWindow() override;

    XIGBlockConfig *igBlockConfig = nullptr;

private slots:
    void on_firstButton_clicked() override;
    void on_secondButton_clicked() override;
    void on_thirdButton_clicked() override;
};

class SimulationLinNodeFrame: public SimulationVirtualFrame
{
    Q_OBJECT
private:
    int isPaused = 0;

protected:
    QAction *compile = nullptr, *status = nullptr;

public:
    SimulationLinNodeFrame(SimulationView *view, XBlock *block, QString label1, QString label2 = "", QWidget *parent = nullptr);
    ~SimulationLinNodeFrame();

    virtual void createContextmenu();
    virtual void doContext(QAction *selectedAction);
    virtual void doConfigWindow();

    Lin_XIGBlockConfig *igBlockConfig = nullptr;
};

//Flexray预定义节点
class SimulationFRNodeFrame: public SimulationVirtualFrame
{
    Q_OBJECT
private:
    int isPaused = 0;

protected:
    QAction *compile = nullptr;
    QAction *status = nullptr;

public:
    SimulationFRNodeFrame(SimulationView *, XBlock *, QString, QString l2 = "", QWidget *parent = nullptr);
    ~SimulationFRNodeFrame();

    virtual void createContextmenu() override;
    virtual void doContext(QAction *selectedAction) override;
    virtual void doConfigWindow() override;

    FR_XIGBlockConfig *igBlockConfig = nullptr;

private slots:
    void on_firstButton_clicked() override;
};

//CAN 自定义节点
class SimulationCanIgbFrame: public SimulationVirtualFrame
{
private:
	XIGBlockConfig *igBlockConfig = NULL;

public:
    SimulationCanIgbFrame(SimulationView *, XBlock *, QString, QString l2 = "", QWidget *parent = 0);
    ~SimulationCanIgbFrame();

	virtual void doConfigWindow();
    virtual void createContextmenu();
};

class SimulationFRIgbFrame: public SimulationVirtualFrame
{
public:
    SimulationFRIgbFrame(SimulationView *, XBlock *, QString, QString l2 = "", QWidget *parent = 0);
    ~SimulationFRIgbFrame();

    virtual void doConfigWindow();
    virtual void createContextmenu();

private:
    FR_XIGBlockConfig *m_configDialog = NULL;
};


//回放节点
class SimulationReplayFrame: public SimulationVirtualFrame 
{ 
	Q_OBJECT

protected: 
    ReplayDialog *m_replayDialog = NULL;
	//LogViewDialog *d = NULL;
	
public: 
	SimulationReplayFrame(SimulationView *, XBlock *, QString, QString l2="", QWidget *parent = 0); 
    ~SimulationReplayFrame();

	virtual void doConfigWindow(); 
	virtual void createContextmenu();
	void mouseDoubleClickEvent(QMouseEvent *);


public slots:
    void on_firstButton_clicked();
    void on_secondButton_clicked();
    void on_thirdButton_clicked();
    void replayStartFail();
//    void setButtonStatus(ReplayState s);
    void setAllButtonDisable();

signals:
//    void setReplayConfig(ReplayConfig*);
	void emitReplay(int);
	void emitStop();

private:
    void setButtonDisable(int index);
    void setButtonEnable(int index);
    void createReplayControlButtons(int idx);
    QPushButton *m_replayButton[3];
}; 

//#ifdef DIAGNOSTICS_SUPPORT
class SimulationDiagnosticFrame: public SimulationVirtualFrame
{
public:
    SimulationDiagnosticFrame(SimulationView *, XBlock *, QString name, QString l2 = "",  QWidget *parent = 0);
    ~SimulationDiagnosticFrame();
    void fillConfig();
    void feedbackConfig(int idx, int seqNumber);
    void on_firstButton_clicked();
protected:
    virtual void doConfigWindow();
    virtual void createContextmenu();
    void mouseDoubleClickEvent(QMouseEvent *);
//    DiagnosticDialog
    DiagnosticWindow *m_udsDialog = nullptr;

    void creatediagnoseControlButton(int idx);
private:
    IniNode &m_sectionConfig;
    QPushButton *m_diagnoseButton[3];
    void setButtonDisable(int index);
    void setButtonEnable(int index);
    void creatediagnoseControlButtons(int idx);
}; 
//#endif

class SimulationPanelFrame : public SimulationVirtualFrame
{
    Q_OBJECT

public:
    SimulationPanelFrame(SimulationView *, XBlock *, QString, QString l2="", QWidget *parent = 0);
    ~SimulationPanelFrame();
    void fillConfig();
    void feedbackConfig(int idx, int seqNumber);

protected:
    virtual void doConfigWindow();
    virtual void createContextmenu();
    void mouseDoubleClickEvent(QMouseEvent *);

private:
    PanelDialog *m_panelDialog = nullptr;
    IniNode &m_sectionConfig;

private slots:
    void ChangeDialogName(QString newName);
};

class SimulationScheduleFrame : public SimulationVirtualFrame
{
    Q_OBJECT

public:
    SimulationScheduleFrame(SimulationView *view, XBlock *block, QString name, QString label2 = "", QWidget *parent = nullptr);
    ~SimulationScheduleFrame();
    void fillConfig();
    void feedbackConfig(int idx, int seqNumber);
    ScheduleTableDialog *scheduleTableDialog() const { return m_scheduleDialog; }

protected:
    void doConfigWindow() override;
    void createContextmenu() override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    ScheduleTableDialog * m_scheduleDialog = nullptr;
    IniNode &m_sectionConfig;
};

class QCustomEvent: public QEvent 
{ 
public: 
	void *data; 
	QCustomEvent(QEvent::Type t): QEvent(t) {} 
	~QCustomEvent() {data = NULL;} 
};
#endif // FRAME_H
