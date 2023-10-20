#include "isotpsetting.h"
#include "xcommdefine.h"

#include <QDebug>

ISOTPSetting::ISOTPSetting(IProject *p, QObject *parent)
    : QObject(parent),
      pro(p),
      m_currentChannel(0)
{

}

void ISOTPSetting::configureISOTPSetting()
{
    //parese the isotp and send the cmd
    configureTransmitData(m_currentChannel);
    configureReceiveData(m_currentChannel);
}

void ISOTPSetting::configureReceiveData(int chn)
{
    receiveMessageConfiguration(chn);
    flowControlMessageConfiguration(chn);
}

void ISOTPSetting::configureTransmitData(int chn)
{
    if (chn > 1 || chn < 0) {
        return;
    }
    //CAN 1: C4 06 XX YY ID1 ID2 [ID3 ID4]opt [XD]opt
    //CAN 2: CC 06 XX YY ID1 ID2 [ID3 ID4]opt [XD]opt
    QByteArray raw;
    quint8 header = (chn == 0) ? 0xC4 : 0xCC;
    quint8 id = 0x06;
    quint8 XX = 0;
    quint8 YY = 0;
    raw.append(header);
    raw.append(id);
    if (TxPadWith00) {
        XX |= 0x01;
    } else {
        XX &= ~0x01;
    }
    if (TxOverridSTmin) {
        XX |= (0x01 << 1);
        YY = TxStminValue;
    } else {
        XX &= ~(0x01 << 1);
        YY = 0;
    }
    if (TxIncludeExtendedID) {
        XX |= 0x01 << 2;
    } else {
        XX &= ~(0x01 << 2);
    }
    if (TxDisISOTPFrameOnly) {
        XX |= (0x01 << 3);
    } else {
        XX &= ~(0x01 << 3);
    }
    raw.append(XX);
    raw.append(YY);

    //ID1 ID2 [ID3 ID4]opt [XD]opt
    quint8 ID1 = 0;
    quint8 ID2 = 0;
    if (!(bool)IS_EXTENDED(TxRevFlowCtrlCanId)){
        //11bits id
        ID2 = TxRevFlowCtrlCanId & 0xFF;
        ID1 = (TxRevFlowCtrlCanId >> 8) & 0xFF;
        raw.append(ID1);
        raw.append(ID2);
    } else {
        //29bits id
        char ID3 = 0;
        char ID4 = 0;
        ID4 = TxRevFlowCtrlCanId & 0xFF;
        ID3 = (TxRevFlowCtrlCanId >> 8) & 0xFF;
        ID2 = (TxRevFlowCtrlCanId >> 16) & 0xFF;
        ID1 = (TxRevFlowCtrlCanId >> 24) & 0xFF;
        SET_BIT(ID1, 7);
        raw.append(ID1);
        raw.append(ID2);
        raw.append(ID3);
        raw.append(ID4);
    }

    if (TxIncludeExtendedID) {
        //include extend id
        quint8 XD = TxRevFlowCtrlExtendedID;
        raw.append(XD);
    }

#ifndef F_NO_DEBUG
    qDebug() << "isotp transmit data: " << raw.toHex(' ').constData();
#endif

//    pro->sendMsgRaw(raw);
}

void ISOTPSetting::receiveMessageConfiguration(int chn)
{
    if (chn > 1 || chn < 0) {
        return;
    }

    //CAN 1: C4 07 XX ID1 ID2 [ID3 ID4]opt [XD]opt ID1m ID2m [ID3m ID4m]opt [XDm]opt
    //CAN 2: CC 07 XX ID1 ID2 [ID3 ID4]opt [XD]opt ID1m ID2m [ID3m ID4m]opt [XDm]opt
    QByteArray raw;
    char header = (chn == 0) ? 0xC4 : 0xCC;
    char id = 0x07;
    raw.append(header);
    raw.append(id);
    char XX = 0;
    char XD = 0;
    if (RxRevDisOnlyISOTPFrame) {
        XX |= 0x01;
    } else {
        XX &= ~0x01;
    }
    if (RxRevExtendedIDIncluded) {
        XX |= (0x01 << 2);
        XD = RxRevExtendedID;
    } else {
        XX &= ~(0x01 << 2);
    }
    raw.append(XX);

    char ID1 = 0;
    char ID2 = 0;
    if (!(bool)IS_EXTENDED(RxRevID)) {
        //11bits
        ID2 = RxRevID & 0xff;
        ID1 = (RxRevID >> 8) & 0xff;
        raw.append(ID1);
        raw.append(ID2);

    } else {
        //29bits
        char ID3 = 0;
        char ID4 = 0;
        ID4 = RxRevID & 0xff;
        ID3 = (RxRevID >> 8) & 0xff;
        ID2 = (RxRevID >> 16) & 0xff;
        ID1 = (RxRevID >> 24) & 0xff;
        SET_BIT(ID1, 7);
        raw.append(ID1);
        raw.append(ID2);
        raw.append(ID3);
        raw.append(ID4);
    }
    if (RxRevExtendedIDIncluded) {
        raw.append(XD);
    }

    //#mask
    char ID1m = 0;
    char ID2m = 0;
    if (!(bool)IS_EXTENDED(RxRevIDMask)) {
        //11bits
        ID2m = RxRevIDMask & 0xff;
        ID1m = (RxRevIDMask >> 8) & 0xff;
        raw.append(ID1m);
        raw.append(ID2m);
    } else {
        //29bits
        char ID3m = 0;
        char ID4m = 0;
        ID4m = RxRevIDMask & 0xff;
        ID3m = (RxRevIDMask >> 8) & 0xff;
        ID2m = (RxRevIDMask >> 16) & 0xff;
        ID1m = (RxRevIDMask >> 24) & 0xff;
        raw.append(ID1m);
        raw.append(ID2m);
        raw.append(ID3m);
        raw.append(ID4m);
    }
    if (RxRevExtendedIDMaskIncluded) {
        char XDm = RxRevExtendedIDMask;
        raw.append(XDm);
    }

#ifndef F_NO_DEBUG
    qDebug() << "isotp received data: " << raw.toHex(' ').constData();
#endif

//    pro->sendMsgRaw(raw);
}

void ISOTPSetting::flowControlMessageConfiguration(int chn)
{
    if (chn > 1 || chn < 0) {
        return;
    }
    //CAN 1: XX YY ZZ ID1 ID2 [ID3 ID4] [XD]opt
    //CAN 2: XX YY ZZ ID1 ID2 [ID3 ID4] [XD]opt
    QByteArray raw;
    char header = (chn == 0) ? 0xC4 : 0xCC;
    char id = 0x08;
    raw.append(header);
    raw.append(id);

    char XX = 0;
    if (RxFlwCtrlPadWith00) {
        XX |= 0x01;
    }
    if (RxFlwCtrlFlowStatus) {
        XX |= (0x01 << 2);
    } else {
        XX &= ~(0x01 << 2);
    }
    raw.append(XX);

    char YY = RxFlwCtrlBlockSize;
    char ZZ = RxFlwCtrlSTmin;
    raw.append(YY);
    raw.append(ZZ);

    //#ID
    char ID1 = 0;
    char ID2 = 0;
    if (!(bool)IS_EXTENDED(RxFlwCtrlCanId)) {
        //11bits
        ID2 = RxFlwCtrlCanId & 0xff;
        ID1 = (RxFlwCtrlCanId >> 8) & 0xff;
        raw.append(ID1);
        raw.append(ID2);
    } else {
        //29bits
        char ID3 = 0;
        char ID4 = 0;
        ID4 = RxFlwCtrlCanId & 0xff;
        ID3 = (RxFlwCtrlCanId >> 8) & 0xff;
        ID2 = (RxFlwCtrlCanId >> 16) & 0xff;
        ID1 = (RxFlwCtrlCanId >> 24) & 0xff;
        SET_BIT(ID1, 7);
        raw.append(ID1);
        raw.append(ID2);
        raw.append(ID3);
        raw.append(ID4);
    }
    if (RxFlwCtrlExtendedIdIncluded) {
        char XD = RxFlwCtrlExtendedId;
        raw.append(XD);
    }
#ifndef F_NO_DEBUG
    qDebug() << "isotp flwCtrl data: " << raw.toHex(' ').constData();
#endif
//    pro->sendMsgRaw(raw);
}

void ISOTPSetting::getISOTPSettings()
{
    qDebug() << "ISOTPSetting::getISOTPSettings: send cmd to get isotp setting";
}

void ISOTPSetting::writeToDevice()
{
    configureISOTPSetting();
}
