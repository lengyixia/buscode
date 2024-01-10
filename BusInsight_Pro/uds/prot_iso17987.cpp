#include "prot_iso17987.h"
#include "xcommdefine.h"
#include "xcmdframe.h"
//#include "log.h"
//#include "appglobals.h"
#include "wizbus_docan.h"
#include <QDebug>


//QByteArray ISOTPAdu::buildIdArray(quint32 id, bool isExtended)
//{
//    QByteArray ba;
//    quint8 c = 0;

//    if (isExtended || IS_EXTENDED(id)) {
//        c |= (id >> 24)&0xFF;
//        SET_BIT(c, 7);
//        ba.append(c);
//        ba.append((id >> 16) & 0xFF);
//        ba.append((id >> 8) & 0xFF);
//        ba.append((id) & 0xFF);
//    } else {
//        c |= (id >> 8)&0xFF;
//        ba.append(c);
//        ba.append(id & 0xFF);
//    }

//    return ba;
//}

//QByteArray ISOTPAdu::buildDataAdu(quint32 id, const QByteArray &pdu, int bus)
//{
//    QByteArray adu;
//    quint8 cmd;

//    if (pdu.isEmpty())
//        return QByteArray();

//    if (bus == 0) {
//        cmd = ISOTPAdu::eCmdCAN1;
//    } else {
//        cmd = ISOTPAdu::eCmdCAN2;
//    }

//    adu.append(cmd);
//    adu.append(buildIdArray(id));
//    if (m_settings.isTxExtIdIncluded) {
//        adu.append(m_settings.txExtId);
//    }
//    adu.append(pdu);

//    return adu;
//}

////QByteArray ISOTPAdu::buildCmdTxOptAdu(quint32 rxFCId, quint8 xx,
////                                      quint8 yy, quint8 xd, int bus)
////{
////    QByteArray adu;
////    quint8 cmd;

////    if (bus == 0) {
////        cmd = ISOTPAdu::eCmdCAN1;
////    } else {
////        cmd = ISOTPAdu::eCmdCAN2;
////    }
////    adu.append(cmd|0x04);
////    adu.append(eConfTxOptRxFCId);
////    adu.append(xx);
////    adu.append(yy);
////    adu.append(buildIdArray(rxFCId));
////    if (IS_BIT_SET(xx, 2)) {
////        adu.append(xd);
////    }

////    return adu;
////}

////QByteArray ISOTPAdu::buildCmdRxOptAdu(quint32 rxId, quint32 rxIdMask,
////                                      quint8 xx, quint8 xd, quint8 xdMask, int bus)
////{
////    QByteArray adu;
////    quint8 cmd;

////    if (bus == 0) {
////        cmd = ISOTPAdu::eCmdCAN1;
////    } else {
////        cmd = ISOTPAdu::eCmdCAN2;
////    }
////    adu.append(cmd|0x04);
////    adu.append(eConfRxOptRxId);
////    adu.append(xx);
////    adu.append(buildIdArray(rxId));
////    if (IS_BIT_SET(xx, 2)) {
////        adu.append(xd);
////    }
////    adu.append(buildIdArray(rxIdMask, IS_EXTENDED(rxId)));
////    if (IS_BIT_SET(xx, 2)) {
////        adu.append(xdMask);
////    }

////    return adu;
////}

////QByteArray ISOTPAdu::buildCmdFCOptAdu(quint32 txFCId, quint8 xx,
////                                      quint8 yy, quint8 zz, quint8 xd, int bus)
////{
////    QByteArray adu;
////    quint8 cmd;

////    if (bus == 0) {
////        cmd = ISOTPAdu::eCmdCAN1;
////    } else {
////        cmd = ISOTPAdu::eCmdCAN2;
////    }
////    adu.append(cmd|0x04);
////    adu.append(eConfFCOptTxFCId);
////    adu.append(xx);
////    adu.append(yy);
////    adu.append(zz);
////    adu.append(buildIdArray(txFCId));
////    if (IS_BIT_SET(xx, 2)) {
////        adu.append(xd);
////    }

////    return adu;
////}

// This construct function should only be used for isotp response
//ISOTPAdu::ISOTPAdu(const QByteArray &adu, const ISO15765Settings &s)
//    : m_isValid(false)
//    , m_data(adu)
//    , m_rawData(adu)
//    , m_settings(s)
//{
//    int i = 0;

//    if (adu.isEmpty()) {
//#ifndef F_NO_DEBUG
//        qWarning() << "NULL content Adu input";
//#endif
//        return;
//    }

//    quint8 header = adu.at(i++);

//    m_isTxFrame = IS_BIT_SET(header, 1);
//    bool isCommand = IS_BIT_SET(header, 2);
//    bool isTimeStampInc = IS_BIT_SET(header, 0);

//    header &= PROTOCOL_ID_MASK;
//    if (header == ISOTPAdu::eCmdCAN1) {
//        m_bus = 0;
//    } else if (header == ISOTPAdu::eCmdCAN2) {
//        m_bus = 1;
//    } else {
//        return;
//    }

//    m_type = isCommand?eCommand:eData;
//    if (m_type == eCommand) {
//        if (((quint8)adu.at(i++) != 0xEE)||(adu.size() < 3))
//            return;

//        m_errCode = (ErrorCode)adu.at(i);
//        m_data = m_data.mid(i, 1);

//    } else {
//        quint8 c = adu.at(i++);
//        bool isExtendedFrame = (c & 0x80) >> 7;
//        if ((isExtendedFrame && (adu.size() < 5))||
//            (!isExtendedFrame && (adu.size() < 3))) {
//            return;
//        }

//        if (!isExtendedFrame) {
//            m_id = (c & 0xFF) << 8;
//            m_id |= (adu.at(i++) & 0xFF) ;
//        }
//        else {
//            m_id = (c & 0x7F) << 24;
//            m_id |= (adu.at(i++) & 0xFF) << 16;
//            m_id |= (adu.at(i++) & 0xFF) << 8;
//            m_id |= (adu.at(i++) & 0xFF);
//        }

//        int datalen = adu.size() - i; /* command */
//        datalen = datalen - 1; /* complete code */
//        datalen = datalen - (isTimeStampInc?2:0); /* timestamp */
//        // remove extid if exist
//        if (m_settings.isRxExtIdIncluded) {
//            datalen--;
//            i++;
//        }
//        m_data = m_data.mid(i, datalen);
//    }

//    m_isValid = true;
//}

//// This construct function should only be used for isotp reqeust
//ISOTPAdu::ISOTPAdu(FunctionCode code,
//                   quint32 id,
//                   const QByteArray &pdu,
//                   const ISO15765Settings &s,
//                   int bus)
//    : m_bus(bus)
//    , m_isValid(false)
//    , m_code(code)
//    , m_id(id)
//    , m_data(pdu)
//    , m_settings(s)
//{
//    if (m_code != eDataSend)
//        return;

//    m_rawData = buildDataAdu(id, pdu, bus);
//    if (m_rawData.isEmpty())
//        return;
//    m_isValid = true;
//}

//static QByteArray buildCmdTxOptAdu(const ISO15765Settings &s, int bus)
//{
//    QByteArray adu;
//    quint8 cmd;
//    quint8 xx = 0, yy = 0;

//    cmd = (bus == 0) ? ISOTPAdu::eCmdCAN1 : ISOTPAdu::eCmdCAN2;
//    adu.append(cmd|0x04);
//    adu.append(ISOTPAdu::eConfTxOptRxFCId);
//    if (s.isTxFramePadding) {
//        xx |= ISO15765Settings::TX_BITMASK_PADDING;
//    }

//    if (s.isOverwriteRxFcStMin) {
//        xx |= ISO15765Settings::TX_BITMASK_STMIN;
//        yy = s.stMinValue;
//    }

//    if (s.isTxExtIdIncluded) {
//        xx |= ISO15765Settings::TX_BITMASK_XD;
//    }

//    if (s.isTxOnlyIsotpMsgDisplayed) {
//        xx |= ISO15765Settings::TX_BITMASK_DISPLAY;
//    }

//    adu.append(xx);
//    adu.append(yy);
//    adu.append(ISOTPAdu::buildIdArray(s.rxFcId));
//    if (s.isRxFcExtIdIncluded) {
//        adu.append(s.rxFcExtId);
//    }

//    return adu;
//}

//static QByteArray buildCmdRxOptAdu(const ISO15765Settings &s, int bus)
//{
//    QByteArray adu;
//    quint8 cmd;
//    quint8 xx = 0;

//    cmd = (bus == 0) ? ISOTPAdu::eCmdCAN1 : ISOTPAdu::eCmdCAN2;
//    adu.append(cmd|0x04);
//    adu.append(ISOTPAdu::eConfRxOptRxId);
//    if (s.isRxOnlyIsotpMsgDisplayed) {
//        xx |= ISO15765Settings::RX_BITMASK_DISPLAY;
//    }
//    if (s.isRxExtIdIncluded) {
//        xx |= ISO15765Settings::RX_BITMASK_XD;
//    }
//    adu.append(xx);
//    adu.append(ISOTPAdu::buildIdArray(s.rxId));
//    if (s.isRxExtIdIncluded) {
//        adu.append(s.rxExtId);
//    }
//    adu.append(ISOTPAdu::buildIdArray(s.rxIdMask, IS_EXTENDED(s.rxId)));
//    if (s.isRxExtIdIncluded) {
//        adu.append(s.rxExtIdMask);
//    }

//    return adu;
//}

//static QByteArray buildCmdFCOptAdu(const ISO15765Settings &s, int bus)
//{
//    QByteArray adu;
//    quint8 cmd;
//    quint8 xx = 0, yy = s.txFcBlockSize, zz = s.txFcStMin;

//    cmd = (bus == 0) ? ISOTPAdu::eCmdCAN1 : ISOTPAdu::eCmdCAN2;
//    adu.append(cmd|0x04);
//    adu.append(ISOTPAdu::eConfFCOptTxFCId);
//    if (s.isTxFcPadding) {
//        xx |= ISO15765Settings::FC_BITMASK_PADDING;
//    }
//    if (s.txFcFsValue) {
//        xx |= ISO15765Settings::FC_BITMASK_FS;
//    }

//    adu.append(xx);
//    adu.append(yy);
//    adu.append(zz);
//    adu.append(ISOTPAdu::buildIdArray(s.txFcId));
//    if (s.isTxFcExtIdIncluded) {
//        adu.append(s.txFcExtId);
//    }

//    return adu;
//}

//static QByteArray buildCmdPaddingValueAdu(const ISO15765Settings &s, int subCmd, int bus)
//{
//    QByteArray adu;
//    quint8 cmd;
//    char zero = 0;

//    cmd = (bus == BUS_CAN1) ? ISOTPAdu::eCmdCAN1 : ISOTPAdu::eCmdCAN2;
//    adu.append(cmd|0x04);
//    adu.append(ISOTPAdu::eConfPaddingValueId);
//    adu.append(subCmd);

//    switch (subCmd) {
//        case ISOTPAdu::eTxDataPadding:
//            adu.append(s.txFramingPaddingValue);
//            adu.append(zero);
//            break;
//        case ISOTPAdu::eTxFcPadding:
//            adu.append(zero);
//            adu.append(s.txFcPaddingValue);
//            break;
//        case ISOTPAdu::eTxBoth:
//            adu.append(s.txFramingPaddingValue);
//            adu.append(s.txFcPaddingValue);
//            break;
//    }

//    return adu;
//}

DoLIN::DoLIN(IProject *p, int bus, QObject *parent)
   : UDSTPLayerBase(p, bus, parent)
{
    connect(m_pro, &IProject::halIsotpResponse, this, &DoLIN::handleResponse);
}

void DoLIN::initilaize()
{
    quint8 isotp = (m_bus == 0) ? 0xc0 : 0xc8;

//    QSet<quint8> ss = AppGlobals::instance().ssBusProtocol();

//    if (m_ssBusProtocol != ss) {
//        if (!ss.contains(isotp)) {

//            QSet<quint8> protocol;
//            protocol.insert(isotp);

//            QByteArray adu = XCmdFrame::buildCfgCmdEnableProtocol(ss, protocol);
//            m_pro->sendMsgRaw(adu);
//        }

//        m_ssBusProtocol = ss;
//    }
}

void DoLIN::initProtocols(bool isConnected)
{
    if (isConnected) {
        initilaize();
    }
}

quint32 DoLIN::getRxId() const
{
//    return m_settings.rxId;
}

void DoLIN::sendRawData(const QByteArray &ba)
{
//    m_pro->sendMsgRaw(ba);
}

//void DoLIN::setSettings(const ISO15765Settings &s, bool isAlwaysSetting)
//{
//    initilaize();
//    if (isAlwaysSetting || (s != m_settings)) {
//        m_settings = s;
//        applySettings();
//    }
//}

//const ISO15765Settings &DoLIN::settings() const
//{
//    return m_settings;
//}

void DoLIN::applySettings()
{
//    QByteArray adu;
//    adu = buildCmdTxOptAdu(m_settings, m_bus);
//    m_pro->sendMsgRaw(adu);
//    adu = buildCmdRxOptAdu(m_settings, m_bus);
//    m_pro->sendMsgRaw(adu);
//    adu = buildCmdFCOptAdu(m_settings, m_bus);
//    m_pro->sendMsgRaw(adu);
//    adu = buildCmdPaddingValueAdu(m_settings, ISOTPAdu::eTxDataPadding, m_bus);
//    m_pro->sendMsgRaw(adu);
//    adu = buildCmdPaddingValueAdu(m_settings, ISOTPAdu::eTxFcPadding, m_bus);
//    m_pro->sendMsgRaw(adu);

    return;
}

void DoLIN::send(quint32 id, const QByteArray &data)
{
//    ISOTPAdu isotpAdu(ISOTPAdu::eDataSend, id, data, m_settings, m_bus);
//    const QByteArray &adu = isotpAdu.adu();
//    qWarning() << "ISO15765::send" << adu.toHex(' ').constData();
//    m_pro->sendMsgRaw(adu);

}

void DoLIN::handleResponse(const QByteArray &raw)
{
//    qWarning() << "ISO15765::handleResponse" << raw.toHex(' ').constData();

//    ISOTPAdu adu(raw, m_settings);

//    qWarning() << tr("adu rx(%1), bus(%2, %3), id(0x%4, 0x%5)").\
//                    arg(adu.isReceived()).\
//                    arg(adu.bus()).arg(m_bus).\
//                    arg(adu.id(), 8, 16, QChar('0')).arg(m_settings.rxId, 8, 16, QChar('0'));

//    if (!adu.isValid()
//            || ((adu.type() == ISOTPAdu::eData)
//                && (!adu.isReceived()
//                    || (adu.bus() != m_bus)
//                    || (adu.id() != m_settings.rxId)))) {
//        return;
//    }

//    NetworkNotification_t notify;
//    notify.id = adu.id();

//    if (adu.type() == ISOTPAdu::eCommand) {
//        notify.NotificationType = CONFIRM;
//        notify.N_Resut = (adu.errCode() == ISOTPAdu::eSuccessfulTransmission) ? N_OK : N_ERROR;
//    } else {
//        notify.NotificationType = INDICATION;
//        notify.N_Resut = N_OK;
//    }

//    notify.MessageData = adu.pdu();

//    emit indication(notify);
}

//bool DoLIN::equals(const ISO15765Settings &s) const
//{
//    return rxFcId                               == s.rxFcId
//            && isTxExtIdIncluded                == s.isTxExtIdIncluded
//            && txExtId                          == s.txExtId
//            && isRxFcExtIdIncluded              == s.isRxFcExtIdIncluded
//            && rxFcExtId                        == s.rxFcExtId
//            && isTxFramePadding                 == s.isTxFramePadding
//            && txFramingPaddingValue            == s.txFramingPaddingValue
//            && isOverwriteRxFcStMin             == s.isOverwriteRxFcStMin
//            && stMinValue                       == s.stMinValue
//            && isTxOnlyIsotpMsgDisplayed        == s.isTxOnlyIsotpMsgDisplayed
//            && rxId                             == s.rxId
//            && rxIdMask                         == s.rxIdMask
//            && rxExtId                          == s.rxExtId
//            && rxExtIdMask                      == s.rxExtIdMask
//            && isRxExtIdIncluded                == s.isRxExtIdIncluded
//            && isRxOnlyIsotpMsgDisplayed        == s.isRxOnlyIsotpMsgDisplayed
//            && txFcId                           == s.txFcId
//            && isTxFcExtIdIncluded              == s.isTxFcExtIdIncluded
//            && txFcExtId                        == s.txFcExtId
//            && isTxFcPadding                    == s.isTxFcPadding
//            && txFcPaddingValue                 == s.txFcPaddingValue
//            && txFcFsValue                      == s.txFcFsValue
//            && txFcBlockSize                    == s.txFcBlockSize
//            && txFcStMin                        == s.txFcStMin;

//}
