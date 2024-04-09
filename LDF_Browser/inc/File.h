#pragma once
#include <QString>
#include "Nodes.h"
#include "Messages.h"
#include "SignalsLDF.h"
#include "LinVersion.h"
#include "EventTriggeredFrames.h"
#include "NodeAttributes.h"
#include "ScheduleTables.h"
#include "SignalGroups.h"
#include "SignalEncodingTypes.h"
#include "SignalRepresentation.h"


namespace Vector {
namespace LDF {


class File
{
public:
   // File();
    Nodes *getNode(){return m_nodes;}
    double getBaudrate(){return m_baudrate;}
    LinVersion *getLinversion(){return m_linversion;}
    SignalsLDF *getSignalsLDF(){return m_signals;}
    Messages *getMessages(){return m_messages;}
    EventTriggeredFrames *getEventTriggeredFrames(){return m_eventFrames;}
    NodeAttributes *getNodeAttributes(){return m_nodeAttributes;}
    ScheduleTables *getScheduleTables(){return m_scheduleTables;}
    SignalGroups *getSignalGroups(){return m_signalsGroups;}
    SignalEncodingTypes *getSignalEncodingTypes(){return m_signalEncodingTypes;}
    SignalRepresentation *getSignalRepresentation(){return m_signalRepresrntation;}


public:
    bool IsBacketsMatch(QString str);
    bool load(QString filename);
    void print();
    void clearData();

public:
    void parseLinProtocolVersion(QString text);
    void parseLinLanguageVersion(QString text);
    void parseBaudrate(QString text);
    void parseNodes(QString text);
    void parseSiganalsLDF(QString text);
    void parseMessages(QString text);
    void parseEventTriggeredFrames(QString text);
    void parseNodeAttributes(QString text);
    void parseScheduleTables(QString text);
    void parseSignalGroups(QString text);
    void parseSignalEncodingTypes(QString text);
    void parseSignalRepresentation(QString text);

private:
    Nodes *m_nodes;  //结点
    double m_baudrate;  //波特率
    LinVersion *m_linversion = new LinVersion;  //LIN协议版本和语言版本
    SignalsLDF *m_signals = new SignalsLDF;  //信号
    Messages *m_messages = new Messages;  //数据帧
    EventTriggeredFrames *m_eventFrames = new EventTriggeredFrames;  //事件触发帧
    NodeAttributes *m_nodeAttributes = new NodeAttributes; //结点属性
    ScheduleTables *m_scheduleTables = new ScheduleTables; //调度表
    SignalGroups *m_signalsGroups = new SignalGroups; //信号群
    SignalEncodingTypes *m_signalEncodingTypes = new SignalEncodingTypes; //信号编码类型
    SignalRepresentation *m_signalRepresrntation = new SignalRepresentation;//信号描述
};
}
}
