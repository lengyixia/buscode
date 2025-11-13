#include <QFileInfo>

#include "gbldata.h"

QMap<QString, QIcon> GblData::m_publicIconMap;

GblData::GblData()
{

}

void GblData::initVariables()
{
    // init global class
    GblData::m_publicIconMap.insert(
        ITEM_ICON_Network, QIcon(QStringLiteral(":network"))
            );
    GblData::m_publicIconMap.insert(
        ITEM_ICON_ECU, QIcon(QStringLiteral(":ecu"))
            );
    GblData::m_publicIconMap.insert(
        ITEM_ICON_ENV, QIcon(QStringLiteral(":env"))
            );
    GblData::m_publicIconMap.insert(
        ITEM_ICON_Node, QIcon(QStringLiteral(":node"))
            );
    GblData::m_publicIconMap.insert(
        ITEM_ICON_Message, QIcon(QStringLiteral(":message"))
            );
    GblData::m_publicIconMap.insert(
        ITEM_ICON_Signal, QIcon(QStringLiteral(":signal"))
            );
    GblData::m_publicIconMap.insert(
        ITEM_ICON_Val, QIcon(QStringLiteral(":val"))
            );
}

QString GblData::dbcGetDBName(const QString &fileName, Vector::DBC::Network *network)
{
    QString dbName;

    QFileInfo fileinfo = QFileInfo(fileName);
    dbName = fileinfo.fileName();

    for (auto ci = network->attributeValues.constBegin();
       ci != network->attributeValues.constEnd();
       ci++)
    {
        if (ci.value().name == DBC_ATTR_DBNAME)
        {
            dbName = ci.value().stringValue;
            break;
        }
    }

    return dbName;
}

int GblData::dbcGetNetworkAttributes(QMap<QString, Vector::DBC::Attribute *> &mapNA, Vector::DBC::Network *pNetwork)
{
    int count = 0;
    QString strAttrName;

    for (auto attributeDefinition: pNetwork->attributeDefinitions)
    {
        if (attributeDefinition.objectType != Vector::DBC::AttributeDefinition::ObjectType::Network)
            continue;

        if (attributeDefinition.name == DBC_ATTR_DBNAME)
            continue;

        QMap<QString, Vector::DBC::Attribute>::iterator itAttrDefault;
        itAttrDefault = pNetwork->attributeDefaults.find(attributeDefinition.name);
        if (itAttrDefault != pNetwork->attributeDefaults.end())
        {
            mapNA.insert(attributeDefinition.name, &itAttrDefault.value());
        }

        QMap<QString, Vector::DBC::Attribute>::iterator itAttrValue;
        itAttrValue = pNetwork->attributeValues.find(attributeDefinition.name);
        if (itAttrValue != pNetwork->attributeValues.end())
        {
            mapNA.insert(attributeDefinition.name, &itAttrValue.value());
        }

        count++;
    }

    return count;
}

int GblData::dbcGetNodeAttributes(
    QMap<QString, Vector::DBC::Attribute *> &mapNA,
    Vector::DBC::Network *pNetwork,
    Vector::DBC::Node *pNode)
{
    int count = 0;
    QString strAttrName;

    for (auto attributeDefinition: pNetwork->attributeDefinitions)
    {
        if (attributeDefinition.objectType != Vector::DBC::AttributeDefinition::ObjectType::Node)
            continue;

        if (attributeDefinition.name == DBC_ATTR_DBNAME)
            continue;

        QMap<QString, Vector::DBC::Attribute>::iterator itAttrDefault;
        itAttrDefault = pNetwork->attributeDefaults.find(attributeDefinition.name);
        if (itAttrDefault != pNetwork->attributeDefaults.end())
        {
            mapNA.insert(attributeDefinition.name, &itAttrDefault.value());
        }

        QMap<QString, Vector::DBC::Attribute>::iterator itAttrValue;
        itAttrValue = pNode->attributeValues.find(attributeDefinition.name);
        if (itAttrValue != pNode->attributeValues.end())
        {
            mapNA.insert(attributeDefinition.name, &itAttrValue.value());
        }

        count++;
    }

    return count;
}

int GblData::dbcGetMessageAttributes(
    QMap<QString, Vector::DBC::Attribute *> &mapNA,
    Vector::DBC::Network *pNetwork,
    Vector::DBC::Message *pMsg)
{
    int count = 0;
    QString strAttrName;

    for (auto attributeDefinition: pNetwork->attributeDefinitions)
    {
        if (attributeDefinition.objectType != Vector::DBC::AttributeDefinition::ObjectType::Message)
            continue;

        if (attributeDefinition.name == DBC_ATTR_DBNAME)
            continue;

        QMap<QString, Vector::DBC::Attribute>::iterator itAttrDefault;
        itAttrDefault = pNetwork->attributeDefaults.find(attributeDefinition.name);
        if (itAttrDefault != pNetwork->attributeDefaults.end())
        {
            mapNA.insert(attributeDefinition.name, &itAttrDefault.value());
        }

        QMap<QString, Vector::DBC::Attribute>::iterator itAttrValue;
        itAttrValue = pMsg->attributeValues.find(attributeDefinition.name);
        if (itAttrValue != pMsg->attributeValues.end())
        {
            mapNA.insert(attributeDefinition.name, &itAttrValue.value());
        }

        count++;
    }

    return count;
}

int GblData::dbcGetSignalAttributes(
    QMap<QString, Vector::DBC::Attribute *> &mapNA,
    Vector::DBC::Network *pNetwork,
    Vector::DBC::Signal *pSignal)
{
    int count = 0;
    QString strAttrName;

    for (auto attributeDefinition: pNetwork->attributeDefinitions)
    {
        if (attributeDefinition.objectType != Vector::DBC::AttributeDefinition::ObjectType::Signal)
            continue;

        if (attributeDefinition.name == DBC_ATTR_DBNAME)
            continue;

        QMap<QString, Vector::DBC::Attribute>::iterator itAttrDefault;
        itAttrDefault = pNetwork->attributeDefaults.find(attributeDefinition.name);
        if (itAttrDefault != pNetwork->attributeDefaults.end())
        {
            mapNA.insert(attributeDefinition.name, &itAttrDefault.value());
        }

        QMap<QString, Vector::DBC::Attribute>::iterator itAttrValue;
        itAttrValue = pSignal->attributeValues.find(attributeDefinition.name);
        if (itAttrValue != pSignal->attributeValues.end())
        {
            mapNA.insert(attributeDefinition.name, &itAttrValue.value());
        }

        count++;
    }

    return count;
}

void GblData::dbcGetAttributeDefinitions(std::set<std::string> &setAttrsName,
                    Vector::DBC::AttributeDefinition::ObjectType objectType,
                    Vector::DBC::Network *network)
{
    std::string strAttrName;
#if 0
    for (auto attributeDefinition: network->attributeDefinitions)
    {
        if (attributeDefinition.second.objectType != objectType)
            continue;

        strAttrName = attributeDefinition.second.name;
        setAttrsName.insert(strAttrName);
    }
#endif
    return;
}

QString GblData::dbcDumpAttributeDefinitionByName(QString name,
    Vector::DBC::Network *network)
{
    auto it = network->attributeDefinitions.find(name);
    if (it == network->attributeDefinitions.constEnd())
        return QString();

    return dbcAttributeDefinition2Str(it.value());
}

QString GblData::dbcAttributeDefinition2Str(const Vector::DBC::AttributeDefinition &ad)
{
    QString tempString;

    switch(ad.valueType)
    {
        // Integer
        case Vector::DBC::AttributeValueType::Int:
            tempString.append("Int");
            tempString.append(QString(" [ %1 ... %2 ]").arg(ad.minimumIntegerValue).arg(ad.maximumIntegerValue));
            break;

        // Hexadecimal
        case Vector::DBC::AttributeValueType::Hex:
            tempString.append("Hex");
            tempString.append(QString(" [ 0x%1 ... 0x%2 ]").arg(ad.minimumHexValue, 0, 16).arg(ad.maximumHexValue, 0, 16));
            break;

        // Float
        case Vector::DBC::AttributeValueType::Float:
            tempString.append("Float");
            tempString.append(QString(" [ %1 ... %2 ]").arg(ad.minimumFloatValue).arg(ad.maximumFloatValue));
            break;

        // String
        case Vector::DBC::AttributeValueType::String:
            tempString.append("String");
            break;

        // Enumeration
        case Vector::DBC::AttributeValueType::Enum:
            tempString.append("Enumeration ");
            tempString.append(ad.enumValues.join(","));
            break;
    }

    return tempString;
}

/**
 * [GblData::dbcGetAttributesDefault get all attributes of the object and set with default value]
 *
 * @param mapAttr      [return name/value pair of attributes]
 * @param objectType   [description]
 * @param network      [description]
 */

void GblData::dbcGetAttributesDefault(QMap<QString, QString> &mapAttr,
                    Vector::DBC::AttributeDefinition::ObjectType objectType,
                    Vector::DBC::Network *network)
{
    QString qTempStr;
    QMap<QString, Vector::DBC::Attribute>::iterator itMap;

    for (auto attributeDefinition: network->attributeDefinitions)
    {
        if (attributeDefinition.objectType != objectType)
            continue;

        mapAttr.insert(attributeDefinition.name, "");
    }

    for (auto ci = mapAttr.constBegin(); ci != mapAttr.constEnd(); ci++)
    {
        itMap = network->attributeDefaults.find(ci.key());
        if ((itMap) != network->attributeDefaults.end())
        {
            qTempStr = GblData::dbcGetStrAttributeValue(
                        &(itMap.value()),
                        objectType,
                        network);

            mapAttr[ci.key()] = qTempStr;
        }
    }

}

QString GblData::dbcGetStrAttributeValue(
    Vector::DBC::Attribute *attr,
    Vector::DBC::AttributeDefinition::ObjectType objectType,
    Vector::DBC::Network *network)
{
    QString strAttrValue = "";

    if (attr->valueType == Vector::DBC::AttributeValueType::String)
    {
        strAttrValue = attr->stringValue;
    }
    else
    if (attr->valueType == Vector::DBC::AttributeValueType::Int)
    {
        strAttrValue = QString::number(attr->integerValue, 10);
    }
    else
    if (attr->valueType == Vector::DBC::AttributeValueType::Hex)
    {
        strAttrValue = QString("0x") + QString::number(attr->hexValue,16).toUpper();
    }
    else
    if (attr->valueType == Vector::DBC::AttributeValueType::Float)
    {
        strAttrValue = QString::number(attr->floatValue, 10, 2);
    }
    else
    if (attr->valueType == Vector::DBC::AttributeValueType::Enum)
    {
        QStringList *enumStr;

        enumStr = dbcGetAttributeDefinitionEnum(objectType, attr->name, network);
        if (enumStr != nullptr)
        {
            strAttrValue = (*enumStr)[attr->enumValue];
        }
    }

    return strAttrValue;
}

QStringList *GblData::dbcGetAttributeDefinitionEnum(
    Vector::DBC::AttributeDefinition::ObjectType objType,
    QString sName,
    Vector::DBC::Network *network
)
{
    for (auto ci = network->attributeDefinitions.constBegin();
        ci != network->attributeDefinitions.constEnd();
        ci++)
    {
        if (ci.value().objectType != objType)
            continue;

        if (
            (ci.value().valueType == Vector::DBC::AttributeValueType::Enum) &&
            (sName == ci.value().name)
            )
        {
            return const_cast<QStringList *>(&(ci.value().enumValues));
        }
    }

    return nullptr;
}

QList<Vector::DBC::Message *> GblData::dbcGetTxMessages4Node(
    const QString nodeName,
    Vector::DBC::Network *network
)
{
    QList<Vector::DBC::Message *> xMsgs;
    QMap<unsigned int, Vector::DBC::PMessage>::const_iterator ci;

    for (ci = network->messages.constBegin();
        ci != network->messages.constEnd();
        ci++)
    {
        Vector::DBC::Message *pMsg = const_cast<Vector::DBC::Message *>(ci.value().get());

        if (pMsg->transmitter.isEmpty())
        {
            if (pMsg->transmitters.contains(nodeName))
                xMsgs.append(pMsg);
        }
        else
        {
            if (pMsg->transmitter == nodeName)
                xMsgs.append(pMsg);
        }
    }

    return xMsgs;
}

QList<Vector::DBC::Message *> GblData::dbcGetRxMessages4Node(
    const QString nodeName,
    Vector::DBC::Network *network
)
{
    QList<Vector::DBC::Message *> xMsgs;
    QMap<unsigned int, Vector::DBC::PMessage>::const_iterator ci;

    for (ci = network->messages.constBegin();
        ci != network->messages.constEnd();
        ci++)
    {
        Vector::DBC::Message *pMsg = const_cast<Vector::DBC::Message *>(ci.value().get());
        for (auto sig : ci.value()->m_signals)
        {
            if (sig->receivers.contains(nodeName))
            {
                xMsgs.append(pMsg);
                break;
            }
        }
    }

    return xMsgs;
}

QStringList GblData::dbcGetRxNodesByMessage(const Vector::DBC::Message *pMsg)
{
    QStringList slNodes;

    for (auto sig : pMsg->m_signals)
    {
        for (int i = 0; i < sig->receivers.size(); i++)
        {
            if (!slNodes.contains(sig->receivers.at(i)))
                slNodes.append(sig->receivers.at(i));
        }
    }

    return slNodes;
}

QString GblData::dbcGetMessageSignalGroup(
    const QString sigName,
    const Vector::DBC::Message *message
)
{
    for (auto sg : message->signalGroups)
    {
        if (sg.signal.contains(sigName))
            return sg.name;
    }

    return QString();
}

Vector::DBC::Signal *GblData::dbcGetTxSignal4Node(
    const QString nodeName,
    const QString sigName,
    Vector::DBC::Message **message,
    Vector::DBC::Network *network
    )
{
    QMap<QString, Vector::DBC::PSignal>::const_iterator ciSig;
    QList<Vector::DBC::Message *> xMsgs;

    xMsgs = dbcGetTxMessages4Node(nodeName, network);
    for (auto xMsg : xMsgs)
    {
        for (ciSig = xMsg->m_signals.constBegin();
            ciSig != xMsg->m_signals.constEnd();
            ciSig++
        )
        {
            if (ciSig.value()->name == sigName)
            {
                *message = xMsg;
                return const_cast<Vector::DBC::Signal *>((ciSig.value().get()));
            }
        }
    }

    return nullptr;
}

Vector::DBC::Signal *GblData::dbcGetRxSignal4Node(
    const QString nodeName,
    const QString sigName,
    Vector::DBC::Message **message,
    Vector::DBC::Network *network
    )
{
    QMap<QString, Vector::DBC::PSignal>::const_iterator ciSig;
    QList<Vector::DBC::Message *> xMsgs;

    xMsgs = dbcGetRxMessages4Node(nodeName, network);
    for (auto xMsg : xMsgs)
    {
        for (ciSig = xMsg->m_signals.constBegin();
            ciSig != xMsg->m_signals.constEnd();
            ciSig++
        )
        {
            if (ciSig.value()->name == sigName)
            {
                *message = xMsg;
                return const_cast<Vector::DBC::Signal *>((ciSig.value().get()));
            }
        }
    }
    return nullptr;
}
