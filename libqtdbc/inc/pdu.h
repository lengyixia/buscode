#ifndef PDU_H
#define PDU_H

#include "platform.h"
#include "vector_dbc_export.h"

#include "SignalDbc.h"
#include <memory>
namespace Vector {
namespace DBC {
/**
 * Node (BU)
 */
class Message;
using WPMsg=std::weak_ptr<Message>;
class VECTOR_DBC_EXPORT Pdu
{
public:
    Pdu();

    /** Name */
    QString name;
    QString portName;
    QString triggeringName;
    WPMsg parentMsg;
    QMap<QString,PSignal> m_signals;
    QStringList sigGroupNames;
    /** Comment (CM) */

    bool addSignal(QString triName,PSignal sig);
    void setName(QString str){name=str;}
    void setPortName(QString str){portName=str;}
    Signal* findSigByName(QString name);
    /** Attribute Values (BA) */
};
using PPdu=std::shared_ptr<Pdu>;
using WPPdu=std::weak_ptr<Pdu>;
}
}


#endif // PDU_H
