#include "xdbelements.h"

/// @date: 2023.08.30 change by name
/// @brief:

XDbElements::XDbElements()
{

}

XDbSignal::XDbSignal()
    : m_pDbElement(nullptr)
    , m_dbType(DB_TYPE_DBC)
{

}

XDbSignal::XDbSignal(const Vector::DBC::Signal *pDbElement)
    : m_pDbElement(pDbElement)
    , m_dbType(DB_TYPE_DBC)
{

}

XDbSignal::XDbSignal(const ASAM::LDF::LdfSignal *pDbElement)
    : m_pDbElement(pDbElement)
    , m_dbType(DB_TYPE_LIN)
{

}

XDbSignal::XDbSignal(const ASAM::FIBEX::FBSignal *pDbElement)
    : m_pDbElement(pDbElement)
    , m_dbType(DB_TYPE_FIBEX)
{

}

QString XDbSignal::name() const
{
    QString name;
    switch (m_dbType) {
        case DB_TYPE_DBC:
            name = getDbcSignalPtr()->name;
            break;
        case DB_TYPE_FIBEX:
            name = getFibexSignalPtr()->name();
            break;
        case DB_TYPE_LIN:
            name = getLdfSignalPtr()->name();
            break;
        default:
            break;
    }

    return name;
}

XDbMessage::XDbMessage()
    : m_pDbElement(nullptr)
    , m_dbType(DB_TYPE_DBC)
{

}

XDbMessage::XDbMessage(const Vector::DBC::Message *pDbElement)
    : m_pDbElement(pDbElement)
    , m_dbType(DB_TYPE_DBC)
{

}

XDbMessage::XDbMessage(const ASAM::LDF::LdfFrame *pDbElement)
    : m_pDbElement(pDbElement)
    , m_dbType(DB_TYPE_LIN)
{

}

XDbMessage::XDbMessage(const ASAM::FIBEX::FBFrame *pDbElement)
    : m_pDbElement(pDbElement)
    , m_dbType(DB_TYPE_FIBEX)
{

}

QString XDbMessage::name() const
{
    QString name;

    switch (m_dbType) {
        case DB_TYPE_DBC:
            name = getDbcMessagePtr()->name;
            break;
        case BUS_FLEXRAY1:
            name = getFibexMessagePtr()->name();
            break;
        default:
            break;
    }

    return name;
}

XDbFile::XDbFile(const Vector::DBC::File *pDbElement)
    : m_pDbElement(pDbElement)
    , m_dbType(DB_TYPE_DBC)
{

}

XDbFile::XDbFile(const ASAM::FIBEX::File *pDbElement)
    : m_pDbElement(pDbElement)
    , m_dbType(DB_TYPE_FIBEX)
{

}

XDbNetwork::XDbNetwork(const Vector::DBC::Network *pDbElement)
    : m_pDbElement(pDbElement)
    , m_dbType(DB_TYPE_DBC)
{

}

XDbNetwork::XDbNetwork(const ASAM::FIBEX::Fibex *pDbElement)
    : m_pDbElement(pDbElement)
    , m_dbType(DB_TYPE_FIBEX)
{

}
