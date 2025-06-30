#pragma once
#include "wizbus_types.h"
#include <QObject>
#include <QMap>
#include <QHash>

struct DiagnosticData
{
    QByteArray m_rawData;
    PROTOCOL m_protocol{PROTOCOL::BusOTHER};
    QString m_service;
    QString m_subfunction;
    QString m_frameType;
    bool m_isRequst{false};
    QByteArray m_otherData;

    QString m_protocolVersion;//only for doip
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
signals:

};

