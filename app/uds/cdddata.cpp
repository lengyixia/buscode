#include "cdddata.h"

#include <QFileDialog>
#include <QtXml>
#include <QMap>
#include <QDebug>
#include <QDomNodeList>
#include <QDomNamedNodeMap>
//#include "commoninfo.h"
/// @date: 2023.08.30 change by name
/// @brief:
#define DEBUG

#ifdef DEBUG
#define Debug(arg) qInfo() << __func__ << __LINE__ << arg
#else
#define Debug(arg)
#endif

QScopedPointer<CddData> CddData::self;
CddData *CddData::instance()
{
    if (self.isNull()) {
        static QMutex mutex;
        QMutexLocker locker(&mutex);
        if (self.isNull()) {
            self.reset(new CddData());
        }
    }
    return self.data();
}

CddData::CddData(QObject *parent)
    : QObject(parent)
{

}

void CddData::parseCddFile(const QString &cddfileName)
{
    // 1. get cdd file
    if (cddfileName.isEmpty()) return;

    // 2. parse parent node
    // clear all infos
    clearAllService();

    QDomDocument document;
    QFile file(cddfileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        Debug("open file failed!");
        return;
    } else {
        if (!document.setContent(&file)) {
            Debug("content set failed!");
            return;
        }
        file.close();
    }

    QDomElement root = document.documentElement();

    Debug("root node:" << root.tagName());

    QDomNodeList nodelist = root.elementsByTagName("ECUDOC");

    if (nodelist.length() == 0) {
        Debug("ECUDOC node not found!");
        return;
    }

    QDomNode ecu_docNode = nodelist.at(0);

    load_data_types(ecu_docNode);

    load_did(ecu_docNode);

    load_routine_id(ecu_docNode);

    load_dtc(ecu_docNode);

    load_ecu_info(ecu_docNode);

    load_attrs(ecu_docNode);

    load_negative_codes(ecu_docNode);

    load_services(ecu_docNode);

    m_cddIsLoaded = true;

    emit sigCddIsLoaded(true);

//    load_dtc_version2(ecu_doc);
}

void CddData::clearAllService()
{
    m_session.clear();
    m_identification.clear();
    m_securityAccess.clear();
    m_controlDTCSetting.clear();
    m_routine.clear();
    m_communicationControl.clear();
    m_ecuReset.clear();
    m_faultMemory.clear();
    m_testerPresent.clear();
}

void CddData::load_attrs(QDomNode &ecu_node)
{
    QDomNodeList attrs = ecu_node.toElement().elementsByTagName("ATTRCATS");
    if (attrs.length() == 0) return;
    QDomNode node = attrs.at(0);
    QDomNodeList attrList = node.toElement().elementsByTagName("ATTRCAT");
    for (int i = 0; i < attrList.length(); i++) {
        QDomNode node = attrList.at(i);
        QString id = node.attributes().namedItem("id").nodeValue();
        QString value = getNodeName(node);
        m_attrsTbl.insert(id, value);
    }
}

QString CddData::getNodeGrandsonByAttr(QDomNode &ecu_node, const QString &son, const QString &attr)
{
    QDomNodeList list = ecu_node.toElement().elementsByTagName(son);
    for (int i = 0; i < list.length(); i++) {
        QDomNode node = list.at(i);
        QString v = node.attributes().namedItem("v").nodeValue();
        if (v == attr) {
            return node.firstChildElement("TUV").text();
        }
    }
    return QString();
}

QString CddData::getNodeGrandson(const QDomNode &ecu_node, const QString &father, const QString &son)
{
    QDomElement fatherEleemnt = ecu_node.firstChildElement(father);
    QDomElement sonElement = fatherEleemnt.firstChildElement(son);
    return sonElement.text();
}

void CddData::load_negative_codes(QDomNode &ecu_node)
{
    QDomNodeList nl = ecu_node.toElement().elementsByTagName("NEGRESCODES");
    Q_ASSERT(nl.size() == 1);
    QDomNode node = nl.at(0);
    QDomNodeList negCodList = node.toElement().elementsByTagName("NEGRESCODE");
    for (int i = 0; i < negCodList.length(); i++) {
        QDomNode nn = negCodList.at(i);
        int id = nn.attributes().namedItem("v").nodeValue().toInt();
        QString name = getNodeName(nn);
        m_negResCodeTbl.insert(id, name);
    }
}

void CddData::parseIdentificationService(QDomNode &node)
{
    // 1. got info
    // 2. parse read or write
    QDomNodeList instList = node.toElement().elementsByTagName("DIAGINST");
    for (int i = 0; i < instList.length(); i++) {
        QDomNode node = instList.at(i);
        quint16 did = node.firstChildElement("STATICVALUE").attributeNode("v").nodeValue().toUShort();
        QDomNodeList servicelist = node.toElement().elementsByTagName("SERVICE");
        for (int j = 0; j < servicelist.length(); j++) {
            QDomNode serviceNode = servicelist.at(j);
            ServiceData service;
            QString serviceName = getNodeName(serviceNode);
            if (serviceName == "Read") {
                service.serviceId = 0x22;
            } else if (serviceName == "Write") {
                service.serviceId = 0x2E;
            }
            service.serviceName = getNodeGrandson(serviceNode, "SHORTCUTNAME", "TUV");
            service.rawData.append((did >> 8) & 0xFF);
            service.rawData.append(did & 0xFF);
            m_identification.append(service);
        }

    }
    printServiceInClass(m_identification);
}

void CddData::printServiceInClass(const QList<ServiceData> &sl)
{
    for (int i = 0; i < sl.length(); i++) {
        const ServiceData &data = sl.at(i);
       // Debug(QString::number(data.serviceId, 16) << " " << data.rawData.toHex(' ') << " " << data.serviceInfo);
    }
}

void CddData::parseSecurityAccessService(QDomNode &node)
{
    // service id 0x27
    // service subfunction /DIAGINST/STATICVALUE 'v'
    // service serviceHeadName 1 /DIAGINST/NAME/TUV 'Seed Level #1'
    // service serviceActionName 2 /DIAGINST/SERVICE/NAME
    QDomNodeList instList = node.toElement().elementsByTagName("DIAGINST");
    for (int i = 0; i < instList.length(); i++) {
        QDomNode node = instList.at(i);
        ServiceData service;
        service.serviceId = 0x27;
        QString serviceHeadName = getNodeName(node);
        quint8 subfunction = node.firstChildElement("STATICVALUE").attributes().namedItem("v").nodeValue().toUInt();
        service.rawData.append(subfunction);

        QDomNode serviceNode = node.firstChildElement("SERVICE");
        QString serviceActionName = getNodeName(serviceNode);
        service.serviceName = serviceHeadName + " " + serviceActionName;
        m_securityAccess.append(service);
    }
    printServiceInClass(m_securityAccess);

}

void CddData::parseFaultMemory(QDomNode &node)
{
    QDomNodeList serviceList = node.toElement().elementsByTagName("SERVICE");
    for (int i = 0; i < serviceList.length(); i++) {
        // id 19
        // raw Data 01
        // name  SHORTCUTNAME
        QDomNode node = serviceList.at(i);
        QString data = getNodeName(node);
        QStringList sl = data.split(" ");

        // 19 01
        // 14
        if (sl.size() < 1) {
            return;
        }
        QString id = sl.at(0);
        QString subFunction;
        if (sl.size() > 1) {
            subFunction = sl.at(1);
        }
        ServiceData service;
        bool ok = false;
        service.serviceId = id.toUInt(&ok, 16);

//        service.rawData.append((quint8)(subFunction.toUInt(&ok, 16)));

        for (int i = 1; i < sl.length(); i++) {
            QString item = sl.at(i);
            service.rawData.append((quint8)(item.toUInt(&ok, 16)));
        }

        service.serviceName = getNodeGrandson(node, "SHORTCUTNAME", "TUV");
        m_faultMemory.append(service);
    }
    printServiceInClass(m_faultMemory);
}

void CddData::parseSessionServices(QDomNode &sessionNode)
{
    if (!sessionNode.isNull()) {
        // get diaginst
        QDomNodeList instList = sessionNode.toElement().elementsByTagName("DIAGINST");
        for (int i = 0; i < instList.length(); i++) {
            QDomNode node = instList.at(i);
            ServiceData service;
            service.serviceId = 0x10;
            service.serviceName = getNodeName(node);
            quint8 subfunction = node.firstChildElement("STATICVALUE").attributeNode("v").nodeValue().toUInt();
            service.rawData.append(subfunction);
            m_session.append(service);
        }
    }

    printServiceInClass(m_session);

}

void CddData::parseControlDTCSetting(QDomNode &ecu_node)
{
    QDomNodeList instlist = ecu_node.toElement().elementsByTagName("DIAGINST");
    for (int i = 0; i < instlist.length(); i++) {
        QDomNode node = instlist.at(i);
        quint8 serviceId = 0x85;
        quint8 subFunction = node.firstChildElement("STATICVALUE").attributeNode("v").nodeValue().toUInt();
        QString baseName = getNodeName(node);
        QDomNodeList serviceList = node.toElement().elementsByTagName("SERVICE");
        for (int i = 0; i < serviceList.length(); i++) {
            QDomNode serviceNode = serviceList.at(i);
            QString actionName = getNodeName(serviceNode);
            ServiceData data;
            data.serviceId = serviceId;
            data.serviceName = baseName + " " + actionName;
            data.rawData.append(subFunction);
            m_controlDTCSetting.append(data);
        }
    }

    printServiceInClass(m_controlDTCSetting);
}

void CddData::parseCommunicationControl(QDomNode &ecu_node)
{
    QDomNodeList instlist = ecu_node.toElement().elementsByTagName("DIAGINST");
    for (int i = 0; i < instlist.length(); i++) {
        QDomNode node = instlist.at(i);
        QString name = getNodeName(node);
        QString subFunction = node.firstChildElement("STATICVALUE").attributeNode("v").nodeValue();
        QDomNodeList serviceList = node.toElement().elementsByTagName("SERVICE");
        for (int j = 0; j < serviceList.length(); j++) {
            QDomNode serviceNode = serviceList.at(j);
            QString subId = getNodeName(serviceNode);
            QString info = name + " " + subId;
            ServiceData data;
            data.serviceId = 0x28;
            bool ok = false;
            data.rawData.append(subFunction.toUInt(&ok, 16));
            data.rawData.append(subId.toUInt(&ok, 16));
            data.serviceName = info;
            m_communicationControl.append(data);
        }
    }
    printServiceInClass(m_communicationControl);
}

void CddData::parseRoutine(QDomNode &ecu_node)
{
   QDomNodeList instList = ecu_node.toElement().elementsByTagName("DIAGINST");
   quint8 id = 0x31;

   for (int i = 0; i < instList.length(); i++) {
       QDomNode node = instList.at(i);
       QString baseName = getNodeName(node);
       QString rids = node.firstChildElement("STATICVALUE").attributes().namedItem("v").nodeValue();
       bool ok = false;
       quint16 rid = rids.toUShort(&ok, 10);

       QDomNodeList serviceList = node.toElement().elementsByTagName("SERVICE");
       for (int j = 0; j < serviceList.length(); j++) {
           QDomNode serviceNode = serviceList.at(j);
           quint8 subFunction = 0;           
//           QString info = getNodeGrandson(serviceNode, "SHORTCUTNAME", "TUV");

           QString actionName = getNodeName(serviceNode);
           if (actionName == "Start") {
               subFunction = 0x01;
           } else {
               subFunction = 0xFF;
           }

           ServiceData data;
           data.serviceId = id;
           data.rawData.append(subFunction);
           data.rawData.append((rid >> 8) & 0xFF);
           data.rawData.append(rid & 0xFF);
           data.serviceName = baseName + " " + actionName;
           m_routine.append(data);
       }
   }
   printServiceInClass(m_routine);
}

void CddData::parseTesterPresent(QDomNode &node)
{
    quint8 id = 0x3E;
    quint8 subFunction = 0x00;
    QString baseName = getNodeName(node);
    QDomNodeList nodelist = node.toElement().elementsByTagName("SERVICE");
    for (int i = 0; i < nodelist.length(); i++) {
        QDomNode serviceNode = nodelist.at(i);
        QString subName = getNodeName(serviceNode);
        ServiceData service;
        service.serviceId = id;
        service.rawData.append(subFunction);
        service.serviceName = baseName + " " + subName;
        m_testerPresent.append(service);
    }
    printServiceInClass(m_testerPresent);
}

void CddData::parseEcuReset(QDomNode &node)
{
    // ID : 0X11
    // INFO: SHORTCUTNAME/TUV
    // STATICVALUE: V
    quint8 serviceId = 0x11;
    QDomNodeList instList = node.toElement().elementsByTagName("DIAGINST");
    for (int i = 0; i < instList.length(); i++) {
        QDomNode node = instList.at(i);
        QDomNodeList serviceList = node.toElement().elementsByTagName("SERVICE");
        quint8 subFunction = node.firstChildElement("STATICVALUE").attribute("v").toInt();
        QString baseName = getNodeName(node);
        for (int j = 0; j < serviceList.length(); j++) {
            QDomNode serviceNode = serviceList.at(j);
            QString subName = getNodeName(serviceNode);
            ServiceData service;
            service.serviceId = serviceId;
            service.serviceName = baseName + " " + subName;
            service.rawData.append(subFunction);
            m_ecuReset.append(service);
        }

    }
    printServiceInClass(m_ecuReset);
}

void CddData::load_services(QDomNode &ecu_node)
{
    // sessions
    QDomNode sessionNode;
    QDomNodeList diagClasses = ecu_node.toElement().elementsByTagName("DIAGCLASS");
    QDomNodeList diagInsts = ecu_node.toElement().elementsByTagName("DIAGINST");
    QList<QDomNode> nodelist;
    int j = 0;
    while (j < diagClasses.length()) {
        nodelist.append(diagClasses.at(j));
        j++;
    }

    j = 0;
    while (j < diagInsts.length()) {
        nodelist.append(diagInsts.at(j));
        j++;
    }

    for (int i = 0; i < nodelist.length(); i++) {
        QDomNode node = nodelist.at(i);
        QString diagClassName = getNodeName(node);
//        Debug("diag name:" << diagClassName);
        if (diagClassName == "Sessions") {
            parseSessionServices(node);
        } else if (diagClassName == "Identification") {
            parseIdentificationService(node);
        } else if (diagClassName == "Security Access") {
            parseSecurityAccessService(node);
        } else if (diagClassName == "Fault Memory") {
            Debug("parse fault memory");
            parseFaultMemory(node);
        } else if (diagClassName == "Communication Control") {
            parseCommunicationControl(node);
        } else if (diagClassName == "Routine") {
            parseRoutine(node);
        } else if (diagClassName == "Control DTC Setting") {
            parseControlDTCSetting(node);
        } else if (diagClassName == "Ecu Reset") {
            parseEcuReset(node);
        } else if (diagClassName == "Tester Present") {
            //not find 00 data
            parseTesterPresent(node);
        }
    }
}

void CddData::load_ecu_info(QDomNode &ecu_node)
{
    QDomNodeList ecuAttsList = ecu_node.toElement().elementsByTagName("ECUATTS");
    if (ecuAttsList.length() == 0) return;
    QDomNode ecuAttrNode = ecuAttsList.at(0);
    QDomNodeList enumdefs = ecuAttrNode.toElement().elementsByTagName("ENUMDEF");
    QDomNodeList undefs = ecuAttrNode.toElement().elementsByTagName("UNSDEF");

    QList<QDomNode> nodelist;

    int i = 0;
    while (i < enumdefs.length()) {
        nodelist.append(enumdefs.at(i));
        i++;
    }
    i = 0;
    while (i < undefs.length()) {
        nodelist.append(undefs.at(i));
        i++;
    }

    for (int i = 0; i < nodelist.length(); i++) {
        QDomNode node = nodelist.at(i);
        QString name = getNodeName(node);
        EcuInfoParseType type = EcuInfoParseTypeInvalid;
        eItem *item = nullptr;
        if (name == "Diagnostic CAN") {
            //DONOT what this is for
        }

        if (name == "Addressing Scheme") {
            type = EcuInfoParseType2;
            item = &m_ecuInfo.addrSchm;
        }

        if (name == "Baudrate") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.baudRate;
        }

        if (name == "Blocksize") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.blockSize;
        }

        if (name == "Bus Type") {
            type = EcuInfoParseType2;
            item = &m_ecuInfo.busType;
        }

        if (name == "CAN-ID Type") {
            type = EcuInfoParseType2;
            item = &m_ecuInfo.canIdType;
        }

        if (name == "CANFrameFillerByte") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.canFrameFillerByte;
        }

        if (name == "FillerByteHandling") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.fillerByteHanding;
        }

        if (name == "Functional Addressing Scheme") {
            type = EcuInfoParseType2;
            item = &m_ecuInfo.funAddrSchm;
        }

        if (name == "Functional CAN-ID Type") {
            type = EcuInfoParseType2;
            item = &m_ecuInfo.funCanIdType;
        }

        if (name == "Functional Request CAN-ID") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.funRequestCanId;
        }

        if (name == "Max Length of TP Message") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.maxLengthOfTpMsg;
        }

        if (name == "P2*Client") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.P2EXClient;
        }

        if (name == "P2*Server") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.P2EXServer;
        }

        if (name == "P2Client") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.P2Client;
        }

        if (name == "P2Server") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.P2Server;
        }

        if (name == "P3ClientFunc") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.P3ClientFunc;
        }

        if (name == "P3ClientPhys") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.P3ClientPhys;
        }

        if (name == "Request CAN-ID") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.requestCanID;
        }

        if (name == "Response CAN-ID") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.responseCanId;
        }

        if (name == "S3Client") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.s3Client;
        }

        if (name == "S3Server") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.s3Server;
        }

        if (name == "STmin") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.stmin;
        }
        if (name == "Time Br") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.timeBr;
        }
        if (name == "Time Cs") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.timeCs;
        }
        if (name == "Timeout Ar") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.timeoutAr;
        }

        if (name == "Timeout As") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.timeoutAs;
        }

        if (name == "Timeout Bs") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.timeoutBs;
        }

        if (name == "Timeout Cr") {
            type = EcuInfoParseType1;
            item = &m_ecuInfo.timeoutCr;
        }

        if (name == "Transport Protocol Type") {
            type = EcuInfoParseType2;
            item = &m_ecuInfo.transportType;
        }

        if (item != nullptr) {
            parseItemEucInfo(type, node, *item, name);
        }
        item = nullptr;
    }

    Q_ASSERT(m_ecuInfo.timeBr.value == "50");
}

void CddData::parseItemEucInfo(const EcuInfoParseType &type, QDomNode &node, eItem &item, const QString &itemName)
{
    if (node.isNull() || itemName.isEmpty()) return;

    item.name = itemName;
    QString nodeAttrValue = node.attributes().namedItem("v").nodeValue();
    if (type == EcuInfoParseType1) {
        item.value = nodeAttrValue;
    } else if (type == EcuInfoParseType2) {
        QDomNodeList nodelist = node.toElement().elementsByTagName("ETAG");

        for (int i = 0; i < nodelist.length(); i++) {
            QDomNode nod = nodelist.at(i);
            QString attrValue = nod.attributes().namedItem("v").nodeValue();
            if (attrValue == nodeAttrValue) {
                item.value = nod.firstChildElement("TUV").text();
                break;
            }
        }

    } else {
        Debug("not supprot parse type");
    }

    item.description = getNodeGrandson(node, "DESC", "TUV");
//    Debug("name :" + item.name + " value: " +item.value);
}

void CddData::parseItemEucInfoType1(QDomNode &node, eItem &item, const QString &itemName)
{
    item.name = itemName;
    item.value = node.attributes().namedItem("v").nodeValue();
    item.description = getNodeGrandson(node, "DESC", "TUV");
}

void CddData::load_dtc_map(QDomNode &ecu_node)
{
    QDomNodeList dataTypeList = ecu_node.toElement().elementsByTagName("DATATYPES");
    QDomNode dtNode = dataTypeList.at(0);
    QDomNodeList tbl = dtNode.toElement().elementsByTagName("TEXTTBL");
    QDomNode ftbNode;
    for (int i = 0; i < tbl.length(); i++) {
        QDomNode node = tbl.at(i);
        QString nodeName = getNodeName(node);
        if (nodeName == "FTB") {
            ftbNode = node;
            break;
        }
    }
    QDomNodeList txtMaplt = ftbNode.toElement().elementsByTagName("TEXTMAP");
    for (int i = 0; i < txtMaplt.length(); i++) {
        QDomNode node = txtMaplt.at(i);
        int s = node.attributes().namedItem("s").nodeValue().toInt();
        int e = node.attributes().namedItem("e").nodeValue().toInt();
        if (s == e) {
            QString dinfo = getNodeGrandson(node, "TEXT", "TUV");
            m_dtcInfoTbl.insert(s, dinfo);
        }
    }
}

void CddData::load_dtc_version2(QDomNode &ecu_node)
{

}

void CddData::load_dtc(QDomNode &ecu_node)
{
    // parse TEXTMAP
    /*
     * DATATYPES/TEXTTBL/QUAL(FTB)
     * TEXTMAP
     */
    // parse DTC
    load_dtc_map(ecu_node);

    QDomNode dtcNode = findNode(ecu_node, "RECORDDATAOBJ", "DTC");
    QDomNodeList recordlt = dtcNode.toElement().elementsByTagName("RECORD");
    for (int i = 0; i < recordlt.length(); i++) {
        QDomNode node = recordlt.at(i);
        DTCInfo dInfo;        
        int id = node.attributes().namedItem("v").nodeValue().toInt();
        QString errorText = getNodeText(node);
        dInfo.setRawId(id);
        dInfo.errorText = errorText;
        bool ok = false;
        dInfo.failureTypeText = m_dtcInfoTbl.value(dInfo.subId.toInt(&ok, 16));
        m_dtcList.append(dInfo);
    }
}

void CddData::load_routine_id(QDomNode &ecu_node)
{
    QDomNodeList varNodelist = ecu_node.toElement().elementsByTagName("VAR");
    if (varNodelist.length() == 0) return;
    QDomNode varNode = varNodelist.at(0);
    QDomNodeList lt = varNode.toElement().elementsByTagName("DIAGCLASS");
    QDomNode routineNode;
    for (int i = 0; i < lt.length(); i++) {
        QDomNode node = lt.at(i);
        QString nodeName = getNodeName(node);
        if (nodeName == "Routine") {
            routineNode = node;
            break;
        }
    }
    Q_ASSERT(!routineNode.isNull());
    if (routineNode.isNull()) return;

    QDomNodeList instNodes = routineNode.toElement().elementsByTagName("DIAGINST");
    for (int i = 0; i < instNodes.length(); i++) {
        QDomNode node = instNodes.at(i);

        RoutineId rid;

         // load dtc name
        QString mainName = getNodeName(node);

        // parse dtc id
        QString id = parseNodeId(node);

        rid.id = id;
        rid.name = mainName;

        // parse dtc service 1 or more
        QDomNodeList serviceList = node.toElement().elementsByTagName("SERVICE");
        for (int j = 0; j < serviceList.length(); j++) {
            QDomNode node = serviceList.at(j);
            QString serviceName = getNodeName(node);
            QString shortcutName = mainName + " " + serviceName;
            rid.services.append({id, serviceName, shortcutName});
        }
        m_routineIds.append(rid);
    }
}

QString CddData::parseNodeId(QDomNode &node)
{
    QString id;
    QDomNodeList staticObjt = node.toElement().elementsByTagName("STATICVALUE");
    if (staticObjt.length() >= 1) {
        QDomNode node = staticObjt.at(0);
        id = node.attributes().namedItem("v").nodeValue();
    }
    return id;
}

QString CddData::parseNodeName(QDomNode &ecu_node)
{
    QString name;
    name = ecu_node.firstChildElement("NAME").firstChildElement("TUV").text();
    return name;
}

QString CddData::getNodeName(QDomNode &node)
{
    QDomElement nameElemnt = node.firstChildElement("NAME");
    if (nameElemnt.isNull()) {
        return QString();
    }
    QDomElement tuvElement = nameElemnt.firstChildElement("TUV");
    if (tuvElement.isNull()) {
        return QString();
    }
    return tuvElement.text();
}

QString CddData::getNodeText(QDomNode &node)
{
    QDomElement nameElemnt = node.firstChildElement("TEXT");
    if (nameElemnt.isNull()) {
        return QString();
    }
    QDomElement tuvElement = nameElemnt.firstChildElement("TUV");
    if (tuvElement.isNull()) {
        return QString();
    }
    return tuvElement.text();
}

void CddData::load_did(QDomNode &ecu_node)
{
    QDomNodeList varNodelist = ecu_node.toElement().elementsByTagName("VAR");
    if (varNodelist.length() == 0) return;
    QDomNode varNode = varNodelist.at(0);

    // get Identification Node
    QDomNodeList lt = varNode.toElement().elementsByTagName("DIAGCLASS");    
    QDomNode didNode;
    for (int i = 0; i < lt.length(); i++) {
        QDomNode node = lt.at(i);
        QString nodeName = getNodeName(node);
        if (nodeName == "Identification") {
            didNode = lt.at(i);
            break;
        }
    }
    Q_ASSERT(!didNode.isNull());
    if (didNode.isNull()) return;

    QDomNodeList instList = didNode.toElement().elementsByTagName("DIAGINST");
    Debug("identifier size:" << instList.length());

    for (int i = 0; i < instList.length(); i++) {
        QDomNode instNode = instList.at(i);
        DID did = _load_did_element(instNode);
        if (!did.didName.isEmpty()){
            m_dids.append(did);
        }
    }
//    for(int i = 0; i < m_dids.size(); i++) {
//        Debug(i << " " << m_dids.at(i).name);
//    }
}

Data CddData::_load_data_element(const QDomNode &node, int offset)
{
    Data d;
    d.name.clear();
    DataType datatype = m_dataTypes[node.attributes().namedItem("dtref").nodeValue()];

    d.name = getNodeGrandson(node, "NAME", "TUV");
    d.start = offset;
    d.length = datatype.bit_length;
    d.byte_order = "little_endian";
    d.scale = datatype.factor;
    d.offset = datatype.offset;
    d.minimum = datatype.minimum;
    d.maximum = datatype.maxmum;
    d.unit = datatype.unit;
    d.choices = datatype.choices;
    return d;
}

DID CddData::_load_did_element(QDomNode &node)
{
    DID did;
    QVector<Data> datas;
    int offset = 0;
    QDomNodeList simpNodeList = node.toElement().elementsByTagName("SIMPLECOMPCONT");

    for (int i = 0; i < simpNodeList.length(); i++) {
        QDomNodeList dataObjs = simpNodeList.at(i).toElement().elementsByTagName("DATAOBJ");

        for (int j = 0; j < dataObjs.length(); j++) {
            QDomNode node = dataObjs.at(j);
            Data data = _load_data_element(node, offset);
//            Debug(data.name);
            if (!data.name.isEmpty()) {
                datas.push_back(data);
                offset += data.length;
            }
        }
    }

    int didValue = node.toElement().elementsByTagName("STATICVALUE").at(0).attributes().namedItem("v").nodeValue().toInt();

    QString didName = getNodeName(node);
    int length = (offset + 7) / 8;
    did.id = didValue;
    did.didName = didName;
    did.length = length;
    did.datas = std::move(datas);
    return did;
}

void CddData::load_data_types(QDomNode &ecu_node)
{
   /*
    * 1. ecu_node is ecu doc the root
    * 2. parse data type
    * 3. parse did
    *
    */
    // 2. parse data type

    QStringList attr{"IDENT", "LINCOMP", "TEXTTBL", "COMPTBL", "FORMULADT", "MUXDT"};
    QDomNodeList dataList = ecu_node.toElement().elementsByTagName("DATATYPES");
    Q_ASSERT(dataList.length() == 1);
    QDomNode dataTypeNode = dataList.at(0);
    for (auto item : attr) {
        QDomNodeList nodeList = dataTypeNode.toElement().elementsByTagName(item);
        QHash<QString, DataType> tbl = parseDataTypeNode(nodeList);
        m_dataTypes = m_dataTypes.unite(tbl);
    }
    for (auto iter = m_dataTypes.begin(); iter != m_dataTypes.end(); iter++) {
//        Debug("key:" << iter.key() << " name:" << iter.value().name);
    }
}

QHash<QString, DataType> CddData::parseDataTypeNode(const QDomNodeList &identList)
{
    QHash<QString, DataType> result;
    // NAME AND ID
    for (int i = 0; i < identList.length(); i++) {
        DataType dt;

        QDomNode idNode = identList.at(i);
        dt.name = getNodeGrandson(idNode, "NAME", "TUV");
        dt.id = idNode.attributes().namedItem("id").nodeValue();

        // ctypevalue
        QDomNode ctypeValue = idNode.namedItem("CVALUETYPE");
        QDomNamedNodeMap map = ctypeValue.attributes();

        dt.bit_length = map.namedItem("bl").nodeValue().toInt();
        dt.encoding = map.namedItem("enc").nodeValue();
        dt.minimum = map.namedItem("minsz").nodeValue().toInt();
        dt.maxmum = map.namedItem("maxsz").nodeValue().toInt();

        if (map.namedItem("bo").nodeValue() == "21") {
            dt.byte_order = "little_endian";
        } else {
            dt.byte_order = "big_endian";
        }

        QDomNode ptypeValueNode = idNode.namedItem("PVALUETYPE");

        if (!ptypeValueNode.namedItem("UNIT").isNull()) {
            dt.unit = ptypeValueNode.namedItem("UNIT").toElement().text();
        }

        dt.choices = load_choies(idNode);

        // COMP
        QDomNodeList sl = idNode.toElement().elementsByTagName("COMP");
        if (sl.length() != 0) {
            QDomNode node = sl.at(0);
            dt.factor = node.attributes().namedItem("f").nodeValue().toDouble();
            dt.offset = node.attributes().namedItem("o").nodeValue().toDouble();
        }

        result.insert(dt.id, dt);
    }
    return result;
}

QHash<int, QString> CddData::load_choies(const QDomNode &node)
{
    QHash<int, QString> table;
    QDomNodeList list = node.toElement().elementsByTagName("TEXTMAP");
    for (int i = 0; i < list.length(); i++) {
        QDomNode node = list.at(i);
        int start = node.attributes().namedItem("s").nodeValue().toInt();
        int end = node.attributes().namedItem("e").nodeValue().toInt();
        if (start == end) {
            table[start] = node.namedItem("TEXT").toElement().elementsByTagName("TUV").at(0).toElement().text();
        }
    }

    return table;
}

QDomNode CddData::findNode(const QDomNode &root, const QString &tagName, const QString &tagText)
{
    QDomNodeList list = root.toElement().elementsByTagName(tagName);
    for (int i = 0; i < list.length(); i++) {
        QDomNode node = list.at(i);
        QString nodeName = getNodeName(node);
        if (nodeName == tagText) {
            return node;
        }
    }
    return QDomNode();
}

QList<ServiceData> CddData::getTesterPresent() const
{
    return m_testerPresent;
}

bool CddData::getCddIsLoaded() const
{
    return m_cddIsLoaded;
}

QList<ServiceData> CddData::getFaultMemory() const
{
    return m_faultMemory;
}

QList<ServiceData> CddData::getEcuReset() const
{
    return m_ecuReset;
}

QList<ServiceData> CddData::getCommunicationControl() const
{
    return m_communicationControl;
}

QList<ServiceData> CddData::getRoutine() const
{
    return m_routine;
}

QList<ServiceData> CddData::getControlDTCSetting() const
{
    return m_controlDTCSetting;
}

QList<ServiceData> CddData::getSecurityAccess() const
{
    return m_securityAccess;
}

QList<ServiceData> CddData::getIdentification() const
{
    return m_identification;
}

QList<ServiceData> CddData::getSession() const
{
    return m_session;
}

ECU_info CddData::getEcuInfo() const
{
    return m_ecuInfo;
}

QHash<QString, QString> CddData::getAttrsTbl() const
{
    return m_attrsTbl;
}

QList<DTCInfo> CddData::getDtcList() const
{
    return m_dtcList;
}

QHash<int, QString> CddData::getNegResCodeTbl() const
{
    return m_negResCodeTbl;
}

QHash<int, QString> CddData::getDtcInfoTbl() const
{
    return m_dtcInfoTbl;
}

QVector<RoutineId> CddData::getRoutineIds() const
{
    return m_routineIds;
}

QVector<DID> CddData::getDids() const
{
    return m_dids;
}

QHash<QString, DataType> CddData::getDataTypes() const
{
    return m_dataTypes;
}

QDomNodeList CddData::findNodes(const QDomNode &root, const QString &parentTag, const QString &childTag)
{
    QDomNodeList list = root.toElement().elementsByTagName(parentTag);

    QDomNode parentNode = list.at(0);
    QDomNodeList list2 = parentNode.toElement().elementsByTagName(childTag);
    return list2;
}

QDomNode CddData::findNodebyCompositeName(QDomNode &root, QString &parentName, QString &childName)
{
    QDomNodeList list;

}

void printElement(QDomNode node)
{
    if (node.isNull()) return;
    while (!node.isNull()) {
        QDomElement e = node.toElement();
        if (!e.isNull()) {
            if (e.tagName() == "DIAGCLASS") {
                QDomNodeList list = e.childNodes();
                for (int i = 0; i < list.size(); i++) {
                    QDomNode n = list.at(i);
                    qDebug() << "i:" << i << " " << n.toElement().tagName();
                }
//                if (n.toElement().tagName() == "QUAL" && n.toElement().text() == "Identification") {
//                    qDebug() << n.toElement().tagName() << " " << n.toElement().text();
//                }

            }
        }
        printElement(node.firstChild());
        node = node.nextSibling();

    }
}

void ListElements(QDomElement root, QString tagname, QString attribute)
{
    QDomNodeList items = root.elementsByTagName(tagname);
    qDebug() << "total items:" << items.count();
}
