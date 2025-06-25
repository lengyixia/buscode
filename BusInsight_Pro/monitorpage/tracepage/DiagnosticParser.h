#pragma once
#include "wizbus_types.h"
#include <QObject>
#include <QMap>

struct DiagnosticData
{
    QByteArray m_rawData;
    PROTOCOL m_protocol{PROTOCOL::BusOTHER};
    QString m_parseResult;
};

class DiagnosticParser : public QObject
{
    Q_OBJECT
public:
    explicit DiagnosticParser(QObject *parent = nullptr);
    bool parse(DiagnosticData &data);

private:
    bool parseCanProtocol(DiagnosticData &data);
    bool parseUds(DiagnosticData &data);

    static const QMap<QString,QString> m_mapping;

signals:

};

