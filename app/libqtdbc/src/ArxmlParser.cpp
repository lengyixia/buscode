#include <QDebug>
#include <QTime>
#include <QFile>
#include "ArxmlParser.h"
#include "Utility.h"

namespace Vector {
namespace DBC {

ArxmlParser::ArxmlParser(Network *pNetwork):m_pNetwork(pNetwork),
    sigMaps(),
    messageMaps(),
    m_pdus(),
    nodeMaps()
{   
}

void ArxmlParser::readTopology(QDomElement &packgeDom)
{
    readxmlAttriDefinition("BO_","GenMsgSendType","ENUM",QString("Cyclic,NoMsgSendType").split(","));
    QString str;
    QDomNodeList nodeList = packgeDom.elementsByTagName("CAN-CLUSTER");
    if(nodeList.length()>0)
    {
        QDomElement nodeEle=nodeList.at(0).toElement();
        QString dbName=nodeEle.firstChildElement("SHORT-NAME").text();
        readAttributeTemplate(m_pNetwork,"DBName",AttributeValueType::String,dbName);
        nodeEle=nodeEle.firstChildElement("CAN-CLUSTER-VARIANTS").firstChildElement("CAN-CLUSTER-CONDITIONAL");
        str=nodeEle.firstChildElement("BAUDRATE").text();
        readAttributeTemplate(m_pNetwork,"Baudrate",AttributeValueType::Int,str);
        str=nodeEle.firstChildElement("PROTOCOL-NAME").text();
        readAttributeTemplate(m_pNetwork,"Protocol",AttributeValueType::String,str);
    }

    nodeList = packgeDom.elementsByTagName("CAN-PHYSICAL-CHANNEL");
    for(int nodeIndex=0;nodeIndex<nodeList.length();nodeIndex++)
    {
        Node node;
        QDomElement nodeEle=nodeList.at(nodeIndex).toElement();
        QDomNodeList frameList=nodeEle.elementsByTagName("COMMUNICATION-CONNECTOR-REF");
        if(frameList.length()<1) continue;
        node.name=Utility::ParsePathToName(frameList.at(0).toElement().text());
        m_pNetwork->addNode(node);
        frameList = nodeEle.elementsByTagName("CAN-FRAME-TRIGGERING");
        for(int i=0;i<frameList.length();i++)
        {
            Message msg;
            QDomElement frameDom=frameList.at(i).toElement();
            str=frameDom.firstChildElement("FRAME-PORT-REFS").firstChildElement("FRAME-PORT-REF").text();
            QString portName=Utility::ParsePathToName(str);
            str=Utility::ParsePathToName(frameDom.firstChildElement("FRAME-REF").text());
            msg.name=str;
            messageMaps.insert(str,portName);
            str=frameDom.firstChildElement("CAN-ADDRESSING-MODE").text();
            if(str=="EXTENDED")
                msg.isExtended=true;
            else
                msg.isExtended=false;

            str=frameDom.firstChildElement("IDENTIFIER").text();
            if(str.isEmpty())  continue;
            msg.id=str.toUInt();
            m_pNetwork->addMessage(msg);
            Message *currentMessage=m_pNetwork->findMsgByID(msg.id);
            str=frameDom.firstChildElement("CAN-FRAME-RX-BEHAVIOR").text();
            readAttributeTemplate(currentMessage,"Rx Frame Behaviour",AttributeValueType::String,str);
            str=frameDom.firstChildElement("CAN-FRAME-TX-BEHAVIOR").text();
            readAttributeTemplate(currentMessage,"Tx Frame Behaviour",AttributeValueType::String,str);
         //   readAttributeTemplate(currentMessage,"GenMsgCycleTime",AttributeValueType::Int,QString("100"));
         //   readAttributeTemplate(currentMessage,"GenMsgSendType",AttributeValueType::Enum,QString("0"));
            QDomNodeList pduList=frameDom.elementsByTagName("PDU-TRIGGERING-REF");
            for(int j=0;j<pduList.length();j++)
            {
                Pdu pdu;
                pdu.triggeringName=Utility::ParsePathToName(pduList.at(j).toElement().text());
                pdu.parentMsg=currentMessage;
                currentMessage->addPdu(pdu);
            }
        }

        frameList = nodeEle.elementsByTagName("PDU-TRIGGERING");
        for(int i=0;i<frameList.length();i++)
        {
            QDomElement frameDom=frameList.at(i).toElement();
            QString triName=frameDom.firstChildElement("SHORT-NAME").text();
            Pdu* pdu=m_pNetwork->findPduBytriName(triName);
            if(!pdu) continue;
            //name=frameDom1.firstChildElement("I-PDU-PORT-REF").text();
            pdu->setName(Utility::ParsePathToName(frameDom.firstChildElement("I-PDU-REF").text()));
            QDomNodeList sigList=frameDom.elementsByTagName("I-SIGNAL-TRIGGERING-REF");
            Message *msg=pdu->parentMsg;
            for(int j=0;j<sigList.length();j++)
            {
                Signal sig;
                QString triName=Utility::ParsePathToName(sigList.at(j).toElement().text());
                sig.parentMessage=msg;
                sig.parentPdu=pdu;
                pdu->addSignal(triName,sig);
            }
            // pdu->setName(Utility::ParsePathToName(frameDom.firstChildElement("I-PDU-REF").text()));
        }

        frameList = nodeEle.elementsByTagName("I-SIGNAL-TRIGGERING");
        for(int i=0;i<frameList.length();i++)
        {
            QDomElement frameDom=frameList.at(i).toElement();
            QString triName=frameDom.firstChildElement("SHORT-NAME").text();
            Signal *sig=m_pNetwork->findSignalBytriName(triName);
            if(!sig) continue;
            str=frameDom.firstChildElement("I-SIGNAL-PORT-REFS").firstChildElement("I-SIGNAL-PORT-REF").text();
            QString portName=Utility::ParsePathToName(str);
            str=Utility::ParsePathToName(frameDom.firstChildElement("I-SIGNAL-REF").text());
            sigMaps.insert(str,portName);
            sig->name=str;
            if(sig->name.isEmpty()) continue;
            sig->parentMessage->addSignal((*sig));
            m_pNetwork->addSignalPointer(sig);
        }

    }
    nodeList = packgeDom.elementsByTagName("CAN-COMMUNICATION-CONNECTOR");
    for(int nodeIndex=0;nodeIndex<nodeList.length();nodeIndex++)
    {
        QDomElement nodeEle=nodeList.at(nodeIndex).toElement();
        QString nodeName=nodeEle.firstChildElement("SHORT-NAME").text();
        str=nodeEle.firstChildElement("COMM-CONTROLLER-REF").text();
        QString ref=Utility::ParsePathToName(str);
        nodeMaps.insert(nodeName,ref);
        ref=Utility::ParsePathToName2(str);
        nodeMaps.insert(nodeName,ref);

        QDomNodeList childList=nodeEle.elementsByTagName("FRAME-PORT");
        for(int i=0;i<childList.length();i++)
        {
            QDomElement childEle=childList.at(i).toElement();
            str=messageMaps.key(childEle.firstChildElement("SHORT-NAME").text());
            if(str.isEmpty())  continue;
            Message *msg=m_pNetwork->findMsgByName(str);
            if(childEle.firstChildElement("COMMUNICATION-DIRECTION").text()!=QString("OUT")||!msg)
            {
                continue;
            }
            if(msg->name==nodeName)
                msg->transmitter=nodeName;
            msg->transmitters.append(nodeName);
        }
        childList=nodeEle.elementsByTagName("I-SIGNAL-PORT");
        for(int i=0;i<childList.length();i++)
        {
            QDomElement childEle=childList.at(i).toElement();
            if(childEle.firstChildElement("COMMUNICATION-DIRECTION").text()!="IN")  continue;
            str=sigMaps.key(childEle.firstChildElement("SHORT-NAME").text());
            if(str.isEmpty())  continue;
            Signal *sig=m_pNetwork->findSignalByName(str);
            if(sig)
                sig->receivers.append(nodeName);
        }
    }
    nodeList = packgeDom.elementsByTagName("CAN-COMMUNICATION-CONTROLLER");
    for(int nodeIndex=0;nodeIndex<nodeList.length();nodeIndex++)
    {
        QDomElement nodeEle=nodeList.at(nodeIndex).toElement();
        str=nodeEle.firstChildElement("SHORT-NAME").text();
        Node *pNode=m_pNetwork->findNodeByName(nodeMaps.key(str));
        if(!pNode) continue;
        QDomNodeList childList=nodeEle.elementsByTagName("CAN-CONTROLLER-CONFIGURATION");
        if(childList.length()>0)
        {
            QDomElement childEle=childList.at(0).toElement();
            str=childEle.firstChildElement("PROP-SEG").text();
            readAttributeTemplate(pNode,"Propagation Delay",AttributeValueType::Int,str);
            str=childEle.firstChildElement("SYNC-JUMP-WIDTH").text();
            readAttributeTemplate(pNode,"Number of Time Quantas per Jump Width",AttributeValueType::Int,str);
            str=childEle.firstChildElement("TIME-SEG-1").text();
            readAttributeTemplate(pNode,"Time Segment 1",AttributeValueType::Int,str);
            str=childEle.firstChildElement("TIME-SEG-2").text();
            readAttributeTemplate(pNode,"Time Segment 2",AttributeValueType::Int,str);
        }
    }

}

void ArxmlParser::readCommunication(QDomElement &packgeDom)
{
    QString str;
    QDomNodeList nodeList = packgeDom.elementsByTagName("CAN-FRAME");
    for(int nodeIndex=0;nodeIndex<nodeList.length();nodeIndex++)
    {
        QDomElement nodeEle=nodeList.at(nodeIndex).toElement();
        str=nodeEle.firstChildElement("SHORT-NAME").text();
        Message *msg=m_pNetwork->findMsgByName(str);
        if(msg)
        {
            str=nodeEle.firstChildElement("LONG-NAME").firstChildElement().text();
            msg->comment=str;
            str=nodeEle.firstChildElement("FRAME-LENGTH").text();
            if(!str.isEmpty())
                msg->size=str.toUInt();

        }
    }
    nodeList = packgeDom.elementsByTagName("I-SIGNAL-I-PDU");
    for(int nodeIndex=0;nodeIndex<nodeList.length();nodeIndex++)
    {
        QDomElement nodeEle=nodeList.at(nodeIndex).toElement();
        QString pduName=nodeEle.firstChildElement("SHORT-NAME").text();
        Pdu *pdu=m_pNetwork->findPduByName(pduName);
        if(!pdu) continue;
        Message *msg=pdu->parentMsg;
        QDomNodeList childList=nodeEle.elementsByTagName("TIME-PERIOD");
        if(childList.length()>0)
        {
            str=childList.at(0).firstChildElement("VALUE").text();
            str=QString::number((int)(str.toFloat()*1000));
            readAttributeTemplate(msg,"GenMsgCycleTime",AttributeValueType::Int,str);
        }

        childList=nodeEle.elementsByTagName("I-SIGNAL-TO-I-PDU-MAPPING");
        for(int j=0;j<childList.length();j++)
        {
            QDomElement childEle=childList.at(j).toElement();
            if(!(childEle.firstChildElement("I-SIGNAL-GROUP-REF").isNull()))
            {
                str=Utility::ParsePathToName(childEle.firstChildElement("I-SIGNAL-GROUP-REF").text());
                pdu->sigGroupNames.append(str);

                SignalGroup sigGroup;
                sigGroup.name=str;
                sigGroup.messageId=msg->id;
                msg->signalGroups.insert(str,sigGroup);
            }
            if(!(childEle.firstChildElement("I-SIGNAL-REF").isNull()))
            {
                QString sigName=Utility::ParsePathToName(childEle.firstChildElement("I-SIGNAL-REF").text());
                ByteOrder byteOrder=ByteOrder::Motorola;
                unsigned int startbit=childEle.firstChildElement("START-POSITION").text().toUInt();
                if(childEle.firstChildElement("PACKING-BYTE-ORDER").text()==QString("MOST-SIGNIFICANT-BYTE-FIRST"))
                    byteOrder=ByteOrder::Motorola;

                if(msg->m_signals.contains(sigName))
                {
                    Signal &sig=msg->m_signals[sigName];
                    sig.byteOrder=byteOrder;
                    sig.startBit=startbit;
                }
                if(m_pNetwork->pSignals.contains(sigName))
                {
                    Signal* sig=m_pNetwork->pSignals.value(sigName);
                    sig->byteOrder=byteOrder;
                    sig->startBit=startbit;
                }

            }
        }

    }
    nodeList = packgeDom.elementsByTagName("I-SIGNAL-GROUP");
    for(int nodeIndex=0;nodeIndex<nodeList.length();nodeIndex++)
    {
        QDomElement nodeEle=nodeList.at(nodeIndex).toElement();
        str=nodeEle.firstChildElement("SHORT-NAME").text();
        SignalGroup *sigGroup=m_pNetwork->findSigGroupByName(str);
        if(!sigGroup)  continue;
        QDomNodeList childList=nodeEle.elementsByTagName("I-SIGNAL-REF");
        for(int i=0;i<childList.length();i++)
        {
            str=childList.at(i).toElement().text();
            sigGroup->signal.append(Utility::ParsePathToName(str));
        }
    }
    nodeList = packgeDom.elementsByTagName("I-SIGNAL");
    for(int nodeIndex=0;nodeIndex<nodeList.length();nodeIndex++)
    {
        QDomElement nodeEle=nodeList.at(nodeIndex).toElement();
        QString sigName=nodeEle.firstChildElement("SHORT-NAME").text();
        Signal *sig=m_pNetwork->findSignalByName(sigName);
        if(!sig)  continue;
        str=nodeEle.firstChildElement("LONG-NAME").firstChildElement().text();
        sig->comment=str;
        str=nodeEle.firstChildElement("DATA-TYPE-POLICY").text();
        readAttributeTemplate(sig,"Data Type Policy",AttributeValueType::String,str);
        QDomNodeList childList=nodeEle.elementsByTagName("NUMERICAL-VALUE-SPECIFICATION");
        if(childList.length()>0)
        {
            str=childList.at(0).firstChildElement("VALUE").toElement().text();
            readAttributeTemplate(sig,"GenSigStartValue",AttributeValueType::Int,str);
        }

        childList=nodeEle.elementsByTagName("SW-DATA-DEF-PROPS-CONDITIONAL");
        if(childList.length()<1) continue;
        unsigned int bitSize=nodeEle.firstChildElement("LENGTH").text().toUInt();
        QDomElement childEle=childList.at(0).toElement();
        QString base_ref=Utility::ParsePathToName(childEle.firstChildElement("BASE-TYPE-REF").text());
        QString compu_ref=Utility::ParsePathToName(childEle.firstChildElement("COMPU-METHOD-REF").text());
        ValueType valueType=ValueType::Unsigned;
        if(base_ref.contains("sin"))
            valueType=ValueType::Signed;
        sigMaps.insert(sigName,base_ref);
        sigMaps.insert(sigName,compu_ref);
        sig->bitSize=bitSize;
        sig->valueType=valueType;
        sig=m_pNetwork->pSignals.value(sigName);
        sig->bitSize=bitSize;
        sig->valueType=valueType;
        sig->comment=sigName;
    }
    nodeList = packgeDom.elementsByTagName("NM-CHANNEL-SLEEP-MASTER");
    if(nodeList.length()>0)
    {
        str=nodeList.at(0).toElement().text();
        readAttributeTemplate(m_pNetwork,"NM Channel Sleep Master",AttributeValueType::String,str);
    }
    nodeList = packgeDom.elementsByTagName("CAN-NM-CLUSTER");
    if(nodeList.length()<1) return;
    QDomElement nmEle=nodeList.at(0).toElement();
    nodeList = nmEle.elementsByTagName("CAN-NM-NODE");
    for(int nodeIndex=0;nodeIndex<nodeList.length();nodeIndex++)
    {
        QDomElement nodeEle=nodeList.at(nodeIndex).toElement();
        str=nodeEle.firstChildElement("SHORT-NAME").text();

        Node *pNode=m_pNetwork->findNodeByName(nodeMaps.key(str));
        if(!pNode)  continue;
        str=nodeEle.firstChildElement("NM-NODE-ID").text();
        readAttributeTemplate(pNode,"Node ID",AttributeValueType::Int,str);
        str=nodeEle.firstChildElement("NM-PASSIVE-MODE-ENABLED").text();
        readAttributeTemplate(pNode,"Passive Mode Enabled",AttributeValueType::String,str);
        str=nodeEle.firstChildElement("NM-MSG-CYCLE-OFFSET").text();
        readAttributeTemplate(pNode,"NM Message Cycle Offset",AttributeValueType::Float,str);
        str=nodeEle.firstChildElement("NM-MSG-CYCLE-OFFSET").text();
        readAttributeTemplate(pNode,"NM Message Cycle Offset",AttributeValueType::Float,str);
        str=nodeEle.firstChildElement("NM-RANGE-CONFIG").firstChildElement("LOWER-CAN-ID").text();
        readAttributeTemplate(pNode,"Lower CAN ID",AttributeValueType::Int,str);
        str=nodeEle.firstChildElement("NM-RANGE-CONFIG").firstChildElement("UPPER-CAN-ID").text();
        readAttributeTemplate(pNode,"Upper CAN ID",AttributeValueType::Int,str);
    }
    str=nmEle.firstChildElement("NM-IMMEDIATE-NM-CYCLE-TIME").text();
    readAttributeTemplate(m_pNetwork,"Immediate Cycle Time",AttributeValueType::Float,str);
    str=nmEle.firstChildElement("NM-IMMEDIATE-NM-TRANSMISSIONS").text();
    readAttributeTemplate(m_pNetwork,"Immediate NM",AttributeValueType::Float,str);
    str=nmEle.firstChildElement("NM-MESSAGE-TIMEOUT-TIME").text();
    readAttributeTemplate(m_pNetwork,"NM Message Timeout",AttributeValueType::Float,str);
    str=nmEle.firstChildElement("NM-MSG-CYCLE-TIME").text();
    readAttributeTemplate(m_pNetwork,"NM Message Cycle Time",AttributeValueType::Float,str);
    str=nmEle.firstChildElement("NM-NETWORK-TIMEOUT").text();
    readAttributeTemplate(m_pNetwork,"NM Network Timeout",AttributeValueType::Float,str);
    str=nmEle.firstChildElement("NM-NID-POSITION").text();
    readAttributeTemplate(m_pNetwork,"NID Position",AttributeValueType::Int,str);
    str=nmEle.firstChildElement("NM-REMOTE-SLEEP-INDICATION-TIME").text();
    readAttributeTemplate(m_pNetwork,"Remote Sleep",AttributeValueType::Float,str);
    str=nmEle.firstChildElement("NM-REPEAT-MESSAGE-TIME").text();
    readAttributeTemplate(m_pNetwork,"Repeat Message Time",AttributeValueType::Float,str);
    str=nmEle.firstChildElement("NM-USER-DATA-LENGTH").text();
    readAttributeTemplate(m_pNetwork,"User Data Length",AttributeValueType::Int,str);
    str=nmEle.firstChildElement("NM-WAIT-BUS-SLEEP-TIME").text();
    readAttributeTemplate(m_pNetwork,"Wait Bus Sleep Time",AttributeValueType::Float,str);
}

void ArxmlParser::readDataTypes(QDomElement &packgeDom)
{
    QString str;
    QDomNodeList nodeList = packgeDom.elementsByTagName("COMPU-METHOD");
    for(int nodeIndex=0;nodeIndex<nodeList.length();nodeIndex++)
    {
        QDomElement nodeEle=nodeList.at(nodeIndex).toElement();
        str=nodeEle.firstChildElement("SHORT-NAME").text();
        Signal *sig=m_pNetwork->findSignalByName(sigMaps.key(str));
        if(!sig)  continue;

        QString unit_ref=Utility::ParsePathToName(nodeEle.firstChildElement("UNIT-REF").text());
        sigMaps.insert(sig->name,unit_ref);
        double min=0,max=0,factor=0,offset=0;
        QVector<double> minVec,maxVec;
        QDomNodeList childList = nodeEle.elementsByTagName("COMPU-SCALE");
        for(int i=0;i<childList.length();i++)
        {
            QDomElement childEle=childList.at(i).toElement();
            int minTmp=childEle.firstChildElement("LOWER-LIMIT").text().toInt();
            minVec.append(minTmp);
            maxVec.append(childEle.firstChildElement("UPPER-LIMIT").text().toInt());
            if(!(childEle.firstChildElement("COMPU-CONST").isNull()))
            {
                sig->valueDescriptions.insert(minTmp,childEle.firstChildElement("COMPU-CONST").firstChildElement().text());
            }
        }
        min=*(std::min_element(minVec.begin(),minVec.end()));
        max=*(std::max_element(maxVec.begin(),maxVec.end()));

        childList = nodeEle.elementsByTagName("COMPU-NUMERATOR");
        if(childList.length()>0)
        {
            QDomElement childEle=childList.at(0).firstChildElement("V");
            offset=childEle.text().toDouble();
            childEle=childEle.nextSiblingElement("V");
            if(!childEle.isNull())
                factor=childEle.text().toDouble();
        }

        sig->minimumPhysicalValue=min;
        sig->maximumPhysicalValue=max;
        sig->factor=factor;
        sig->offset=offset;
        if(m_pNetwork->pSignals.contains(sig->name))
        {
            sig=m_pNetwork->pSignals.value(sig->name);
            sig->minimumPhysicalValue=min;
            sig->maximumPhysicalValue=max;
            sig->factor=factor;
            sig->offset=offset;
        }

    }

    nodeList = packgeDom.elementsByTagName("UNIT");
    for(int nodeIndex=0;nodeIndex<nodeList.length();nodeIndex++)
    {
        QDomElement nodeEle=nodeList.at(nodeIndex).toElement();
        str=nodeEle.firstChildElement("SHORT-NAME").text();
        Signal *sig=m_pNetwork->findSignalByName(sigMaps.key(str));
        if(!sig) continue;
        QString unit=nodeEle.firstChildElement("DISPLAY-NAME").text();
        if(unit=="NoUnit") unit="";
        sig->unit=unit;
        if(m_pNetwork->pSignals.contains(sig->name))
        {
            sig=m_pNetwork->pSignals.value(sig->name);
            sig->unit=unit;
        }

      //  if(!sig)  continue;
    }

}

template <typename T>
bool ArxmlParser::readAttributeTemplate(T& a,QString attriName, AttributeValueType valueType, QString value)
{
    bool ok;
    AttributeDefinition & ad = m_pNetwork->attributeDefinitions[attriName];
    ad.name=attriName;
    ad.valueType=valueType;

    const std::type_info &Ttype=typeid(a);
    QString TtypeStr=QString(Ttype.name());
    if(TtypeStr.contains("Network"))
    {
        ad.objectType=AttributeDefinition::ObjectType::Network;
        if (attriName == "DBName")
        {
            m_pNetwork->name = value;
        }
    }
    else if(TtypeStr.contains("Node"))
        ad.objectType=AttributeDefinition::ObjectType::Node;
    else if(TtypeStr.contains("Message"))
        ad.objectType=AttributeDefinition::ObjectType::Message;
    else if(TtypeStr.contains("Signal"))
        ad.objectType=AttributeDefinition::ObjectType::Signal;

    Attribute &attribute=a->attributeValues[attriName];
    attribute.name=attriName;
    attribute.valueType=valueType;
    switch(attribute.valueType)
    {
        // Integer
        case AttributeValueType::Int:
            attribute.integerValue = value.toInt();
            ad.minimumIntegerValue=-60000;
            ad.maximumIntegerValue=60000;
            break;

        // Hexadecimal
        case AttributeValueType::Hex:
            attribute.hexValue = value.toInt(&ok, 10);
            break;

        // Float
        case AttributeValueType::Float:
            attribute.floatValue = value.toDouble();
            ad.minimumIntegerValue=-60000;
            ad.maximumIntegerValue=60000;
            break;

        // String
        case AttributeValueType::String:
            attribute.stringValue = value.replace("\"", "");

            break;
        case AttributeValueType::Enum:
            attribute.enumValue = value.toInt();
            break;
    }
    return true;
}

void ArxmlParser::readxmlAttriDefinition(QString objectType, QString attriName, QString attributeValueType, QStringList valueStringList)
{
    AttributeDefinition & ad = m_pNetwork->attributeDefinitions[attriName];
      ad.name=attriName;
      if (objectType == "") {
          ad.objectType = AttributeDefinition::ObjectType::Network;
      } else
      if (objectType == "BU_") {
          ad.objectType = AttributeDefinition::ObjectType::Node;
      } else
      if (objectType == "BO_") {
          ad.objectType = AttributeDefinition::ObjectType::Message;
      } else
      if (objectType == "SG_") {
          ad.objectType = AttributeDefinition::ObjectType::Signal;
      } else
      if (objectType == "EV_") {
          ad.objectType = AttributeDefinition::ObjectType::EnvironmentVariable;
      }
      if (attributeValueType == "INT") {
          ad.valueType = AttributeValueType::Int;
          ad.minimumIntegerValue = valueStringList[0].toInt();
          ad.maximumIntegerValue = valueStringList[1].toInt();
      } else
      if (attributeValueType == "HEX") {
          bool ok;
          ad.valueType = AttributeValueType::Hex;
          ad.minimumHexValue = valueStringList[0].toInt(&ok, 10);
          ad.maximumHexValue = valueStringList[1].toInt(&ok, 10);
      } else
      if (attributeValueType == "FLOAT") {
          ad.valueType = AttributeValueType::Float;
          ad.minimumFloatValue = valueStringList[0].toDouble();
          ad.maximumFloatValue = valueStringList[1].toDouble();
      } else
      if (attributeValueType == "STRING") {
          ad.valueType = AttributeValueType::String;
      } else
      if (attributeValueType == "ENUM") {
          ad.valueType = AttributeValueType::Enum;
          //valueStringList = match.captured(4).split(",");
          for (int i = 0; i < valueStringList.size(); i++)
              ad.enumValues << valueStringList[i].split("\"", QString::SkipEmptyParts);
      }
}

QDomElement ArxmlParser::getFirstChild(QDomElement &ele, QString &tagName)
{
    QDomNodeList eleList=ele.elementsByTagName(tagName);
    if(eleList.length()>0)
        return eleList.at(0).toElement();
    else
        return QDomElement();
}

Status ArxmlParser::loadArxml(const QString &fileName)
{
    QFile file(fileName);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return Status::FileOpenError;
    m_pNetwork->nodes.clear();
    m_pNetwork->removeAllMessages();
    qDebug()<<"open ok"<<QTime::currentTime().toString("mm::ss");
    QDomDocument document;
    QString         strError;
    int             errLin = 0, errCol = 0;
    if( !document.setContent(&file, false, &strError, &errLin, &errCol) ) {
      qDebug()<<"parse file failed at line"<<errLin<<",column"<<errCol<<","<<strError;
      file.close();
      return Status::Unsupported;
    }
    if( document.isNull() ) {
               qDebug()<<"document is null !";
               file.close();
               return Status::Unsupported;
           }
    QDomElement root = document.documentElement();
    root=root.firstChildElement("AR-PACKAGES");
    if(root.isNull())
    {
        file.close();
        return Status::Unsupported;
    }
    QDomElement packgeDom=root.firstChildElement("AR-PACKAGE");
    while(!packgeDom.isNull())
    {
        QString packgeName=packgeDom.firstChildElement("SHORT-NAME").text();
        if(packgeName=="Topology")
        {
            readTopology(packgeDom);
            break;
        }
        packgeDom=packgeDom.nextSiblingElement();
    }
    packgeDom=root.firstChildElement("AR-PACKAGE");
    while(!packgeDom.isNull())
    {
        QString packgeName=packgeDom.firstChildElement("SHORT-NAME").text();
        if(packgeName=="Communication")
        {
            readCommunication(packgeDom);
        }
        else if(packgeName=="DataTypes")
        {
            readDataTypes(packgeDom);
        }
        packgeDom=packgeDom.nextSiblingElement();
    }
    file.close();

    qDebug()<<"file close"<<QTime::currentTime().toString("mm::ss");
    return Status::Ok;
}


}
}
