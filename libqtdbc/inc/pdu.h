#ifndef PDU_H
#define PDU_H

#include "platform.h"
#include "vector_dbc_export.h"

#include "SignalDbc.h"

namespace Vector {
namespace DBC {
/**
 * Node (BU)
 */
class Message;
class Signal;
class VECTOR_DBC_EXPORT Pdu
{
public:
    Pdu();

    /** Name */
    QString name;
    QString portName;
    QString triggeringName;
    Message *parentMsg;
    QMap<QString,Signal> m_signals;
    QStringList sigGroupNames;
    /** Comment (CM) */

    bool addSignal(QString triName,Signal &sig);
    void setName(QString str){name=str;}
    void setPortName(QString str){portName=str;}
    Signal* findSigByName(QString name);
    /** Attribute Values (BA) */

};

}
}


#endif // PDU_H
