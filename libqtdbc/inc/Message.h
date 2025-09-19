#pragma once

#include "platform.h"
#include "vector_dbc_export.h"

#include "Attribute.h"
#include "SignalDbc.h"
#include "SignalGroup.h"
#include "pdu.h"
#include <memory>

namespace Vector {
namespace DBC {
/**
 * Message (BO)
 */

class VECTOR_DBC_EXPORT Message
{
public:
    Message();

    /** Identifier (with bit 31 set this is extended CAN frame) */
    unsigned int id;

    /** Name */
    QString name;

    /** Extended Id or not. In dbc, bit 31 set means it's a extended CAN frame */
    bool isExtended;

    /** Size */
    unsigned int frameSize;

    /** Transmitter (empty string if the number of send nodes is zero or more than one) */
    QString transmitter;

    /** Signals (SG) */
    QMap<QString, PSignal> m_signals;
    QMap<QString, PPdu> m_pdus;

    /** Message Transmitters (BO_TX_BU) */
    QStringList transmitters;

    /** Signal Groups (SIG_GROUP) */
    QMap<QString, SignalGroup> signalGroups;

    /** Comment (CM) */
    QString comment;

    /** Attribute Values (BA) */
    QMap<QString, Attribute> attributeValues;

    Signal *multiplexorSignal;

    Signal *findSignalByName(QString name) const;
    bool addSignal(PSignal sig);
    bool addPdu(PPdu pdu);
  //  void setPduByTriname(QString triName,Pdu &pdu);

    /// @date: 2025.09.19 change by mahg
    /// @brief:AUTOSAR ARxml 能解析出来是否是CAN FD和brs
    bool isCanfd=false;
    bool useBrs=false;
};
using PMessage=std::shared_ptr<Message>;
}
}
