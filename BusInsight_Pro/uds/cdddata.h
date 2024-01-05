#ifndef CDDDATA_H
#define CDDDATA_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QObject>
#include <QFile>
#include <QDomNode>
#include <QMap>
#include <QHash>
#include <QVector>
#include <QDebug>

//struct ServiceObject {
//    QString serviceData;
//    QString shotcutName;
//};

struct Data {
    QString name;
    int start;
    int length;
    QString byte_order;
    double scale;
    double offset;
    int minimum;
    int maximum;
    QString unit;
    QHash<int, QString> choices;
};

struct DID {
    int id;
    QString didName;
    int length;
    QVector<Data> datas;
};

struct DataType {
    QString name;
    QString id;
    int bit_length;
    QString encoding;
    int minimum;
    int maxmum;
    QHash<int, QString> choices;
    QString byte_order;
    QString unit;
    double factor;
    double offset;
};

struct Service {
    QString id;
    QString name;
    QString shortcutName;
};
struct RoutineId {
    QString id;
    QString name;
    QList<Service> services;
};

typedef struct ECU_InfoItem {
    QString name;
    QString category;
    QString value;
    QString attrValue;
    QString description;
} eItem;

enum EcuInfoParseType {
    EcuInfoParseType1,
    EcuInfoParseType2,
    EcuInfoParseTypeInvalid
};

struct ECU_info {
    eItem addrSchm;
    eItem baudRate;
    eItem blockSize;
    eItem busType;
    eItem canIdType;
    eItem canFrameFillerByte;
    eItem fillerByteHanding;
    eItem funAddrSchm;
    eItem funCanIdType;
    eItem funRequestCanId;
    eItem maxLengthOfTpMsg;
    eItem P2Client;
    eItem P2Server;
    eItem P2EXClient;
    eItem P2EXServer;
    eItem P3ClientFunc;
    eItem P3ClientPhys;
    eItem requestCanID;
    eItem responseCanId;
    eItem s3Client;
    eItem s3Server;
    eItem stmin;
    eItem timeBr;
    eItem timeCs;
    eItem timeoutAr;
    eItem timeoutAs;
    eItem timeoutBs;
    eItem timeoutCr;
    eItem transportType;
};

class DTCInfo {
public :
    void setRawId(int _rawId)
    {
        rawid = _rawId;
        subId = QString::number(_rawId & 0xff, 16);
        quint8 head = rawid >> 16;
        if ((head >= 0x40) && (head < 0xc0)) {
            mainId = "C" + QString::number(head - 0x40, 16) + QString::number((rawid >> 8) & 0xff, 16);
        } else if (head >= 0xc0) {
            mainId = "U" + QString::number(head - 0xC0, 16) + QString::number((rawid >> 8) & 0xff, 16);
        }
        qDebug() << "rawId: " << rawid << " " << QString::number(rawid, 16);
        qDebug() << "subId: " << subId;
        qDebug() << "mainId: " << mainId;
    }
    int rawid;
    QString mainId;
    QString subId;
    QString addInfo;
    QString failureTypeText;
    QString errorText;
};

class  ServiceData {
public:
      ServiceData(quint8 id, QByteArray data, QString serviceName, quint32 reqId = 0,
                  quint32 respId = 0, bool able = true, bool phyReq = true, bool supPosRes = false)
        :serviceId(id),
         rawData(data),
         serviceName(serviceName),
         requestId(reqId),
         responseId(respId),
         enable(able),
         phyRequest(phyReq),
         suppressPositiveResponse(supPosRes){}
      ServiceData() {}
public:
    quint8 serviceId;
    QByteArray rawData;
    QString serviceName;
    quint32 requestId = 0;
    quint32 responseId = 0;
    bool enable = true;
    bool phyRequest = true;
    bool suppressPositiveResponse = false;
};


class CddData : public QObject
{
    Q_OBJECT
public:
    static CddData *instance();

public:
    void parseCddFile(const QString& cddfileName);
    void clearAllService();

    QHash<QString, DataType> getDataTypes() const;

    QVector<DID> getDids() const;

    QVector<RoutineId> getRoutineIds() const;

    QHash<int, QString> getDtcInfoTbl() const;

    QHash<int, QString> getNegResCodeTbl() const;

    QList<DTCInfo> getDtcList() const;

    QHash<QString, QString> getAttrsTbl() const;

    ECU_info getEcuInfo() const;

    QList<ServiceData> getSession() const;

    QList<ServiceData> getIdentification() const;

    QList<ServiceData> getSecurityAccess() const;

    QList<ServiceData> getControlDTCSetting() const;

    QList<ServiceData> getRoutine() const;

    QList<ServiceData> getCommunicationControl() const;

    QList<ServiceData> getEcuReset() const;

    QList<ServiceData> getFaultMemory() const;

    QList<ServiceData> getTesterPresent() const;

    bool getCddIsLoaded() const;
signals:
    void sigCddIsLoaded(bool state);

private:
    bool m_cddIsLoaded = false;
    QString m_cddFileName;
    explicit CddData(QObject *parent = nullptr);
    static QScopedPointer<CddData> self;

    void load_negative_codes(QDomNode &ecu_node);
    void load_data_types(QDomNode &node);
    void load_did(QDomNode &ecu_node);
    void load_routine_id(QDomNode &ecu_node);
    void load_dtc(QDomNode &ecu_node);
    void load_dtc_version2(QDomNode &ecu_node);
    void load_dtc_map(QDomNode &ecu_node);
    void load_ecu_info(QDomNode &ecu_node);
    DID _load_did_element(QDomNode &node);
    Data _load_data_element(const QDomNode &node, int offset);
    void load_attrs(QDomNode &ecu_node);
    void load_services(QDomNode &ecu_node);

    void parseSessionServices(QDomNode &sessionNode);
    void parseIdentificationService(QDomNode &node);
    void parseSecurityAccessService(QDomNode &node);
    void parseFaultMemory(QDomNode &node);
    void parseCommunicationControl(QDomNode &ecu_node);
    void parseRoutine(QDomNode &ecu_node);
    void parseControlDTCSetting(QDomNode &ecu_node);
    void parseEcuReset(QDomNode &node);
    void parseTesterPresent(QDomNode &node);

    void printServiceInClass(const QList<ServiceData> &sl);


    QString parseNodeName(QDomNode &ecu_node);
    QString parseNodeId(QDomNode &ecu_node);


    void parseItemEucInfoType1(QDomNode &node, eItem &item, const QString &itemName);
    void parseItemEucInfoType2(QDomNode &node, eItem &item, const QString &itemName);
    void parseItemEucInfo(const EcuInfoParseType &type, QDomNode &node, eItem &item, const QString &itemName);

    QString getNodeGrandsonByAttr(QDomNode &ecu_node, const QString &son, const QString &attr = "");


    QString getNodeGrandson(const QDomNode &ecu_node, const QString &father, const QString &son);
    QString getNodeName(QDomNode &node);
    QString getNodeText(QDomNode &node);

    QHash<QString, DataType> parseDataTypeNode(const QDomNodeList &identList);
    QHash<int, QString> load_choies(const QDomNode &node);
    QDomNode findNodebyCompositeName(QDomNode &root, QString &parentName, QString &childName);
    QDomNodeList findNodes(const QDomNode &root, const QString &parentTag, const QString &childTag);
    QDomNode findNode(const QDomNode &root,  const QString &tagName, const QString &tagText);


    QHash<QString, DataType> m_dataTypes;
    QVector<DID> m_dids;
    QVector<RoutineId> m_routineIds;
    QHash<int, QString> m_dtcInfoTbl;
    QHash<int, QString> m_negResCodeTbl;
    QList<DTCInfo> m_dtcList;
    QHash<QString, QString> m_attrsTbl;
    ECU_info m_ecuInfo;

    QList<ServiceData> m_session;
    QList<ServiceData> m_identification;
    QList<ServiceData> m_securityAccess;
    QList<ServiceData> m_controlDTCSetting;
    QList<ServiceData> m_routine;
    QList<ServiceData> m_communicationControl;
    QList<ServiceData> m_ecuReset;
    QList<ServiceData> m_faultMemory;
    QList<ServiceData> m_testerPresent;

};

#endif // CDDDATA_H
