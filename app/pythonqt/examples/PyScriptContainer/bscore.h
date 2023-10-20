#ifndef BSCORE_H
#define BSCORE_H

#include "netframe.h"

#include <QObject>
#include <QList>
#include <QDebug>
#include <QTimer>

class BsMessage
{
public:
    QByteArray m_data;
};
Q_DECLARE_METATYPE(BsMessage)

// add a wrapper that allows to access the BsMessage from PythonQt
class BsMessageWrapper : public QObject
{
    Q_OBJECT

public Q_SLOTS:
    // add a constructor
    BsMessage *new_BsMessage() { return new BsMessage(); }

    // add access methods
    QByteArray data(BsMessage *o) { return o->m_data; }
    void setData(BsMessage* o, const QByteArray& data) { o->m_data = data; }
};

class BsCore : public QObject
{
    Q_OBJECT

public:
    enum eventType
    {
        eTimer,
        eMessage,
        eKey,
        eStart
    };
    BsCore(QObject *parent = nullptr);
    bool getRegisterFuc(eventType type, QVariant para, QString &fucName);

public slots:
    void log(const QString &msg);
    void registerFuc(int type, const QString &fucName, const QString &para);
    QString newTimer(const QString &name);
    bool setTimer(const QString &name, int msecs);

    bool byteArrayPy2Cpp(QByteArray data)
    {
        qDebug() << data.toHex(' ').constData();
        m_byteArrayData = data;
        return true;
    }
    QByteArray byteArrayCpp2Py()
    {
        return m_byteArrayData;
    }

    QList<QVariant> listCpp2Py()
    {
        QList<QVariant> l;
        l.append(0x01);
        l.append(0x00);
        l.append(0x02);
        l.append(0x00);
        return l;
    }

    QList<BsMessage> customTypeListCpp2Py()
    {
        QList<BsMessage> l;
        {
            BsMessage m;
            m.m_data = QByteArrayLiteral("\x11\x22");
            l.append(m);
        }
        {
            BsMessage m;
            m.m_data = QByteArrayLiteral("\x33\x44");
            l.append(m);
        }
        return l;
    }

    QVariantList customTypeVariantListCpp2Py()
    {
        QVariantList l;
        {
            BsMessage m;
            m.m_data = QByteArrayLiteral("\x11\x22");
            auto arg = QVariant::fromValue(m);
            l.append(arg);
        }
        {
            BsMessage m;
            m.m_data = QByteArrayLiteral("\x33\x44");
            auto arg = QVariant::fromValue(m);
            l.append(arg);
        }
        return l;
    }

signals:
    void frameReceived(QVariant);
    void rawSend(const QByteArray &ba);
    void pyTimeout(const QString &timerName);

private:
    QByteArray m_byteArrayData{QByteArrayLiteral("\x11\x22\x00\x44\x55\x00")};
    QHash<eventType, QHash<QString, QString>> m_registerFucs;
    QHash<QString, QTimer*> m_timerMap;

};

#endif // BSCORE_H
