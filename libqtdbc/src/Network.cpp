#include "Network.h"

#include <QDebug>
#include <QRegularExpression>
#include <QtEndian>

namespace Vector {
namespace DBC {

quint16 calculateCRC16(const QByteArray &data,quint16 poly,quint16 init,quint16 xorout)
{
    quint16 crc = init;
    for(quint16 ch : data)
    {
        crc ^= (ch << 8);
        for(int i =0;i<8;++i)
        {
            if(crc & 0x8000)
            {
                crc = (crc << 1) ^ poly;
            }
            else
            {
                crc <<= 1;
            }
        }
    }
    return crc ^ xorout;
}

Network::Network() :
    version(),
    newSymbols()
#if 0
    bitTiming(),
    nodes(),
    valueTables(),
    messages(),
    environmentVariables(),
    signalTypes(),
    comment(),
    attributeDefinitions(),
    attributeDefaults(),
    attributeValues(),
    attributeRelationValues()
#endif
{
    /* nothing to do here */
}

void Network::getIsCanFd_Brs(unsigned int CANID, bool &isCanFd, bool &brs)
{
    auto msg=findMsgByID(CANID);
    if(msg)
    {
        if(msg->frameSize>8) //帧长度>8
        {
            isCanFd=true;
            brs=true;
            return;
        }
    }
    auto iter=attributeDefaults.find("CANFD_BRS");
    if(iter!=attributeDefaults.end())
    {
        auto& v= iter.value();
        switch(v.valueType){
        case  AttributeValueType::Int:
        case  AttributeValueType::Hex:
            isCanFd=v.integerValue?true:false;
            brs=v.integerValue?true:false;
            break;
        case AttributeValueType::Enum:
            isCanFd=v.stringValue=="1"?true:false;
            brs=v.stringValue=="1"?true:false;
            break;
        default:
            break;
        }
        return;
    }

    auto iter2=attributeDefaults.find("BusType");
    if(iter2!=attributeDefaults.end()){
        auto &v=iter2.value();
        if(v.stringValue.contains("FD",Qt::CaseInsensitive)){
            isCanFd=true;
            brs=true;
            return;
        }
    }



}

Node *Network::findNodeByName(QString name)
{
    auto it = nodes.find(name);
    if (it != nodes.end())
        return &it.value();

    return nullptr;
}

bool Network::addNode(Node &node)
{
    nodes.insert(node.name, node);
    return true;
}

void Network::removeAllMessages()
{
    messages.clear();
}

Message *Network::findMsgByID(unsigned int id)
{
    auto it = messages.find(id);
    if (it != messages.end())
        return it.value().get();

    return NULL;
}

Message *Network::findMsgByName(QString name)
{
    for (auto ciMsg = messages.constBegin();
        ciMsg != messages.constEnd();
        ciMsg++)
    {
        if (ciMsg.value()->name == name)
        {
            return ciMsg.value().get();
        }
    }

    return NULL;
}

Pdu *Network::findPduBytriName(QString triName)
{
    for (auto ciMsg = messages.constBegin();
        ciMsg != messages.constEnd();
        ciMsg++)
    {
        auto it=ciMsg.value()->m_pdus.find(triName);
        if (it != ciMsg.value()->m_pdus.end())
            return it.value().get();
    }
    return NULL;
}

Pdu *Network::findPduByName(QString name)
{
    for (auto ciMsg = messages.constBegin();
        ciMsg != messages.constEnd();
        ciMsg++)
    {
        auto pdus=ciMsg.value()->m_pdus;
        for(auto pdu=pdus.constBegin();pdu!=pdus.constEnd();pdu++)
        {
            if(pdu.value()->name==name)
            {
                return pdu.value().get();
            }
        }
    }
    return NULL;
}

SignalGroup *Network::findSigGroupByName(QString name)
{
    for (auto ciMsg = messages.constBegin();
        ciMsg != messages.constEnd();
        ciMsg++)
    {
        auto siggroups=ciMsg.value()->signalGroups;
        for(auto siggroup=siggroups.constBegin();siggroup!=siggroups.constEnd();siggroup++)
        {
            if(siggroup.value().name==name)
                return const_cast<SignalGroup *>(&(siggroup.value()));
        }
    }
    return NULL;
}

Signal * Network::findSignalBytriName(const QString name)
{
    for (auto ciMsg= messages.constBegin() ; ciMsg!=messages.constEnd(); ciMsg++ )
    {
        for(auto pdu=ciMsg.value()->m_pdus.constBegin();pdu!=ciMsg.value()->m_pdus.constEnd();pdu++)
        {
            auto it=pdu.value()->m_signals.find(name);
            if (it != pdu.value()->m_signals.end())
            {
                return it.value().get();
            }
        }
    }
    return NULL;
}

Signal *Network::findSignalByName(const QString name)
{
#if 1
    for (auto ciMsg = messages.constBegin();
        ciMsg != messages.constEnd();
        ciMsg++)
    {
        auto it = ciMsg.value()->m_signals.find(name);
        if (it != ciMsg.value()->m_signals.end())
            return it.value().get();
    }
#else

    // be careful!! following format is wrong, because msg is a new local var
    // which will be released when function finish! and we also found stack
    // overflow issue.

    for (auto msg : messages)
    {
        auto it = msg.m_signals.find(name);
        if (it != msg.m_signals.end())
            return &it.value();
    }
#endif
    return NULL;
}

bool Network::addMessage(PMessage &msg)
{
    messages.insert(msg->id, msg);
    return true;
}

#ifdef SUPPORT_NETWORK_SIGNAL
bool Network::addSignalPointer(PSignal sig)
{
#ifndef F_NO_DEBUG
    if (pSignals.find(sig->name) != pSignals.end())
    {
        qDebug() << "Add duplicate signal " << sig->name;
    }
#endif
    pSignals.insert(sig->name, sig);
    return true;
}
#endif

AttributeDefinition *Network::findAttributeDefinitionByName(QString name)
{
    auto it = attributeDefinitions.find(name);
    if (it != attributeDefinitions.end())
        return &it.value();

    return NULL;
}

EnvironmentVariable *Network::findEnvrionmentVariablebyName(QString name)
{
    auto it = environmentVariables.find(name);
    if (it != environmentVariables.end())
        return &it.value();

    return NULL;
}

void Vector::DBC::Network::e2eVerification(quint32 id, QByteArray &rawData, quint16 poly, quint16 init, quint16 xorout)
{
    return;
    if(id > 0x7FF) return;
    if(rawData.size() < 3) return;
//    qInfo() << "raw data: "<< rawData.toHex(' ');

    //判断该id的消息是否包含有名称中有Crc和alvCnt信号,并记录
    if(needDealE2EMap.contains(id))
    {
        if(!needDealE2EMap[id]) return;
    }
    else
    {
        bool hasCrc = false;
        bool hasAlvCnt = false;
        bool isBigEnd = true;
        if(messages.contains(id))
        {
            for(auto it = messages[id]->m_signals.begin();it!=messages[id]->m_signals.end();++it)
            {
                //正则表达式匹配Crc+数字+Val 5.29（jyq）
                QRegularExpression regex("Crc\\d+Val");
                if(regex.match(it.key()).hasMatch())
                {
                    hasCrc = true;
                    auto a = it.value();
                    isBigEnd = (it.value()->byteOrder == ByteOrder::BigEndian);
                }

                QRegularExpression regex2("AlvCnt\\d+Val");
                if(regex2.match(it.key()).hasMatch()) hasAlvCnt = true;
            }
        }

        if(hasCrc && hasAlvCnt)
        {
            needDealE2EMap[id] = true;
            aliveAndEndMap.insert(id,std::make_pair(0,isBigEnd));
        }
        else
        {
            needDealE2EMap[id] = false;
            return;
        }
    }

    auto &[aliveCounter,isBigEnd] = aliveAndEndMap[id];
    //修改前3字节
    quint16 dataId = id + 0xF800;
    QByteArray test = rawData;
    test.remove(0,3);
    test.prepend(aliveCounter);
    test.append(dataId);
    test.append(dataId >> 8);

    //生成结果
    quint16 crcRet = calculateCRC16(test,poly,init,xorout);

    if(isBigEnd)
    {
        crcRet = qToBigEndian(crcRet);
    }
    rawData[0] = crcRet;
    rawData[1] = crcRet >> 8;
    rawData[2] = aliveCounter;

    if(++aliveCounter > 255)
    {
        aliveCounter = 0;
    }
}







}
}
