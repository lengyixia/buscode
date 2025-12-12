#ifndef BSCORE_H
#define BSCORE_H
#include "msgfilter.h"
#include "eventThread.h"
#include "SysVar.h"
#include "blflogwritter.h"
#include "csvwriter.h"
#include <QSharedPointer>
#include <functional>
#include <QMetaType>
#include <algorithm>
#include <QDebug>
#include <QTimer>
#include <QObject>
#include <QList>

class PanelWidgetBase;
using CharVector = std::vector<char>;
struct PanelNeedPara
{
    QString chnName;
    quint32 msgId;
    QString sigName;
    double phyValue;
    PanelWidgetBase *pPanelControl;
    QVariant sysVar;
    unsigned long long rawvalue;
    CharVector someipRawvalue;
};
Q_DECLARE_METATYPE(PanelNeedPara*)

class BsMessage
{
public:
    BsMessage(const FrameDataWrapper &frameWrapper)
    {
        m_frameData = frameWrapper.m_fdPtr;
        m_data = frameWrapper.m_fdPtr.data()->data;
    }
    BsMessage() {}

    QByteArray m_data = {65,64};
    int m_type = 1;
    QSharedPointer<FrameData> m_frameData;
};
Q_DECLARE_METATYPE(BsMessage)
Q_DECLARE_METATYPE(BsMessage*)

// add a wrapper that allows to access the BsMessage from PythonQt
class BsMessageWrapper : public QObject
{
    Q_OBJECT

public Q_SLOTS:
    // add a constructor
    BsMessage *new_BsMessage() { return new BsMessage(); }
    BsMessage *new_BsMessage(const FrameDataWrapper &frameWrapper) { return new BsMessage(frameWrapper); }

    // add access methods
    QByteArray data(BsMessage *o) { return o->m_data; }
    void setData(BsMessage* o, const QByteArray& data) { o->m_data = data; }
    int getSignalRawValue(BsMessage* o, const QString &signalName);
    double getSignalPhyValue(BsMessage* o, const QString &signalName);
};

class BsSignalInfo
{
public:
    BsSignalInfo() {};
    BsSignalInfo(const FrameDataWrapper &frameWrapper, const QString &sigName) {
        m_sigInfo = frameWrapper.m_fdPtr->sigs.value(sigName);
        m_name = sigName;
    }

    SigValueInfo m_sigInfo;
    QString m_name;
};
Q_DECLARE_METATYPE(BsSignalInfo*)
Q_DECLARE_METATYPE(BsSignalInfo)

class BsSignalInfoWrapper : public QObject
{
    Q_OBJECT

public Q_SLOTS:
    // add a constructor
    BsSignalInfo *new_BsSignalInfo() { return new BsSignalInfo(); }
    BsSignalInfo *new_BsSignalInfo(const FrameDataWrapper &frameWrapper, const QString &sigName) { return new BsSignalInfo(frameWrapper, sigName); }

    // add access methods
    double getRawValue(BsSignalInfo* o) {
        return o->m_sigInfo.rawValue;
    }

    double getPhyValue(BsSignalInfo* o) {
        return o->m_sigInfo.phyValue;
    }

    QString getName(BsSignalInfo* o) {
        return o->m_name;
    }

};


Q_DECLARE_METATYPE(BsSignalInfoWrapper *)

struct ThreadFunctionBinding
{
    QString functionName;
    EventThread *thread;

    bool operator==(const ThreadFunctionBinding &binding) {
        if (this->functionName == binding.functionName && this->thread == binding.thread)
            return true;
        return false;
    }

};
Q_DECLARE_METATYPE(ThreadFunctionBinding *)

class BsCore : public QObject
{
    Q_OBJECT

public:
    enum eventType
    {
        eTimer,
        eMessage,
        eKey,
        eStart,
        eStop,
        eSignal,
        eSignalUpdate,
        ePanelValue,
        eSysVar,
        eUds,
        eFrame/*sendMessage、Somulation界面对信号修改会触发该信号，用于对输入控件进行刷新*/,
        ePanelInputControl
    };

    struct ModuleInfo
    {
        ModuleInfo(const QString& name=""):m_currentModuleName(name){};
        // < key:eventType, value: < key:eventName, value:eventFucName > >
        QHash<BsCore::eventType, QHash<QString, QString>> registerFucs;
        // < key:timerName, value:QTimer pointer >
        QHash<QString, QTimer*> timerMap;
        QVariant parent;
        int parentType; //reserved para;
        // < key:message ID, value:signal name vector >
        QHash<QString, QVector<QString>> registerSignals;
        //QHash<QString, QVector<QString>> registerSysVars;
        //QString scriptPath;
        QStringList m_scriptPathList;
        QStringList m_sapyPathList;

        bool isLogging = false;
        bool m_isInstalled = false;
        QString logFileName;
        MsgFilter msgFilter;
        QString m_currentModuleName;

    };

    BsCore(QObject *parent = nullptr);
    ~BsCore();
    bool getRegisterFuc(const QString &moduleName, eventType type, QVariant para, QString &fucName);
    bool getRegisterFucByModule(const QString &moduleName, eventType type, QVariant para, QString &fucName);
    void addNodeFile(const QString &filePath, QString nodeName);
    void addSapyFile(const QString &filePath, const QString &channelName);
    void removeNodeFile(const QString &filePath, QString nodeName);
    void removeSapyFile(const QString &filePath, const QString &channelName);
    void addNodeFiles(const QStringList &filePathList, QString nodeName);
    void deleTest(QString nodeName);
    void transToStrPara(BsCore::eventType type, const QVariant &para, QString &strPara);
    bool moduleExist(const QString &moduleName) { return m_modulesInfo.contains(moduleName); }
    void deleteModule(QString moduleName);
    PyContainer *container() const;
    QString curChannel = "CAN-1";
    const QHash<QString, ModuleInfo>& getModuleInfoHash() const;


public slots:
    void log(const QString &msg);
    int registerFuc(int type, const QString &fucName, const QString &para);
    int registerFuc(int type, const QString &fucName, const QString &panelName, const QString &moduleName);
    QString newTimer(const QString &timerName, const QString &moduleName);
    int setTimer(const QString &timerName, int msecs, const QString &moduleName,bool isSigleShot=false);
    int deleteTimer(const QString &timerName, const QString &moduleName);
    int sendFrame(QString busName, quint32 slotID, QByteArray data);
    int sendCanFrame(QString busName, quint32 slotID, QByteArray data,quint8 option);
    int updateFrameByName(QString frName, QByteArray data, QString moduleName);
    int updateFrameById(quint32 slotId, QByteArray data, QString moduleName);
    int updateSignalByName(QString frName, QString sigName, double phyValue, QString moduleName);
    int updateSignalById(quint32 slotId, QString sigName, double phyValue, QString moduleName);

    //Flexray
    int updateFlexrayFrame(QString frName, QByteArray data, QString moduleName);
    int updateFlexrayFrame(qint32 slotId, qint16 baseCycle, qint16 cycleRepetition, QByteArray data, QString moduleName);
    int updateFlexraySignal(QString frName, QString sigName, double phyValue, QString moduleName);
    int updateFlexraySignal(quint32 slotId, qint16 baseCycle, qint16 cycleRepetition, QString sigName, double phyValue, QString moduleName);

    QVariant eventOperation(BsCore::eventType type, const QVariant &para);//所有注册函数调用入口
    QVariant eventOperationByModule(const QString &moduleName, BsCore::eventType type, const QVariant &para);
    int setCanFrequency(QString busName, int frequency);
    int setCanEnable(QString busName, bool enable);
    int sendProtocolEnableMsg();
    int setCanFdOption(QString busName, bool canFdEnable, bool brsEnable, int arbiRate, int dataRate);
    void handleCmdResponse(const QByteArray &raw);
    bool isArrayDifferent(QByteArray newArray, QByteArray oldArray);

    //diagnostic fuctions
    QVariantList syncDiaRequest(const QString &serviceName, int timeout = 3000);
    int setServiceDataDirectly(const QString &serviceName, const QByteArray &rawData);
    int startUdsService(const QString &serviceName);
    int startUdsServiceGroup(const QString &groupName);
    void messageBox(const QString &title,const QString &text);

    //do can
    int setDoCanIds(const QString &channelName,const int &requestId, const int &responseId);
    int sendDoCanRawData(const QString &channelName,const QByteArray &rawData);
    QVariantList recvDoCanData(const QString &channelName);
    int sendLinRawData(const QString &channelName,uint8_t id,const QByteArray &data,uint8_t autoChecksum=1);
    //do lin
    int setDoLinMode(const QString &channelName,const bool &isSlaveMode);
    int setDoLinMasterNad(const QString &channelName,const int &nad);
    int sendDoLinRawData(const QString &channelName,const QByteArray &rawData);
    QVariantList recvDoLinData(const QString &channelName);
    //do ip
    int setLogicAddress(const int &srcAddr,const int &targetAddr);
    int setDoipRoutingActiveType(const int &type);
    int connectToEcu(const QString &ecuIpAddress,const int &ecuPort);
    int setDoipMaxRespTime(const int &ms);
    int setTcpBlockedConnect(const bool &isBlocked);
    int setDoipUserSrcIp(const bool &enable,const QString &ip,const int &port);
    QVariantList sendDoipRequest(const int &serviceId,const QByteArray &requestData);
    // log interface
    int setLogFileName(const QString &filename, const QString &moduleName);
    int startLogging(const QString &moduleName);
    int stopLogging(const QString &moduleName);
    int appendPassFilter(quint64 key, const QString &moduleName);
    int removePassFilter(quint64 key, const QString &moduleName);
    int clearPassFilter(const QString &moduleName);
    int appendBlockFilter(quint64 key, const QString &moduleName);
    int removeBlockFilter(quint64 key, const QString &moduleName);
    int clearBlockFilter(const QString &moduleName);
    //csv
    int openCsvFile(const QString &filePath);
    int csvLogWriteRow(const QStringList &rowData);
    int closeCsvFile();

    /// @date: 2023.02.13 change by MAHG
    /// @brief:python还没找到传递C++枚举值的办法，传递整形量，在函数里转化成枚举值
    //    int setActivedFilter(MsgFilter::FilterType t, const QString &moduleName);
    int setActivedFilter(int t, const QString &moduleName);

    //接收总线消息
    void recvRawMsg(const PDataFrames &dataframes);
    void processMessage(const std::shared_ptr<BusDataFrame>& msg);
    void processSignal(const std::shared_ptr<BusDataFrame>& msg,const QString signame);
    void logRawMsg(const PDataFrames &dataframes);

    QString formatHexNumber(uint64_t input);
    QString formatByteArray(const QByteArray *pba);
    bool byteArrayPy2Cpp(QByteArray data)
    {
        m_byteArrayData = data;
        return true;
    }
    QByteArray byteArrayCpp2Py()
    {
        return m_byteArrayData;
    }

    QList<QVariant> listCpp2Py()
    {
        QList<QVariant> l;
        l.append(0x01);
        l.append(0x00);
        l.append(0x02);
        l.append(0x00);
        return l;
    }

    QList<BsMessage> customTypeListCpp2Py()
    {
        QList<BsMessage> l;
        {
            BsMessage m;
            m.m_data = QByteArrayLiteral("\x11\x22");
            l.append(m);
        }
        {
            BsMessage m;
            m.m_data = QByteArrayLiteral("\x33\x44");
            l.append(m);
        }
        return l;
    }

    QVariantList customTypeVariantListCpp2Py()
    {
        QVariantList l;
        {
            BsMessage m;
            m.m_data = QByteArrayLiteral("\x11\x22");
            auto arg = QVariant::fromValue(m);
            l.append(arg);
        }
        {
            BsMessage m;
            m.m_data = QByteArrayLiteral("\x33\x44");
            auto arg = QVariant::fromValue(m);
            l.append(arg);
        }
        return l;
    }

    void getCurChannel(const QString &name)
    {
        curChannel = name;
    }
    int setSysVarValue(const QString &sysVarName,const QVariant &newValue);
    QVariant getSysVarValue(const QString &sysVarName);
    bool loadDb(const QString &channelName,const QString &fileFullName);
    QString onAddEcuNodeByScript(const QString &ecuWindowName,
                                 const QString &channelName,
                                 const QString &nodeName,
                                 const QString &linNodeType);
    QString onAddSendMessageByScript(const QString &messgeWindowName,
                                 const QString &channelName,
                                 const QString &messageName);
    QString onNewEcuWindowByScript(const QString &windowType);//windowType=CAN LIN FR
    QString onNewMessageWindowByScript(const QString &windowType);//windowType=CAN LIN FR

signals:
    void frameReceived(QVariant);
    void rawSend(const QByteArray &ba);
    void pyTimeout(const QString &timerName);
    void eventTrigger(BsCore::eventType type, const QVariant &para);
    void eventTriggerByModule(const QString &moduleName, BsCore::eventType type, const QVariant &para);
    void regisetPanelFuc(const QString &fucName,const QString &para,const QString &moduleName);
    void deleRegisteredPanelFunc(const QString &fucName,const QString &para);
    void sigSysVarUpdated();
    void sigStartUdsService(const QString &serviceName,int &result);
    void sigStartUdsServiceGroup(const QString &groupName,int &result);
    void sigShowInfoOnConsole(const QString &info);//python ide console
    void sigShowWarningOnConsole(const QString &warn);
    void sigShowErrorOnConsole(const QString &error);
    void sigLoadDb(const QString &channelName,const QString &fileFullName,bool &result);
    void sigAddEcuNodeByScript(const QString &ecuWindowName,
                               const QString &channelName,
                               const QString &nodeName,
                               const QString &linNodeType,
                               QString &result);
    void sigNewEcuWindowByScript(const QString &windowType,QString &result);//windowType=CAN LIN FR
    void sigNewMessageWindowByScript(const QString &windowType,QString &result);//windowType=CAN LIN FR
    void sigAddSendMessageByScript(const QString &messgeWindowName,
                                   const QString &channelName,
                                   const QString &messageName,
                                   QString &result);


public:
    QMutex m_containerMutex;
    QList<SysVar> m_sysVarList;
    QVariant eventUdsDataOperation(const QString &moduleName, BsCore::eventType type, const QVariant &udsDataPtrVar);
private:
    QByteArray m_byteArrayData{QByteArrayLiteral("\x11\x22\x00\x44\x55\x00")};
    QHash<QString, ModuleInfo> m_modulesInfo ;
    PyContainer *m_container=nullptr;
    QString m_currentModuleName = "";
    //注册回调函数时用来保存函数名
    QHash<eventType, std::function<void(int, const QString &, const QString &)>> m_registerFucMap;
    QHash<eventType, std::function<QVariant(const QString &, BsCore::eventType , const QVariant &)>> m_eventOperationMap;

    BsCore& operator=( const BsCore& ) = delete;
    void initFucMap();

    //! all register event @param para may have different formats, need to parse in different ways
    void registerDefaultEvent(int type, const QString &fucName, const QString &para);
    void registerTimerEvent(int type, const QString &fucName, const QString &para);
    void registerSignalEvent(int type, const QString &fucName, const QString &para);
    void registerMessageEvent(int type, const QString &fucName, const QString &para);
    void registerKeyEvent(int type, const QString &fucName, const QString &para);
    void registerPanelEvent(int type, const QString &fucName, const QString &para);
    void registerSysVarChangedEvent(int type, const QString &fucName, const QString &sysVarName);
    void registerUdsDataProcessEvent(int type, const QString &fucName, const QString &udsServiceName);

    QVariant eventDefaultOperation(const QString &moduleName, BsCore::eventType type, const QVariant &para);
    QVariant eventMessageOperation(const QString &moduleName, BsCore::eventType type, const QVariant &para);
    QVariant eventSignalOperation(const QString &moduleName, BsCore::eventType type, const QVariant &para);
    QVariant eventSysVarOperation(const QString &moduleName, BsCore::eventType type, const QVariant &sysVarPtr);


    EventThread *getEventThread(QString moduleName, QString funName);
    void killThreads();

    QByteArray m_protocolIdArray;
    QVector<bool> m_isProtocolEnable;
    QMap<int, bool> m_protocolIdMap;
    //para1: moduleName  para2: thread with function name
    QMap<QString, QList<ThreadFunctionBinding *>> threadsManager;
    bool m_isLogging = false;
    BlfLogWritter *m_blfLogger = nullptr;
    AscLogWritter *m_ascLogger = nullptr;
    int m_maxLogFileNumber = 1; //日志个数（存满一个文件就往下一个文件存）
    int m_maxLogFileSize = 100; //每个日志文件的大小（单位：M）
    QVariant m_invalidVar{"Invalid system variable name."};
    long long m_doipCurInstance{0};
    CsvWriter *m_csvWriter{nullptr};
};

#endif // BSCORE_H
