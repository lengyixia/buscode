#ifndef BSCORE_H
#define BSCORE_H
#include "msgfilter.h"
#include "eventThread.h"
#include "SysVar.h"
#include "blflogwritter.h"
#include "csvwriter.h"
#include "Debus_CAN.h"
#include "Debus_LIN.h"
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
        eTimer=0,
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
        ePanelInputControl,
        eCalcCanE2e//计算e2e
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
    QVariantList sendDoLinRawData(const QString &channelName,const QByteArray &rawData);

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

    /**
     * @brief sdevGetCanChns：获取CAN通道
     * @return ：[0]返回值：0=成功，其他=失败；[1]：通道名称
     */
    QVariantList sdevGetCanChns();

    /**
     * @brief sdevOpenCanChn：打开CAN通道
     * @param chnName：通道名称
     * @param rxQueueSize：缓冲队列长度
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevOpenCanChn(const QString &chnName,const quint16 &rxQueueSize);

    /**
     * @brief sdevEnableRecvByCanChn：使能CAN通道接收
     * @param chnName：通道名称
     * @param enable：使能/静止
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevEnableRecvByCanChn(const QString &chnName,const quint8 &enable);
    /**
     * @brief sdevCloseCanChn：关闭CAN通道
     * @param chnName：通道名称
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevCloseCanChn(const QString &chnName);

    /**
     * @brief sdevSetCanBaudrate：设置CAN波特率
     * @param chnName：通道名称
     * @param baudrate：波特率
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanBaudrate(const QString &chnName,const quint64 &baudrate);

    /**
     * @brief sdevGetCanBaudrate：获取CAN波特率
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：波特率
     */
    QVariantList sdevGetCanBaudrate(const QString &chnName);

    /**
     * @brief sdevEnableCanBusloadCal：使能CAN总线负载统计
     * @param chnName：通道名称
     * @param enable：使能/禁止
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevEnableCanBusloadCal(const QString &chnName, const quint8 &enable);

    /**
     * @brief sdevGetCanBusloadCalState：获取CAN总线负载统计使能状态
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：使能状态
     */
    QVariantList sdevGetCanBusloadCalState(const QString &chnName);

    /**
     * @brief sdevReadCanBusLoad：读取CAN总线负载率
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：负载百分比(0-10000)；[2]：时间戳
     */
    QVariantList sdevReadCanBusLoad(const QString &chnName);

    /**
     * @brief sdevSetCanBusloadCallback：设置总线负载率读取回调函数
     * @param chnName：通道名称
     * @param callback：回调函数指针
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanBusloadCallback(const QString &chnName, BusLoadCallBack callback);

    /**
     * @brief sdevClearCanBusloadCallback：清除总线负载率读取回调函数
     * @param chnName：通道名称
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevClearCanBusloadCallback(const QString &chnName);

    /**
     * @brief sdevReadCanErrorStatistics：读取CAN错误统计
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：接收错误计数；[2]：发送错误计数；[3]：丢失帧计数；[4]：时间戳
     */
    QVariantList sdevReadCanErrorStatistics(const QString &chnName);

    /**
     * @brief sdevSetCanErrorCallback：设置CAN错误帧统计回调函数
     * @param chnName：通道名称
     * @param callback：回调函数指针
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanErrorCallback(const QString &chnName, BusErrorCallBack callback);

    /**
     * @brief sdevClearCanErrorCallback：清除CAN错误帧统计回调函数
     * @param chnName：通道名称
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevClearCanErrorCallback(const QString &chnName);

    /**
     * @brief sdevGetCanfdOption：获取CAN-FD功能使能状态
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：CAN-FD使能状态；[2]：BRS使能状态
     */
    QVariantList sdevGetCanfdOption(const QString &chnName);

    /**
     * @brief sdevSetCanfdOption：设置CAN-FD功能使能状态
     * @param chnName：通道名称
     * @param enable：CAN-FD使能状态
     * @param brsEnable：BRS使能状态
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanfdOption(const QString &chnName, const quint8 &enable, const quint8 &brsEnable);

    /**
     * @brief sdevSetCanDataBaudrate：设置数据段波特率
     * @param chnName：通道名称
     * @param baudrate：数据段波特率
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanDataBaudrate(const QString &chnName, const quint64 &baudrate);

    /**
     * @brief sdevGetCanDataBaudrate：获取数据段波特率
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：数据段波特率
     */
    QVariantList sdevGetCanDataBaudrate(const QString &chnName);

    /**
     * @brief sdevSetCanWorkMode：设置CAN工作模式
     * @param chnName：通道名称
     * @param mode：工作模式(0=正常模式，1=只听模式)
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanWorkMode(const QString &chnName, const quint8 &mode);

    /**
     * @brief sdevGetCanWorkMode：获取CAN工作模式
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：工作模式
     */
    QVariantList sdevGetCanWorkMode(const QString &chnName);

    /**
     * @brief sdevSetCanTxQueueType：设置发送队列类型
     * @param chnName：通道名称
     * @param mode：队列类型(0=turbo模式，1=fifo模式)
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanTxQueueType(const QString &chnName, const quint8 &mode);

    /**
     * @brief sdevGetCanTxQueueType：获取发送队列类型
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：队列类型
     */
    QVariantList sdevGetCanTxQueueType(const QString &chnName);

    /**
     * @brief sdevEnableCanResistor：使能终端电阻
     * @param chnName：通道名称
     * @param enable：使能/禁止
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevEnableCanResistor(const QString &chnName, const quint8 &enable);

    /**
     * @brief sdevGetCanResistorState：获取终端电阻状态
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：使能状态
     */
    QVariantList sdevGetCanResistorState(const QString &chnName);

    /**
     * @brief sdevSetCanSamplePoint：设置采样点
     * @param chnName：通道名称
     * @param sample：采样点结构体指针
     * @param option：是否用户自定义
     * @param isDataField：是否数据域
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanSamplePoint(const QString &chnName, const SamplePoint* sample, const quint8 &option, const quint8 &isDataField);

    /**
     * @brief sdevGetCanSamplePoint：获取采样点
     * @param chnName：通道名称
     * @param isDataField：是否数据域
     * @return ：[0]返回值：0=成功，其他=失败；[1]：是否用户自定义；[2]：采样点信息
     */
    QVariantList sdevGetCanSamplePoint(const QString &chnName, const quint8 &isDataField);

    /**
     * @brief sdevGetCanSamplePointList：获取采样点列表
     * @param chnName：通道名称
     * @param rate：波特率
     * @param isDataField：是否数据域
     * @return ：[0]返回值：0=成功，其他=失败；[1]：采样点列表；[2]：列表长度
     */
    QVariantList sdevGetCanSamplePointList(const QString &chnName, const quint64 &rate, const quint8 &isDataField);

    /**
     * @brief sdevClearCanRecvQueue：清除接收缓冲区
     * @param chnName：通道名称
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevClearCanRecvQueue(const QString &chnName);

    /**
     * @brief sdevSetCanRecvCallBack：设置接收回调函数
     * @param chnName：通道名称
     * @param callback：回调函数指针
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanRecvCallBack(const QString &chnName, CanRecvCallBack callback);

    /**
     * @brief sdevClearCanRecvCallBack：清除接收回调函数
     * @param chnName：通道名称
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevClearCanRecvCallBack(const QString &chnName);

    /**
     * @brief sdevLoadCanDbFile：加载DBC文件
     * @param chnName：通道名称
     * @param dbcPath：DBC文件路径
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevLoadCanDbFile(const QString &chnName, const QString &dbcPath);

    /**
     * @brief sdevUnloadCanDbFile：卸载DBC文件
     * @param chnName：通道名称
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevUnloadCanDbFile(const QString &chnName);

    /**
     * @brief sdevGetCanEcuListInDb：获取DBC中的ECU列表
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：ECU名称列表
     */
    QVariantList sdevGetCanEcuListInDb(const QString &chnName);

    /**
     * @brief sdevSetCanDbHandle：设置DBC句柄
     * @param chnName：通道名称
     * @param handle：DBC句柄
     * @param handleType：句柄类型
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanDbHandle(const QString &chnName, PDatabase handle, const int &handleType);

    /**
     * @brief sdevGetCanDbHandle：获取DBC句柄
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：DBC句柄；[2]：句柄类型
     */
    QVariantList sdevGetCanDbHandle(const QString &chnName);

    /**
     * @brief sdevChangeCanSignalRawValue：修改信号原始值
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param signalName：信号名称
     * @param rawValue：原始值
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevChangeCanSignalRawValue(const QString &chnName, const QString &frameName, const QString &signalName, const qint64 &rawValue);

    /**
     * @brief sdevChangeCanSignalPhyValue：修改信号物理值
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param signalName：信号名称
     * @param phyValue：物理值
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevChangeCanSignalPhyValue(const QString &chnName, const QString &frameName, const QString &signalName, const double &phyValue);

    /**
     * @brief sdevGetCanSignalRawValue：获取信号原始值
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param signalName：信号名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：原始值
     */
    QVariantList sdevGetCanSignalRawValue(const QString &chnName, const QString &frameName, const QString &signalName);

    /**
     * @brief sdevGetCanSignalPhyValue：获取信号物理值
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param signalName：信号名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：物理值
     */
    QVariantList sdevGetCanSignalPhyValue(const QString &chnName, const QString &frameName, const QString &signalName);

    /**
     * @brief sdevGetCanSignalPhyValueFromRaw：从原始数据获取信号物理值
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param signalName：信号名称
     * @param rawData：原始数据
     * @return ：[0]返回值：0=成功，其他=失败；[1]：物理值
     */
    QVariantList sdevGetCanSignalPhyValueFromRaw(const QString &chnName, const QString &frameName, const QString &signalName, const QByteArray &rawData);

    /**
     * @brief sdevGetCanSignalRawValueFromRaw：从原始数据获取信号原始值
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param signalName：信号名称
     * @param rawData：原始数据
     * @return ：[0]返回值：0=成功，其他=失败；[1]：原始值
     */
    QVariantList sdevGetCanSignalRawValueFromRaw(const QString &chnName, const QString &frameName, const QString &signalName, const QByteArray &rawData);

    /**
     * @brief sdevSetCanSignalPhyValueToFrameRaw：更新帧中信号的物理值
     * @param chnName：通道名称
     * @param rawData：原始数据
     * @param frameName：帧名称
     * @param signalName：信号名称
     * @param phyValue：物理值
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanSignalPhyValueToFrameRaw(const QString &chnName, QByteArray rawData, const QString &frameName, const QString &signalName, const double &phyValue);

    /**
     * @brief sdevSetCanSignalRawValueToFrameRaw：更新帧中信号的原始值
     * @param chnName：通道名称
     * @param rawData：原始数据
     * @param frameName：帧名称
     * @param signalName：信号名称
     * @param rawValue：原始值
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetCanSignalRawValueToFrameRaw(const QString &chnName, QByteArray rawData, const QString &frameName, const QString &signalName, const quint64 &rawValue);

    /**
     * @brief sdevGetAllCanFrameNames：获取所有帧名称
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：帧名称列表；[2]：帧数量
     */
    QVariantList sdevGetAllCanFrameNames(const QString &chnName);

    /**
     * @brief sdevGetAllCanFrameNamesInEcu：获取ECU相关的所有帧名称
     * @param chnName：通道名称
     * @param ecuName：ECU名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：帧名称列表；[2]：帧数量
     */
    QVariantList sdevGetAllCanFrameNamesInEcu(const QString &chnName, const QString &ecuName);

    /**
     * @brief sdevGetAllCanSignalNames：获取所有信号名称
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：信号名称列表；[2]：信号数量
     */
    QVariantList sdevGetAllCanSignalNames(const QString &chnName);

    /**
     * @brief sdevGetCanSignalsInFrame：获取帧中所有信号名称
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：信号名称列表；[2]：信号数量
     */
    QVariantList sdevGetCanSignalsInFrame(const QString &chnName, const QString &frameName);

    /**
     * @brief sdevSendCanFrameHasE2E：发送带E2E校验的CAN帧(用户自定义)
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param option：发送选项(bit7=CANFD，bit6=BRS)
     * @param rollingCounter：滚动计数器
     * @param f：E2E计算回调函数
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSendCanFrameHasE2E(const QString &chnName, const QString &frameName, const quint8 &option, const int &rollingCounter, updateE2eCallbackFunc f);

    /**
     * @brief sdevMakeDataFromDb：从DBC帧中获取数据帧参数
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：帧ID；[2]：帧数据；[3]：数据长度
     */
    QVariantList sdevMakeDataFromDb(const QString &chnName, const QString &frameName);

    /**
     * @brief sdevAddCalcE2eOption：添加E2E计算选项
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param option：E2E选项结构体指针
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevAddCalcE2eOption(const QString &chnName, const QString &frameName, const CanE2EOption* option);

    /**
     * @brief sdevEnableDoCanByChn：使能DoCan功能
     * @param chnName：通道名称
     * @param enable：使能/禁止
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevEnableDoCanByChn(const QString &chnName, const quint8 &enable);

    /**
     * @brief sdevGetDoCanEnableState：获取DoCan使能状态
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：使能状态
     */
    QVariantList sdevGetDoCanEnableState(const QString &chnName);

    /**
     * @brief sdevClearDoCanConfig：清除DoCan配置
     * @param chnName：通道名称
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevClearDoCanConfig(const QString &chnName);

    /**
     * @brief sdevEnableDoCanCanfd：使能DoCan的CANFD功能
     * @param chnName：通道名称
     * @param enable：使能/禁止
     * @param dlc：数据长度
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevEnableDoCanCanfd(const QString &chnName, const quint8 &enable, const quint8 &dlc);

    /**
     * @brief sdevGetDoCanCanfdState：获取DoCan的CANFD状态
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：使能状态；[2]：数据长度
     */
    QVariantList sdevGetDoCanCanfdState(const QString &chnName);

    /**
     * @brief sdevSetDoCanIds：设置DoCan请求和响应ID
     * @param chnName：通道名称
     * @param reqId：请求ID
     * @param resId：响应ID
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetDoCanIds(const QString &chnName, const quint32 &reqId, const quint32 &resId);

    /**
     * @brief sdevGetDoCanIds：获取DoCan请求和响应ID
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：请求ID；[2]：响应ID
     */
    QVariantList sdevGetDoCanIds(const QString &chnName);

    /**
     * @brief sdevSetDoCanReqExtId：设置DoCan请求扩展ID
     * @param chnName：通道名称
     * @param reqExtId：请求扩展ID
     * @param enable：使能/禁止
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetDoCanReqExtId(const QString &chnName, const quint8 &reqExtId, const quint8 &enable);

    /**
     * @brief sdevGetDoCanReqExtId：获取DoCan请求扩展ID
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：请求扩展ID；[2]：使能状态
     */
    QVariantList sdevGetDoCanReqExtId(const QString &chnName);

    /**
     * @brief sdevSetDoCanReqPadding：设置DoCan请求填充值
     * @param chnName：通道名称
     * @param padding：填充值
     * @param enable：使能/禁止
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetDoCanReqPadding(const QString &chnName, const quint8 &padding, const quint8 &enable);

    /**
     * @brief sdevGetDoCanReqPadding：获取DoCan请求填充值
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：填充值；[2]：使能状态
     */
    QVariantList sdevGetDoCanReqPadding(const QString &chnName);

    /**
     * @brief sdevSetDoCanRespExtId：设置DoCan响应扩展ID
     * @param chnName：通道名称
     * @param respExtId：响应扩展ID
     * @param enable：使能/禁止
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetDoCanRespExtId(const QString &chnName, const quint8 &respExtId, const quint8 &enable);

    /**
     * @brief sdevGetDoCanRespExtId：获取DoCan响应扩展ID
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：响应扩展ID；[2]：使能状态
     */
    QVariantList sdevGetDoCanRespExtId(const QString &chnName);

    /**
     * @brief sdevGetDoCanFlowControlSTmin：获取DoCan流控STmin值
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：STmin值
     */
    QVariantList sdevGetDoCanFlowControlSTmin(const QString &chnName);

    /**
     * @brief sdevGetDoCanFlowControlBlockSize：获取DoCan流控块大小
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：块大小
     */
    QVariantList sdevGetDoCanFlowControlBlockSize(const QString &chnName);

    /**
     * @brief sdevSetDoCanFlowControlPadding：设置DoCan流控填充值
     * @param chnName：通道名称
     * @param padding：填充值
     * @param enable：使能/禁止
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetDoCanFlowControlPadding(const QString &chnName, const quint8 &padding, const quint8 &enable);

    /**
     * @brief sdevGetDoCanFlowControlPadding：获取DoCan流控填充值
     * @param chnName：通道名称
     * @return ：[0]返回值：0=成功，其他=失败；[1]：填充值；[2]：使能状态
     */
    QVariantList sdevGetDoCanFlowControlPadding(const QString &chnName);

    /**
     * @brief sdevEnableDoCanByChn2：使能DoCan功能(扩展)
     * @param chnName：通道名称
     * @param enable：使能/禁止
     * @param enableDoCanOnFd：是否在FD上使能
     * @param DocanfdDLC：FD数据长度
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevEnableDoCanByChn2(const QString &chnName, const quint8 &enable, const quint8 &enableDoCanOnFd, const quint8 &DocanfdDLC);

    /**
     * @brief sdevSetDoCanExtId2：设置DoCan扩展ID(扩展)
     * @param chnName：通道名称
     * @param enableReqExtId：请求扩展ID使能
     * @param reqExtId：请求扩展ID
     * @param enableRespExtId：响应扩展ID使能
     * @param respExtId：响应扩展ID
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetDoCanExtId2(const QString &chnName, const quint8 &enableReqExtId, const quint8 &reqExtId, const quint8 &enableRespExtId, const quint8 &respExtId);

    /**
     * @brief sdevSetDoCanPadding2：设置DoCan填充值(扩展)
     * @param chnName：通道名称
     * @param enableReqPadding：请求填充使能
     * @param reqPadding：请求填充值
     * @param enableFCPadding：流控填充使能
     * @param fcPadding：流控填充值
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetDoCanPadding2(const QString &chnName, const quint8 &enableReqPadding, const quint8 &reqPadding, const quint8 &enableFCPadding, const quint8 &fcPadding);

    /**
     * @brief sdevSendDoCanData：发送DoCan诊断数据
     * @param chnName：通道名称
     * @param data：诊断数据
     * @param option：发送选项(bit6=是否使用BRS)
     * @param maxTime：最大发送时间(毫秒)
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSendDoCanData(const QString &chnName, const QByteArray &data, const quint8 &option, const quint32 &maxTime);

    /**
     * @brief sdevRecvDoCanData：接收DoCan诊断数据
     * @param chnName：通道名称
     * @param maxWaitTime：最大等待时间(毫秒)
     * @return ：[0]返回值：0=成功，其他=失败；[1]：诊断数据；[2]：数据长度
     */
    QVariantList sdevRecvDoCanData(const QString &chnName, const quint16 &maxWaitTime);

    /**
     * @brief sdevClearDoCanRespBuffer：清除DoCan接收缓冲区
     * @param chnName：通道名称
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevClearDoCanRespBuffer(const QString &chnName);

    /**
     * @brief sdevSetRecvDoCanDataCallBack：设置接收CAN诊断消息的回调函数
     * @param chnName：通道名称
     * @param callback：回调函数
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSetRecvDoCanDataCallBack(const QString &chnName,DIAGRESPCALLBack callback);

    /**
     * @brief sdevClearRecvDoCanDataCallBack：清除DoCan接收回调函数
     * @param chnName：通道名称
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevClearRecvDoCanDataCallBack(const QString &chnName);

    /**
     * @brief sdevSendDoCanDataWaitResp：发送DoCan数据并等待响应
     * @param chnName：通道名称
     * @param data：请求数据
     * @param option：发送选项(bit6=是否使用BRS)
     * @param maxSendReqTime：最大发送时间(毫秒)
     * @param needResp：是否需要响应
     * @param maxRecvRespTime：最大接收时间(毫秒)
     * @param maxTimeIfNRC78：NRC78最大等待时间(毫秒)
     * @return ：[0]返回值：0=成功，其他=失败；[1]：接收NRC78次数；[2]：响应数据；[3]：响应数据长度
     */
    QVariantList sdevSendDoCanDataWaitResp(const QString &chnName, const QByteArray &data, const quint8 &option, const quint32 &maxSendReqTime, const quint8 &needResp, const quint32 &maxRecvRespTime, const quint32 &maxTimeIfNRC78);

    /**
     * @brief sdevStartDoCanAutoTesterPresent：启动自动TesterPresent功能
     * @param chnName：通道名称
     * @param option：发送选项(bit6=是否使用BRS)
     * @param maxDelayTime：最大延迟时间(毫秒)
     * @param respCallback：响应回调函数
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevStartDoCanAutoTesterPresent(const QString &chnName, const quint8 &option, const quint32 &maxDelayTime, DIAGRESPCALLBack respCallback);

    /**
     * @brief sdevStopDoCanAutoTesterPresent：停止自动TesterPresent功能
     * @param chnName：通道名称
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevStopDoCanAutoTesterPresent(const QString &chnName);

    /**
     * @brief sdevSendCanRemoteMsg：发送CAN远程帧
     * @param chnName：通道名称
     * @param id：帧ID
     * @param dlc：数据长度
     * @param useCanfd：是否使用CANFD
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSendCanRemoteMsg(const QString &chnName, const quint32 &id, const quint8 &dlc, const quint8 &useCanfd);

    //-----------------------------------------------------------------------------------------------------------------------------
    /**
     * @brief sdevRecvCanMsg：接收CAN消息
     * @param chnName：通道名称
     * @param maxWaitTime：最大等待时间(毫秒)
     * @return ：[0]返回值：0=成功，其他=失败；[1]：标志位；[2]：帧ID；[3]：数据；[4]：数据长度；[5]：时间戳；[6]：错误码
     */
    QVariantList sdevRecvCanMsg(const QString &chnName, const quint32 &maxWaitTime);

    /**
     * @brief sdevRecvCanMsgExt：接收CAN消息(扩展)
     * @param chnName：通道名称
     * @param maxWaitTime：最大等待时间(毫秒)
     * @return ：[0]返回值：0=成功，其他=失败；[1]：标志位；[2]：帧ID；[3]：数据；[4]：数据长度；[5]：时间戳；[6]：错误码；[7]：消息名称
     */
    QVariantList sdevRecvCanMsgExt(const QString &chnName, const quint32 &maxWaitTime);

    /**
     * @brief sdevSendCanFrame：使用DBC发送CAN帧
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param option：发送选项(bit7=CANFD，bit6=BRS)
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSendCanFrame(const QString &chnName, const QString &frameName, const quint8 &option);

    /**
     * @brief sdevSendCanDataHasE2E：发送带E2E校验的CAN数据(用户自定义)
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param canId：帧ID
     * @param option：发送选项(bit7=CANFD，bit6=BRS)
     * @param data：数据
     * @param rollingCounter：滚动计数器
     * @param f：E2E计算回调函数
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSendCanDataHasE2E(const QString &chnName,
                              const QString &frameName,
                              const quint32 &canId,
                              const quint8 &option,
                              const QByteArray &data,
                              const int &rollingCounter,
                              updateE2eCallbackFunc f);

    /**
     * @brief sdevSendCanFrameHasE2eExt：发送带E2E校验的CAN帧(SDK内置)
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param option：发送选项(bit7=CANFD，bit6=BRS)
     * @param rollingCounter：滚动计数器
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSendCanFrameHasE2e(const QString &chnName,
                               const QString &frameName,
                               const quint8 &option,
                               const int &rollingCounter,
                               updateE2eCallbackFunc callback);

    /**
     * @brief sdevSendCanDataHasE2eExt：发送带E2E校验的CAN数据(SDK内置)
     * @param chnName：通道名称
     * @param frameName：帧名称
     * @param canId：帧ID
     * @param option：发送选项(bit7=CANFD，bit6=BRS)
     * @param data：数据
     * @param rollingCounter：滚动计数器
     * @return ：返回值：0=成功，其他=失败
     */
    int sdevSendCanDataHasE2eExt(const QString &chnName,
                                 const QString &frameName,
                                 const quint32 &canId,
                                 const quint8 &option,
                                 const QByteArray &data,
                                 const int &rollingCounter);

    QVariantList setCanSignalPhyValueToFrameRaw(const QString &chnName,const QByteArray &rawData,const QString &frameName,const QString &signalName,const double &phyValue) noexcept;

    /**
     * @brief sendLinRawData：发送LIN数据
     * @param channelName：LIN通道名称
     * @param id：帧ID
     * @param data：LIN数据
     * @param autoChecksum：使能下位机自动添加checksum值
     * @return :0=成功，其他=失败
     */
    int sendLinRawData(const QString &channelName,quint8 id,QByteArray data,quint8 autoChecksum);

    /**
     * @brief sdevLinMasterSendFrame：master发送帧头和数据
     * @param channelName：LIN通道名称
     * @param frameName：数据库中的消息名称
     * @param autoChecksum：1：使用下位机自动计算checksum；2：使用用户的checksum
     * @param userChecksum：用户checksum
     * @return :0=成功，其他=失败
     */
    int sdevLinMasterSendFrame(const QString &channelName,const QString &frameName,quint8 autoChecksum,quint8 userChecksum);

    /**
     * @brief sdevSetLinSlaveData：配置从节点的一帧消息
     * @param chnName：LIN通道名称
     * @param id：消息ID
     * @param data：消息数据
     * @param autoCheckSum：1：使用下位机自动计算checksum；2：使用用户的checksum
     * @param saveFlag：1：调用保存功能时会被永久保存在下位机；0：即使调用保存功能也不会被保存到下位机
     * @return :0=成功，其他=失败
     */
    int sdevSetLinSlaveData(const QString &chnName,
                            quint8 id,
                            const QByteArray &data,
                            quint8 autoCheckSum,
                            quint8 saveFlag=0);

    /**
     * @brief sdevEnableLinSlaveData：使能配置在从节点的某一帧消息
     * @param chnName：通道名称
     * @param id：被使能的消息ID
     * @param enable：1：使能；0：停止
     * @param saveFlag：1：调用保存功能时会被永久保存在下位机；0：即使调用保存功能也不会被保存到下位机
     * @return :0=成功，其他=失败
     */
    int sdevEnableLinSlaveData(const QString &chnName,quint8 id,quint8 enable,quint8 saveFlag=0);

    /**
     * @brief sdevClearLinSlaveData：删除配置在从节点的消息
     * @param chnName：LIN通道名
     * @param id：消息ID
     * @param saveFlag1：调用保存功能时会被永久保存在下位机；0：即使调用保存功能也不会被保存到下位机
     * @return :0=成功，其他=失败
     */
    int sdevClearLinSlaveData(const QString &chnName,quint8 id,quint8 saveFlag=0);

    /**
     * @brief sdevRecvLinMsg：接收一帧LIN消息
     * @param chnName：通道名称
     * @param maxWaitTime：最长等待时间
     * @return ：
     * [@]ret：函数调用结果;
     * [@]flag：bit0=1时tx帧,bit0=0表示rx帧;
     * [@]id：接收到的消息ID；
     * [@]data：接收到的数据；
     * [@]checkSum：checksum值；
     * [@]timestamp：时间戳；
     * [@]errorcode：0=未发生错误，其他=发生错误
     */
    QVariantList sdevRecvLinMsg(const QString &chnName,quint32 maxWaitTime);

    /**
     * @brief sdevRecvLinMsg：接收一帧LIN消息（功能同sdevRecvLinMsg，返回值多了帧名称）
     * @param chnName：通道名称
     * @param maxWaitTime：最长等待时间
     * @return ：
     * [@]ret：函数调用结果;
     * [@]flag：bit0=1时tx帧,bit0=0表示rx帧;
     * [@]id：接收到的消息ID；
     * [@]data：接收到的数据；
     * [@]checkSum：checksum值；
     * [@]timestamp：时间戳；
     * [@]errorcode：0=未发生错误，其他=发生错误
     * [@]msgName：接收到的帧在数据库中的名称
     */
    QVariantList sdevRecvLinMsgExt(const QString &chnName,quint32 maxWaitTime);

    int sdevSendFrMsg(const QString &chnName,quint8 option,quint16 slotid,quint8 offset,quint8 repetition,const QByteArray &data);

    int sdevSendFrFrameOnce(const QString &chnName,const QString &frameName,quint8 option);

    QVariantList sdevRecvFrMsg(const QString &chnName,quint32 maxWaitTime);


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
    static const QString m_calcE2eModuleName;//模块名，正常注册的回调函数都挂在在某个模块（总线通道，比如"CAN-1"下，但计算e2e只有一个函数，所以自定义一个唯一的模块名即可
    static const QString m_calcE2eFuncKey;//用于获取计算e2e的回调函数，脚本注册回调函数时必须使用这个key
    QVariant eventUdsDataOperation(const QString &moduleName, BsCore::eventType type, const QVariant &udsDataPtrVar);
    QByteArray eventCalcE2eOperation(const QString &moduleName,
                                     BsCore::eventType type,
                                     const QString &msgName,
                                     const quint32 &id,
                                     const quint32 &rollingCount,
                                     const QByteArray &data) noexcept;
    void setE2eCalcScriptStatus(const bool &hasE2eCalcScript) noexcept;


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
    void registerCalcCanE2eEvent(int type, const QString &fucName, const QString &calcE2eFuncKey);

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
