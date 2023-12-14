#include "comutils.h"
#include "ecuresource.h"

#include <math.h>
#include <QDebug>

XNL_BEGIN_NAMESPACE

static void Com_Internal_WriteSignalDataToPdu(
        const uint8 *SignalDataPtr,
        Com_SignalType signalType,
        uint8 *comIPduDataPtr,
        Com_BitPositionType bitPosition,
        uint16 bitSize,
        ComEndianess_type endian,
        boolean *dataChanged)
{
    uint32 sigVal = 0;
    switch(signalType) {
        case COM_SIGNAL_TYPE_BOOLEAN:
        case COM_SIGNAL_TYPE_UINT8:
        case COM_SIGNAL_TYPE_SINT8:
            sigVal = *((uint8*)SignalDataPtr);
            break;
        case COM_SIGNAL_TYPE_UINT16:
        case COM_SIGNAL_TYPE_SINT16:
            sigVal = *((uint16*)SignalDataPtr);
            break;
        case COM_SIGNAL_TYPE_UINT32:
        case COM_SIGNAL_TYPE_SINT32:
            sigVal = *((uint32*)SignalDataPtr);
            break;
        default:
            break;
    }
    uint32 mask = 0xFFFFFFFFu >> (32 - bitSize); // calculate mask for SigVal
    sigVal &= mask; // mask sigVal;
    if(endian == COM_BIG_ENDIAN) {
        uint32 lsbIndex = ((bitPosition ^ 0x7) + bitSize - 1) ^ 7; // calculate lsb bit index. This could be moved to generator
        uint8 *pduDataPtr = (comIPduDataPtr + lsbIndex / 8 - 3); // calculate big endian ptr to data
        uint32 pduData = 0;
        for(uint32 i = 0; i < 4; i++) {
            pduData = (pduData << 8) | pduDataPtr[i];
        }
        uint8 bitShift = lsbIndex % 8;
        uint32 sigLo = sigVal << bitShift;
        uint32 maskLo = ~(mask  << bitShift);
        uint32 newPduData = (pduData & maskLo) | sigLo;
        if(NULL != dataChanged) {
            *dataChanged = (newPduData != pduData);
        }
        for(int i = 3; i >= 0; i--) {
            pduDataPtr[i] = (uint8)newPduData;
            newPduData >>= 8;
        }
        sint8 maxBitsWritten = 32 - bitShift;
        if(maxBitsWritten < bitSize) {
            pduDataPtr--;
            pduData = *pduDataPtr;
            uint32 maskHi = ~(mask  >> maxBitsWritten);
            uint32 sigHi = sigVal >> maxBitsWritten;
            newPduData = (pduData & maskHi) | sigHi;
            if(NULL != dataChanged) {
                *dataChanged |= (newPduData != pduData) ? true : *dataChanged;
            }
            *pduDataPtr = newPduData;
        }
    } else if (endian == COM_LITTLE_ENDIAN) {
        uint32 lsbIndex = bitPosition; // calculate lsb bit index.
        uint8 *pduDataPtr = (comIPduDataPtr + lsbIndex / 8); // calculate big endian ptr to data
        uint32 pduData = 0;
        for(sint32 i = 3; i >= 0; i--) {
            pduData = (pduData << 8) | pduDataPtr[i];
        }
        uint8 bitShift = lsbIndex % 8;
        uint32 sigLo = sigVal << bitShift;
        uint32 maskLo = ~(mask  << bitShift);
        uint32 newPduData = (pduData & maskLo) | sigLo;
        if(NULL != dataChanged) {
            *dataChanged = (newPduData != pduData);
        }
        for(uint32 i = 0; i < 4; i++) {
            pduDataPtr[i] = (uint8)newPduData;
            newPduData >>= 8;
        }
        sint8 maxBitsWritten = 32 - bitShift;
        if(maxBitsWritten < bitSize) {
            pduDataPtr += 4;
            pduData = *pduDataPtr;
            uint32 maskHi = ~(mask >> maxBitsWritten);
            uint32 sigHi = sigVal >> maxBitsWritten;
            newPduData = (pduData & maskHi) | sigHi;
            if(NULL != dataChanged) {
                *dataChanged = (newPduData != pduData) ? true : *dataChanged;
            }
            *pduDataPtr = newPduData;
        }
    }
}

static void Com_WriteSignalDataToPduBuffer(
            const uint16 signalId,
            const boolean isGroupSignal,
            const void *signalData,
            void *pduBuffer) {

    Com_SignalType signalType;
    Com_BitPositionType bitPosition;
    uint8 bitSize;
    ComEndianess_type endian;

    if (!isGroupSignal) {
        const ComSignal_type * Signal =  GET_Signal(signalId);
        signalType = Signal->ComSignalType;
        bitPosition = Signal->ComBitPosition;
        bitSize = Signal->ComBitSize;
        endian = Signal->ComSignalEndianess;
    } else {
        const ComGroupSignal_type *GroupSignal = GET_GroupSignal(signalId);
        signalType = GroupSignal->ComSignalType;
        bitPosition = GroupSignal->ComBitPosition;
        bitSize = GroupSignal->ComBitSize;
        endian = GroupSignal->ComSignalEndianess;
    }

    Com_Internal_WriteSignalDataToPdu(reinterpret_cast<const uint8 *>(signalData), signalType,
                                      reinterpret_cast<uint8 *>(pduBuffer), bitPosition, bitSize, endian, nullptr);
}

static void Com_Internal_ReadSignalDataFromPdu (
        const quint8 *comIPduDataPtr,
        Com_BitPositionType bitPosition,
        uint16 bitSize,
        ComEndianess_type endian,
        Com_SignalType signalType,
        uint8 *SignalData)
{

    // Unaligned data and/or endianness conversion
    quint32 pduData = 0;

    if(endian == COM_BIG_ENDIAN) {
        quint32 lsbIndex = ((bitPosition ^ 0x7) + bitSize - 1) ^ 7; // calculate lsb bit index. This could be moved to generator
        const quint8 *pduDataPtr = comIPduDataPtr + lsbIndex / 8 - 3; // calculate big endian ptr to data
        quint8 bitShift = lsbIndex % 8;
        for(quint32 i = 0; i < 4; i++) {
            pduData = (pduData << 8) | pduDataPtr[i];
        }
        pduData >>= bitShift;
        if(32 - bitShift < bitSize) {
            pduData |= pduDataPtr[-1] << (32 - bitShift);
        }
    } else if (endian == COM_LITTLE_ENDIAN) {
        quint32 lsbIndex = bitPosition;
        const quint8 *pduDataPtr = comIPduDataPtr + (bitPosition/8);
        quint8 bitShift = lsbIndex % 8;
        for(qint32 i = 3; i >= 0; i--) {
            pduData = (pduData << 8) | pduDataPtr[i];
        }
        pduData >>= bitShift;
        if(32 - bitShift < bitSize) {
            pduData |= pduDataPtr[4] << (32 - bitShift);
        }
    }

    quint32 mask = 0xFFFFFFFFu >> (32 - bitSize); // calculate mask for SigVal
    pduData &= mask; // clear bit out of range
    quint32 signmask = ~(mask >> 1);

    switch(signalType) {
        case COM_SIGNAL_TYPE_SINT8:
            if(pduData & signmask) {
                pduData |= signmask; // add sign bits
            }
            // no break, sign extended data can be written as uint
        case COM_SIGNAL_TYPE_BOOLEAN:
        case COM_SIGNAL_TYPE_UINT8:
            *reinterpret_cast<quint8 *>(SignalData) = static_cast<quint8>(pduData);
            break;
        case COM_SIGNAL_TYPE_SINT16:
            if(pduData & signmask) {
                pduData |= signmask; // add sign bits
            }
            // no break, sign extended data can be written as uint
        case COM_SIGNAL_TYPE_UINT16:
            *reinterpret_cast<quint16 *>(SignalData) = static_cast<quint16>(pduData);
            break;
        case COM_SIGNAL_TYPE_SINT32:
            if(pduData & signmask) {
                pduData |= signmask; // add sign bits
            }
            // no break, sign extended data can be written as uint
        case COM_SIGNAL_TYPE_UINT32:
            *reinterpret_cast<quint32 *>(SignalData) = static_cast<quint32>(pduData);
            break;
        default:
            break;
    }

    return;
}

ComUtils::ComUtils()
{

}

void ComUtils::Com_WriteRteSignal(const quint16 rteSignalId,
                                  double value,
                                  void *pduBuffer,
                                  bool isUpdate)
{
    auto rteSignalMap = GET_RteComSignalMap(rteSignalId);
    auto signalBase = RTE_GET_Signal(rteSignalId);
    quint32 v = static_cast<quint32>(llround((value - signalBase->ComSignalOffset)/signalBase->ComSignalFactor));

    Com_WriteSignalDataToPduBuffer(rteSignalMap->ComHandleId, rteSignalMap->ComIsGroupSignal, &v, pduBuffer);

    if (isUpdate) {
        if (rteSignalMap->ComIsGroupSignal) {
            auto comSignal = GET_Signal(rteSignalMap->ComSignalGroupId);
            if (comSignal->ComSignalArcUseUpdateBit) {
                SETBIT(pduBuffer, comSignal->ComUpdateBitPosition);
            }
        } else {
            auto comSignal = GET_Signal(rteSignalMap->ComHandleId);
            if (comSignal->ComSignalArcUseUpdateBit) {
                SETBIT(pduBuffer, comSignal->ComUpdateBitPosition);
            }
        }
    }
}

void ComUtils::Com_WriteRteSignal(const QString &name,
                                  double value,
                                  void *pduBuffer,
                                  bool isUpdate)
{
    const ComSignalBase_type *comSignalBase = nullptr;
    quint16 rteSignalId;

    for (rteSignalId = 0; rteSignalId < RTE_SID_TOTAL_NUMBER; rteSignalId++) {
        comSignalBase = RTE_GET_Signal(rteSignalId);
        if (QString(comSignalBase->name) == name) {
            break;
        }
    }
    if (rteSignalId == RTE_SID_TOTAL_NUMBER) { // not found
        return;
    }

    Com_WriteRteSignal(rteSignalId,
                       value,
                       pduBuffer,
                       isUpdate);
}

double ComUtils::Com_ReadSignalDataFromPdu (const quint8 *comIPduDataPtr,
                                            Com_BitPositionType bitPosition,
                                            quint16 bitSize,
                                            ComEndianess_type endian,
                                            Com_SignalType signalType)
{
    union {
        quint32 u32V;
        quint16 u16V;
        quint8  u8V;
    } uV;

    switch(signalType)
    {
        case COM_SIGNAL_TYPE_UINT8:
            Com_Internal_ReadSignalDataFromPdu(comIPduDataPtr,
                                               bitPosition,
                                               bitSize,
                                               endian,
                                               signalType,
                                               &uV.u8V
                                               );
            return uV.u8V;
        case COM_SIGNAL_TYPE_SINT8:
            Com_Internal_ReadSignalDataFromPdu(comIPduDataPtr,
                                               bitPosition,
                                               bitSize,
                                               endian,
                                               signalType,
                                               &uV.u8V
                                               );
            return static_cast<qint8>(uV.u8V);
        case COM_SIGNAL_TYPE_UINT16:
            Com_Internal_ReadSignalDataFromPdu(comIPduDataPtr,
                                               bitPosition,
                                               bitSize,
                                               endian,
                                               signalType,
                                               reinterpret_cast<quint8 *>(&uV.u16V)
                                               );
            return uV.u16V;
        case COM_SIGNAL_TYPE_SINT16:
            Com_Internal_ReadSignalDataFromPdu(comIPduDataPtr,
                                               bitPosition,
                                               bitSize,
                                               endian,
                                               signalType,
                                               reinterpret_cast<quint8 *>(&uV.u16V)
                                               );
            return static_cast<qint16>(uV.u16V);
        case COM_SIGNAL_TYPE_UINT32:
            Com_Internal_ReadSignalDataFromPdu(comIPduDataPtr,
                                               bitPosition,
                                               bitSize,
                                               endian,
                                               signalType,
                                               reinterpret_cast<quint8 *>(&uV.u32V)
                                               );
            return uV.u32V;
        case COM_SIGNAL_TYPE_SINT32:
            Com_Internal_ReadSignalDataFromPdu(comIPduDataPtr,
                                               bitPosition,
                                               bitSize,
                                               endian,
                                               signalType,
                                               reinterpret_cast<quint8 *>(&uV.u32V)
                                               );
            return static_cast<qint32>(uV.u32V);
        default:
            break;
    }

    qWarning() << "read signal with unknow type";

    return uV.u32V;
}

const Com_ConfigType &ComUtils::getComConfig()
{
    return ComConfig;
}

const Com_Arc_Config_type &ComUtils::getCom_Arc_Config()
{
    return Com_Arc_Config;
}

double ComUtils::Com_GetSignalInitValue(quint16 rteSignalId)
{
    auto *signalBase = ComConfig.RteComSignalIdMap[rteSignalId].ComIsGroupSignal
            ? reinterpret_cast<const ComSignalBase_type *>(&ComConfig.ComGroupSignal[ComConfig.RteComSignalIdMap[rteSignalId].ComHandleId])
            : reinterpret_cast<const ComSignalBase_type *>(&ComConfig.ComSignal[ComConfig.RteComSignalIdMap[rteSignalId].ComHandleId]);
    return signalBase->ComSignalInitValue;
}

XNL_END_NAMESPACE
