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

/**
 * @brief The BsCore class：Python和qt之间通信的类，这个类注册到PyhonQt中以后，Python脚本可根据bscore
 * 字符串名和方法名调用BsCore里的方法，C++Qt端的实现类是BsCore，中间的沟通桥梁是PythonQt库，另一端是Pyhon脚本，
 * 从而实现了Python脚本调用C++Qt的功能。
 */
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
    /**
     * @brief registerFuc：从Python脚本中注册一个Python回调函数
     * @param type：事件类型
     * @param fucName：函数名称
     * @param para：用于指定该函数的用途，比如用于处理诊断数据时该参数为诊断服务的名称
     * @return
     */
    int registerFuc(int type, const QString &fucName, const QString &para);
    int registerFuc(int type, const QString &fucName, const QString &panelName, const QString &moduleName);
    /**
     * @brief newTimer：创建一个定时器
     * @param timerName：用户设定的定时器名称
     * @param moduleName：模块名称，比如"CAN1",现默认都绑定在第一个端口，不用在不同模块之间切换
     * @return ：定时器名称
     */
    QString newTimer(const QString &timerName, const QString &moduleName);

    /**
     * @brief setTimer：设定定时器周期和启动定时器
     * @param timerName：设定对象，
     * @param msecs：定时器周期，毫秒
     * @param moduleName：模块名称
     * @param isSigleShot：定时器是否只溢出一次
     * @return ：0=成功，其他=失败
     */
    int setTimer(const QString &timerName, int msecs, const QString &moduleName,bool isSigleShot=false);

    /**
     * @brief deleteTimer：删除定时器
     * @param timerName：被删除定时器名称
     * @param moduleName：模块名
     * @return ：0=成功，其他=失败
     */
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

    /**
     * @brief startUdsService：启动诊断模块里的某个UDS诊断服务
     * @param serviceName：诊断服务名称，需要从诊断界面右击复制名称
     * @return ：0=成功，其他=失败
     */
    int startUdsService(const QString &serviceName);

    /**
     * @brief startUdsServiceGroup：启动诊断模块里的某个UDS诊断服务组
     * @param groupName：诊断服务组名称，需要从诊断界面右击复制名称
     * @return ：0=成功，其他=失败
     */
    int startUdsServiceGroup(const QString &groupName);

    /**
     * @brief messageBox：在脚本中弹出提示框
     * @param title：提示框名称
     * @param text：提示框内容
     */
    void messageBox(const QString &title,const QString &text);

    //do can
    /**
     * @brief setDoCanIds：使用纯脚本诊断时设置诊断ID
     * @param channelName：通道名称
     * @param requestId：请求ID
     * @param responseId：响应ID
     * @return :0=成功，其他=失败
     */
    int setDoCanIds(const QString &channelName,const int &requestId, const int &responseId);

    /**
     * @brief sendDoCanRawData：发送诊断数据
     * @param channelName：通道名称
     * @param rawData：诊断数据
     * @return :0=成功，其他=失败
     */
    int sendDoCanRawData(const QString &channelName,const QByteArray &rawData);

    /**
     * @brief recvDoCanData：接收诊断数据
     * @param channelName：通道名称
     * @return [0]函数调用结果，0=成功，其他=失败；[1]：诊断响应数据
     */
    QVariantList recvDoCanData(const QString &channelName);

    /**
     * @brief sendLinRawData：发送LIN数据
     * @param channelName：LIN通道名称
     * @param id：帧ID
     * @param data：LIN数据
     * @param autoChecksum：使能下位机自动添加checksum值
     * @return :0=成功，其他=失败
     */
    int sendLinRawData(const QString &channelName,uint8_t id,const QByteArray &data,uint8_t autoChecksum=1);

    //do lin
    /**
     * @brief setDoLinMode：设置诊断模式，一般为主节点
     * @param channelName：通道名称
     * @param isSlaveMode：是否设置为从节点
     * @return :0=成功，其他=失败
     */
    int setDoLinMode(const QString &channelName,const bool &isSlaveMode);

    /**
     * @brief setDoLinMasterNad：设置NAD
     * @param channelName：通道名称
     * @param nad：NAD值
     * @return :0=成功，其他=失败
     */
    int setDoLinMasterNad(const QString &channelName,const int &nad);

    /**
     * @brief sendDoLinRawData：发送LIN诊断数据
     * @param channelName：通道名称
     * @param rawData：诊断数据
     * @return :0=成功，其他=失败
     */
    int sendDoLinRawData(const QString &channelName,const QByteArray &rawData);

    /**
     * @brief recvDoLinData：接收LIN诊断数据
     * @param channelName：通道名称
     * @return :0=成功，其他=失败
     */
    QVariantList recvDoLinData(const QString &channelName);


    //do ip
    /**
     * @brief setLogicAddress：设置逻辑地址
     * @param srcAddr：源逻辑地址
     * @param targetAddr：目标逻辑地址
     * @return :0=成功，其他=失败
     */
    int setLogicAddress(const int &srcAddr,const int &targetAddr);

    /**
     * @brief setDoipRoutingActiveType：设置路由激活类型
     * @param type：0=普通激活类型
     * @return :0=成功，其他=失败
     */
    int setDoipRoutingActiveType(const int &type);

    /**
     * @brief connectToEcu：连接到ECU
     * @param ecuIpAddress：ECU IP地址
     * @param ecuPort：端口号
     * @return :0=成功，其他=失败
     */
    int connectToEcu(const QString &ecuIpAddress,const int &ecuPort);

    /**
     * @brief setDoipMaxRespTime：设置诊断允许响应时间
     * @param ms：时间，单位毫秒
     * @return :0=成功，其他=失败
     */
    int setDoipMaxRespTime(const int &ms);

    /**
     * @brief setTcpBlockedConnect：设置连接模式
     * @param isBlocked：是否为同步模式
     * @return :0=成功，其他=失败
     */
    int setTcpBlockedConnect(const bool &isBlocked);

    /**
     * @brief setDoipUserSrcIp：指定诊断端使用的IP和端口
     * @param enable：使能
     * @param ip：IP地址
     * @param port：端口号
     * @return :0=成功，其他=失败
     */
    int setDoipUserSrcIp(const bool &enable,const QString &ip,const int &port);

    /**
     * @brief sendDoipRequest：发送诊断消息
     * @param serviceId：诊断服务ID
     * @param requestData：诊断请求数据
     * @return :0=成功，其他=失败
     */
    QVariantList sendDoipRequest(const int &serviceId,const QByteArray &requestData);

    // log interface
    /**
     * @brief setLogFileName：设置日志文件名称
     * @param filename：文件名称
     * @param moduleName：模块名称
     * @return :0=成功，其他=失败
     */
    int setLogFileName(const QString &filename, const QString &moduleName);

    /**
     * @brief startLogging：启动录制日志
     * @param moduleName：模块名称
     * @return :0=成功，其他=失败
     */
    int startLogging(const QString &moduleName);

    /**
     * @brief stopLogging：停止录制日志
     * @param moduleName：模块名称
     * @return :0=成功，其他=失败
     */
    int stopLogging(const QString &moduleName);
    int appendPassFilter(quint64 key, const QString &moduleName);
    int removePassFilter(quint64 key, const QString &moduleName);
    int clearPassFilter(const QString &moduleName);
    int appendBlockFilter(quint64 key, const QString &moduleName);
    int removeBlockFilter(quint64 key, const QString &moduleName);
    int clearBlockFilter(const QString &moduleName);

    //csv
    /**
     * @brief openCsvFile：打开csv日志文件，如果没有指定文件则会创建一个文件，需要指定一个完整路径
     * @param filePath：文件完整路径
     * @return :0=成功，其他=失败
     */
    int openCsvFile(const QString &filePath);

    /**
     * @brief csvLogWriteRow：写一行内容
     * @param rowData：原始数据
     * @return :0=成功，其他=失败
     */
    int csvLogWriteRow(const QStringList &rowData);

    /**
     * @brief closeCsvFile：关闭已经打开的csv文件
     * @return :0=成功，其他=失败
     */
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

    /**
     * @brief setSysVarValue：设置系统变量值
     * @param sysVarName：系统变量名称
     * @param newValue：新值
     * @return :0=成功，其他=失败
     */
    int setSysVarValue(const QString &sysVarName,const QVariant &newValue);

    /**
     * @brief getSysVarValue：获取系统变量值
     * @param sysVarName：系统变量名称
     * @return ：系统变量值
     */
    QVariant getSysVarValue(const QString &sysVarName);

    /**
     * @brief loadDb：加载CAN LIN FLEXRAY数据库
     * @param channelName：通道名称
     * @param fileFullName：数据库完整路径名称
     * @return :0=成功，其他=失败
     */
    bool loadDb(const QString &channelName,const QString &fileFullName);

    /**
     * @brief onAddEcuNodeByScript：从脚本中创建ECU仿真节点
     * @param ecuWindowName：仿真窗口名称，从GUI里复制
     * @param channelName：通道名称
     * @param nodeName：创建的节点名称
     * @param linNodeType：配置LIN节点时用于指定节点是调度表还是slave节点，配置CAN和LIN slave节点时可直接省略，配置调度表时=schedule
     * @return :字符串类型返回值，反馈是否添加成功，将内容打印出来看即可
     */
    QString onAddEcuNodeByScript(const QString &ecuWindowName,
                                 const QString &channelName,
                                 const QString &nodeName,
                                 const QString &linNodeType);

    /**
     * @brief onAddSendMessageByScript：从脚本中添加SendMessage 帧，具体用法见Python IDE帮助中心
     * @param messgeWindowName：需要添加帧的SendMessage窗口名称
     * @param channelName：通道名称
     * @param messageName：数据库中消息名称
     * @return :字符串类型返回值，反馈是否添加成功，将内容打印出来看即可
     */
    QString onAddSendMessageByScript(const QString &messgeWindowName,
                                 const QString &channelName,
                                 const QString &messageName);

    /**
     * @brief onNewEcuWindowByScript：从脚本中创建ECU仿真窗口
     * @param windowType：指定仿真类型windowType=CAN LIN FR
     * @return :字符串类型返回值，反馈是否添加成功，将内容打印出来看即可
     */
    QString onNewEcuWindowByScript(const QString &windowType);

    /**
     * @brief onNewEcuWindowByScript：从脚本中创建SendMessage窗口
     * @param windowType：指定仿真类型windowType=CAN LIN FR
     * @return :字符串类型返回值，反馈是否添加成功，将内容打印出来看即可
     */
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
