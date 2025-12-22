#pragma once
#include "Debus_Types.h"
#include <QObject>
#include <QMap>
#include <QHash>

struct DiagnosticData
{
    QByteArray m_rawData;
    DeBusDevice::BUSPROTOCOL m_protocol{DeBusDevice::BUSPROTOCOL::BusOTHER};
    quint32 m_frameId{0};//docan target logic address
    QString m_service;
    QString m_subfunction;
    QString m_frameType;
    bool m_isRequst{false};
    QByteArray m_otherData;
    QByteArray m_doipLogicSourceAddress;//only for doip
    QByteArray m_doipLogicTargetAddress;//only for doip
    QString m_protocolVersion;//only for doip
    QByteArray m_nad;//only for dolin
    bool m_isPositiveAck{false};//m_isRequst=true时该字段无意义
    void print();

};

class DiagnosticParser : public QObject
{
    Q_OBJECT
public:
    explicit DiagnosticParser(QObject *parent = nullptr);
    static bool parse(DiagnosticData &data);

private:
    static bool parseCanProtocol(DiagnosticData &data);
    static bool parseLinProtocol(DiagnosticData &data);
    static bool parseIpProtocol(DiagnosticData &data);
    static bool parseUds(DiagnosticData &data);
    static const QMap<QString,QPair<bool,QString>> m_mapping;
    static const QList<quint8> m_noSubfunctionServiceList;
    static const QList<quint8> m_noSubfunctionResponseList;
signals:

};

