#ifndef XBLOCK_H
#define XBLOCK_H

#include <QObject>
#include <QList>
#include <QMap>
#include <QTimer>
#include <QElapsedTimer>
#include <QMutex>
#include <QThread>
#include <QTextStream>
#include <QThread>
#include <QSharedPointer>

#include "simulationframe.h"
#include "xtrigger.h"
#include "xbusframe.h"
#include "iconfig.h"
#include "framedata.h"
//#include "xreplayworker.h"
#include "appsingleton.h"
#include "totalmessage.h"
#include "saveconfiginterface.h"
//#ifdef Q_PLATFORM_WIN
#include "xsendworker_win.h"
//#else
//#include "xsendworker.h"
//#endif

class XIGBlockConfig;
class SimulationFrame;
class SimulationView;
class IProject;
class XFrameLogger;
class XBlock;

class XBlock : public QObject, public SaveConfigInterface
{
	Q_OBJECT
public:
    enum BlockType {
		Unknown					= 0x0,
		NetworkNode				= 0x1,
		InteractiveGenerator	= 0x2,
		Replay					= 0x3,
		Root					= 0x4,
		Real					= 0x5,
        Diagnostic              = 0x6,
        Panel                   = 0x7,
        ScheduleTable           = 0x8,
	};

	enum frameMode {
		Rx = 0,
		Tx = 1,
		Native
	};

    explicit XBlock(/*SimulationView *, */QString/*, SimulationFrame *s = NULL, BlockType type = BlockType::Unknown*/, int interval = 1, QObject *parent = 0);
	virtual ~XBlock();

	bool isActived() {return (m_worker->m_timerState == XSendWorker::TimerRunning);}
	void setBus(int bus) { m_bus = bus; }
	int bus() { return m_bus; }
	void setType(BlockType type) { m_type = type; }
	BlockType type() { return m_type; }
	void setName(QString name) { m_name = name; }
	QString getName() { return m_name; }
	SimulationFrame *getFrame() {return m_sf;}
    void newFrame(FrameDataWrapper &fdWrapper, frameMode mode = Native);
    void setSequenceNumber(char s) {m_sequenceNumber = s;}
    int sequenceNumber() const {return m_sequenceNumber;}
	unsigned char getId() {return m_id;}
	SimulationView *getView(){return m_view;}
	XSendWorker *getWorker() {return m_worker;}
	XSendWorker::TimerState getTimerState() {return m_worker->m_timerState;}
	bool isPaused(){return m_sf->getIsPaused();}
	//void dropOldFile();
    XFrameLogger *logger() { return m_pLogger; }
	
	QList<XFrameData> &getSendDataCyclicMap() {return m_sendingDataCyclic;}
	QList<XFrameData> *getSendDataCyclicRef() {return &m_sendingDataCyclic;}

    void clearSendDataCyclic();
    void appendSendDataCyclic(const XFrameData &frame, bool isFromConfig);
    void removeSendDataCyclic(int position);
    void enableSendDataCyclic(bool enable, bool isEventInclude = false);
    int getSendDataIndexById(quint32 id);
    int getSendDataIndexByName(QString msgName);
    XFrameData* getSendDataFrameById(quint32 id);
    XFrameData* getSendDataFrameByName(QString msgName);
	// only remove the first id matched item
    void removeSendDataCyclicById(quint32 id);
    void removeNodeMessage();
    void enableSendDataCyclicById(quint32 id, bool enable);
    void updateSendDataCyclicById(quint32 id, const XFrameData &frame);
    void updateSendDataCyclicByName(QString msgName, const XFrameData &frame);

	void isConfigNamed(int i) {m_sf->isConfigNamed(i);}

    virtual void active();
    virtual void deActive();
    virtual void feedbackConfig() {}

    virtual void fillWindow() {}
    virtual void fillWindow(IniNode &) {}
    virtual void onDevConnectedInternal() {}
    virtual void onDevDisconnectedInternal() {}

    QList<XFrameData> m_sendingDataCyclic;
    QMutex sendCyclicMutex;

    QMap<QString, QSharedPointer<XFrameData>> m_nodeMsgs;
    QMap<QString, QSharedPointer<XFrameData>> * getNodeMsgsPointer();

public slots:
	void setTimerState(XSendWorker::TimerState s);

signals:
	void sigSetTimerState(XSendWorker::TimerState s);
	void stopWorker();
	void sendFrame(const XBusFrame *, int);
    void recvFrame(const FrameDataWrapper &fdWrapper);
    void sendDataStateChage();
private slots:

private:
	void logToFile(const FrameData &, const char *);

	QString m_name;
	BlockType m_type;
	int m_bus;
	QList<XBusFrame *> m_receivedFramePtrs;
	QThread *m_workerThread;
	XSendWorker *m_worker;
    XFrameLogger *m_pLogger;
	
protected:
	SimulationView *m_view = NULL;
	SimulationFrame *m_sf = NULL;
    IProject *m_pro = nullptr;
	unsigned char m_id = 0;
    int m_sequenceNumber = 0;
//    IniNode &m_sectionConfig;
    QString sapyPath = "";
    // SaveConfigInterface interface
public:
    void readConfig() = 0;
    void saveConfig() = 0;
    const QString &getSapyPath() const;
    void setSapyPath(const QString &newSapyPath);
};
Q_DECLARE_METATYPE(XBlock *);

///根节点类
class XRootBlock : public XBlock
{
public:
	XRootBlock(SimulationView *, QString);
    ~XRootBlock();
    virtual void fillWindow(IniNode &);
    void readConfig();
    void saveConfig();
};

//真实节点类
class XRealBlock : public XBlock
{
private:
	QStringList nameList;

public:
	XRealBlock(SimulationView *, QString, int maybe = 0);
	XRealBlock(SimulationView *, QStringList);
	QStringList &getNames() {return nameList;}
    void readConfig(){}
    void saveConfig(){}
};


class XVirBlock : public XBlock
{
	Q_OBJECT

protected:    
	int m_initCount = 0;

public:
	XVirBlock(SimulationView *, QString, SimulationFrame *s, BlockType);
    void readConfig() override;
    void saveConfig() override;
};

//class XReplayBlock : public XVirBlock
//{
//	Q_OBJECT

//public:
//	XReplayBlock(SimulationView *, QString);
//    ~XReplayBlock();

//    void startReplay();
//    void pauseReplay();
//    void stopReplay();
//signals:
//    void stopWorker();

//public slots:

//private:
//    /// @date: 2023.01.09 change by mahg
//    /// @brief:线程在replayworker中定义
////    XReplayWorker *m_replayWorker;
//    quint64 m_curIndex = 0;

//};




#endif // XBLOCK_H





