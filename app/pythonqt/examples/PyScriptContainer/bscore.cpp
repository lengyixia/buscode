#include "bscore.h"

#include <QDebug>

BsCore::BsCore(QObject *parent)
    : QObject(parent)
{
    qRegisterMetaType<BsMessage>("BsMessage");
    qRegisterMetaType<QList<BsMessage>>("QList<BsMessage>");
}

void BsCore::log(const QString &msg)
{
    qDebug() << msg;
}

void BsCore::registerFuc(int type, const QString &fucName, const QString &para)
{
    switch (type) {
        case 0:
        {
            m_registerFucs[eTimer][para] = fucName;
            connect(m_timerMap[para], &QTimer::timeout, [&] () {
                emit pyTimeout(para);
            });
            break;
        }
        case 3:
            m_registerFucs[eStart]["default"] = fucName;
            break;
        default:
            break;
    }
}

bool BsCore::getRegisterFuc(eventType type, QVariant para, QString &fucName)
{
    if (!m_registerFucs.contains(type)) {
        return false;
    }

    if (!m_registerFucs[type].contains(para.toString())) {
        return false;
    }

    fucName = m_registerFucs[type][para.toString()];
    return true;
}

QString BsCore::newTimer(const QString &name)
{
    m_timerMap[name] = new QTimer(this);
    m_timerMap[name]->setSingleShot(true);
    return name;
}

bool BsCore::setTimer(const QString &name, int msecs)
{
    if (!m_timerMap.contains(name)) {
        return false;
    }

    m_timerMap[name]->start(msecs);
    return true;
}
