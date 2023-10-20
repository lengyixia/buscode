#ifndef XNODE_H
#define XNODE_H
#include <QByteArray>
#include <QString>
#include <QList>
#include <QDomDocument>
/// @date: 2023.08.30 change by name
/// @brief:
///
namespace WizbusPorject {

typedef quint32 CANID;
typedef struct{
    quint32 reserved:24;
    quint32 linId :8;
}LINID;


typedef union MsgId{
    CANID canid;
    LINID linid;
}MsgID;

enum FramType:uchar
{
    TypeData =0,
    TypeRemote,
    TypeErr,
    TypeUnspecified = 0xff  //不指定
};

#define CANFD  0x80;
#define BRS    0x40;

typedef uchar LinFrameOption;
typedef uchar CanFrameOption;

union FrameOption{
    CanFrameOption canFrameOpt;
    LinFrameOption linFrameOpt;
    uchar option;
};


class MsgBase{
public:
    MsgBase();
    virtual ~MsgBase(){};
    friend class XNode;

private:
    virtual void saveMsgInfo(QDomDocument& dom, QDomElement &parent)=0;
    virtual void loadMsgInfo(const QDomDocument& dom, const QDomNode& node)=0;
    virtual bool getMsgChanged()=0;
};

class RawMsgInfo final:public MsgBase{
public:
    RawMsgInfo();
    virtual ~RawMsgInfo(){}
    RawMsgInfo(const QString&,bool);
    QString name;
    bool isEnable;
    MsgID msgId;
    FramType frameType;
    FrameOption frameOption;
    uchar  dlc;  //数据长度
    quint16 period;
    quint16 delay;
    quint16 sendTimes;   
    QByteArray rawData;

private:
    QString name_s;
    bool isEnable_s;
    MsgID msgId_s;
    FramType frameType_s;
    FrameOption frameOption_s;
    uchar  dlc_s;  //数据长度
    quint16 period_s;
    quint16 delay_s;
    quint16 sendTimes_s;
    QByteArray rawData_s;

private:
    void saveMsgInfo(QDomDocument& dom, QDomElement &parent);
    void loadMsgInfo(const QDomDocument& dom, const QDomNode& node);
    bool getMsgChanged();
};

struct tagDgnReq{
    QString serviceName;
    MsgID requestId;
    QByteArray requestData;   
    bool configHasChanged();
private:
    QString serviceName_s;
    MsgID requestId_s;
    QByteArray requestData_s;
};

struct tagDgnGroup{
    ~tagDgnGroup();
    QString taskName;
    quint32 delayTime; //延迟时间   
    bool configHasChanged();
    const QList<tagDgnReq*>& getServiceList()const{return serviceList;}
    tagDgnReq* creatService();
    bool destroyService(tagDgnReq* req)/*req must be valid*/;
    bool destroyService(int index);
private:
    QString taskName_s;
    quint32 delayTime_s; //延迟时间
    QList<tagDgnReq*> serviceList; //请求服务列表
    bool checkServiceChange();
    bool bServiveChanged=false;
};

struct tagIsotpConfig{
    MsgID requestID;
    MsgID responseID;
    bool CanFDEnable;
    uchar CanFDDlc;

    uchar reqExtId;
    bool  reqExtIdEnable;
    uchar resExtId;
    bool  resExtIdEnable;

    uchar FcSTMin;
    uchar FcBlockSize;
    uchar FcPadding;//流控帧填充
    uchar FcPaddingEnable;

    uchar reqPadding; //设定发送请求填充
    uchar reqPaddingEnable;
};

class DocanMsgInfo final:public MsgBase
{
public:
    DocanMsgInfo();
    virtual ~DocanMsgInfo();
    tagIsotpConfig isotpConfig;
    const QList<tagDgnGroup*>& getDgnGroupList()const{return DgnGroupList;}
    tagDgnGroup* creatDgnGroup();
    bool destroyGroup(tagDgnGroup* group)/*group must be valid*/;
    bool destroyGroup(int index);
private:
    tagIsotpConfig isotpConfig_s;
    QList<tagDgnGroup*> DgnGroupList;//
    bool checkGroupChanged();
    void saveMsgInfo(QDomDocument& dom, QDomElement &parent);
    void loadMsgInfo(const QDomDocument& dom, const  QDomNode& node);
    bool groupListChanged=false;
    bool getMsgChanged();
};

struct tagReplayConfig{
    QString logPath;
    bool isOnline=false;
    int replayTimes=1;
    int replaySpeed=1;
    int direction=0; //方向
    QList<QPair<QString/*消息名称，可为空*/,MsgID/*消息的ID*/>> filterIdList; //消息过滤器
    bool isWhiteFilter=0;
    QList<QPair<int/*存储日志时通道的index*/,QString/*当前总线上的通道名*/>> IndexMappingToChn; //消息通道映射

    bool operator ==(const tagReplayConfig& anthor );
};

class ReplayMsgInfo final:public MsgBase
{
public:
    ReplayMsgInfo();
    virtual ~ReplayMsgInfo();

    tagReplayConfig replayConfig;

private:
    tagReplayConfig replayConfig_s;
    void saveMsgInfo(QDomDocument& dom, QDomElement &parent);
    void loadMsgInfo(const QDomDocument& dom, const QDomNode& node);
    bool getMsgChanged();
};

struct tagSignalInfoConfig
{
    int lineStyle;
    int dotStyle;
    QList<QPair<MsgID/*信号所在帧的ID*/,QString/*信号名*/>> watchedSignal; //消息通道映射

        bool operator ==(const tagSignalInfoConfig& anthor)
    {
        return  lineStyle==anthor.lineStyle&&
               dotStyle==anthor.dotStyle;
//                &&watchedSignal==anthor.watchedSignal

    }
};

//datawindow 和 graphicwindow 使用
class DgSignalInfo :public MsgBase
{
public:
    tagSignalInfoConfig singalInfoConfig;
private:
    tagSignalInfoConfig singalInfoConfig_s;
    void saveMsgInfo(QDomDocument& dom, QDomElement &parent);
    void loadMsgInfo(const QDomDocument& dom,const QDomNode& node);
    bool getMsgChanged();
};

enum NodeType:uchar{
    UnSpecified =0,

    //数据类型为RawMsgInfo
    ECUNode=1,
    ManuNode=2,
    //数据类型为 ReplayMsgInfo
    ReplayNode=3,
    //数据类型为DocanMsgInfo
    DocanNode=4, //Can诊断节点

    //数据类型为
    DoIpNode=5,   //Doip诊断节点
    //
    PanelNode=6,  //
    //数据类型为
    GraphicWindow = 7,
    //数据类型为
    DataWindow =8

};

class ProjectManager;
class XNode
{
public:
    XNode(
        const QString&/*端口名*/,
        NodeType/*节点类型*/,
        const QString&/*节点名*/,
        bool enable
        );
    XNode(
        );
    ~XNode();
    MsgBase* creatNewMsg();//有可能返回空指针
    void destroyMsg(int index); //根据索引销毁消息
    void destroyMsg(MsgBase*);
    const QList<MsgBase*>& getMsgList()const{return m_msgList;}
    MsgBase* getMessage(int index);//根据消息获取指针
    bool isMe( const QString&/*端口名*/,
              NodeType/*节点类型*/,
              const QString&/*节点名*/);
    void changeEnable(bool b){isEnable=b;}
    bool getIsEnable()const{return isEnable;}

    //根据文件生成的节点，类外需要获取类中的数据
    NodeType getNodeType() {return nodeType;}
    QString getNodeName() {return nodeName;}

    friend class ProjectManager;

private:
    QList<MsgBase*> m_msgList;
    QString ChannelName; //总线通道名字
    NodeType nodeType;   //节点类型
    QString  nodeName;   //节点名字
    bool getMsgChanged();
    bool isEnable;
    void saveNodeInfo(QDomDocument& dom, QDomElement &parent);
    void loadNodeInfo(const QDomDocument& dom,const  QDomNode& parent);
    bool nodeHasChanged=false;
    bool getNodeChangeState();
};

}

#endif // XNODE_H
