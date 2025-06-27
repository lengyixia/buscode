#pragma once
#include "wizbus_types.h"
#include <QObject>
#include <QMap>
#include <QHash>

struct DiagnosticData
{
    QByteArray m_rawData;
    PROTOCOL m_protocol{PROTOCOL::BusOTHER};
    QString m_parseResult;
    QString m_frameType;
    bool m_isRequst{false};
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
    static bool parseUds(DiagnosticData &data);

    static const QMap<QString,QPair<bool,QString>> m_mapping;
    //static const QHash<QString,QPair<bool,QString>> m_serviceMappin;

//    static const QHash<QString, QPair<bool, QPair<QString,QHash<QString, QString>>>> m_serviceMapping;

//    static const QHash<QString, QString> m_10SubfunctionMapping;
//    static const QHash<QString, QString> m_11SubfunctionMapping;
//    static const QHash<QString, QString> m_27SubfunctionMapping;
//    static const QHash<QString, QString> m_28SubfunctionMapping;
//    static const QHash<QString, QString> m_3ESubfunctionMapping;
//    static const QHash<QString, QString> m_83SubfunctionMapping;
//    static const QHash<QString, QString> m_84SubfunctionMapping;
//    static const QHash<QString, QString> m_85SubfunctionMapping;
//    static const QHash<QString, QString> m_86SubfunctionMapping;
//    static const QHash<QString, QString> m_87SubfunctionMapping;
//    static const QHash<QString, QString> m_19SubfunctionMapping;
//    static const QHash<QString, QString> m_2FSubfunctionMapping;
//    static const QHash<QString, QString> m_2ASubfunctionMapping;
//    static const QHash<QString, QString> m_2CSubfunctionMapping;
//    static const QHash<QString, QString> m_31SubfunctionMapping;
//    static const QHash<QString, QString> m_34SubfunctionMapping;
//    static const QHash<QString, QString> m_35SubfunctionMapping;
//    static const QHash<QString, QString> m_36SubfunctionMapping;
//    static const QHash<QString, QString> m_37SubfunctionMapping;
//    static const QHash<QString, QString> m_38SubfunctionMapping;
//    static const QHash<QString, QString> m_A0SubfunctionMapping;
//    static const QHash<QString, QString> m_A2SubfunctionMapping;
//    static const QHash<QString, QString> m_A5SubfunctionMapping;
//    static const QHash<QString, QString> m_A9SubfunctionMapping;
//    static const QHash<QString, QString> m_AASubfunctionMapping;
signals:

};

