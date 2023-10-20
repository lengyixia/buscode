#ifndef XDBELEMENTS_H
#define XDBELEMENTS_H
/// @date: 2023.08.30 change by name
/// @brief:
#include "xcommdefine.h"
#include "libqtdbc/inc/DBC.h"
#include "libqtfibex/inc/FibexFile.h"
#include "libqtldf/inc/LdfFile.h"

class XDbFile
{
public:
    XDbFile();
    XDbFile(const Vector::DBC::File *pDbElement);
    XDbFile(const ASAM::FIBEX::File *pDbElement);

    bool isDbAttached() const
    {
        return (m_pDbElement != nullptr)?true:false;
    }

    const Vector::DBC::File *getDbcFilePtr() const
    {
        return static_cast<const Vector::DBC::File *>(m_pDbElement);
    }

    const ASAM::FIBEX::File *getFibexFilePtr() const
    {
        return static_cast<const ASAM::FIBEX::File *>(m_pDbElement);
    }

    //QString name() const;

private:
    const void *m_pDbElement;
    int m_dbType;
};

class XDbNetwork
{
public:
    XDbNetwork();
    XDbNetwork(const Vector::DBC::Network *pDbElement);
    XDbNetwork(const ASAM::FIBEX::Fibex *pDbElement);

    bool isDbAttached() const
    {
        return (m_pDbElement != nullptr)?true:false;
    }

    const Vector::DBC::Network *getDbcNetworkPtr() const
    {
        return static_cast<const Vector::DBC::Network *>(m_pDbElement);
    }

    const ASAM::FIBEX::Fibex *getFibexNetworkPtr() const
    {
        return static_cast<const ASAM::FIBEX::Fibex *>(m_pDbElement);
    }

    //QString name() const;

private:
    const void *m_pDbElement;
    int m_dbType;
};

// A wrapper for all db type signals
class XDbSignal
{
public:
    XDbSignal();
    XDbSignal(const Vector::DBC::Signal *pDbElement);
    XDbSignal(const ASAM::FIBEX::FBSignal *pDbElement);
    XDbSignal(const ASAM::LDF::LdfSignal *pDbElement);

    bool isDbAttached() const
    {
        return (m_pDbElement != nullptr)?true:false;
    }

    const Vector::DBC::Signal *getDbcSignalPtr() const
    {
        return static_cast<const Vector::DBC::Signal *>(m_pDbElement);
    }

    const ASAM::FIBEX::FBSignal *getFibexSignalPtr() const
    {
        return static_cast<const ASAM::FIBEX::FBSignal *>(m_pDbElement);
    }

    const ASAM::LDF::LdfSignal *getLdfSignalPtr() const
    {
        return static_cast<const ASAM::LDF::LdfSignal *>(m_pDbElement);
    }

    QString name() const;

private:
    const void *m_pDbElement;
    int m_dbType;
};

class XDbMessage
{
public:
    XDbMessage();
    XDbMessage(const Vector::DBC::Message *pDbElement);
    XDbMessage(const ASAM::FIBEX::FBFrame *pDbElement);
    XDbMessage(const ASAM::LDF::LdfFrame *pDbElement);

    bool isDbAttached() const
    {
        return (m_pDbElement != nullptr)?true:false;
    }

    const Vector::DBC::Message *getDbcMessagePtr() const
    {
        return static_cast<const Vector::DBC::Message *>(m_pDbElement);
    }

    const ASAM::FIBEX::FBFrame *getFibexMessagePtr() const
    {
        return static_cast<const ASAM::FIBEX::FBFrame *>(m_pDbElement);
    }

    const ASAM::LDF::LdfFrame *getLdfMessagePtr() const
    {
        return static_cast<const ASAM::LDF::LdfFrame *>(m_pDbElement);
    }

    QString name() const;

private:
    const void *m_pDbElement;
    int m_dbType;
};

class XDbElements
{
public:
    XDbElements();
};

#endif // XDBELEMENTS_H
