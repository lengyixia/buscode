#include "fxrparameterinfo.h"
#include "utils.h"

#include <QByteArray>

QByteArray buildFxrCmdSetParam(bool isCluster, quint8 id, quint64 value,bool isMaster)
{
    QByteArray cmd;
    quint8 bit0 = 0x03;
    quint8 bit1 = isCluster ? 0x00 : 0x01;
    quint8 bit2 = id;
    if(!isMaster)
    {
        cmd.append(0xEE);
        cmd.append(0xE4);
    }
    cmd.append(bit0);
    cmd.append(bit1);
    cmd.append(bit2);

    if(isCluster)
    {
        switch (id)
        {
            case eFrCp_gColdstartAttempts:
            case eFrCp_gdActionPointOffset:
            case eFrCp_gdCASRxLowMax:
            case eFrCp_gdDynamicSlotIdlePhase:
            case eFrCp_gdMinislot:
            case eFrCp_gdMinislotActionPointOffset:
            case eFrCp_gdSymbolWindow:
            case eFrCp_gdTSSTransmitter:
            case eFrCp_gdWakeupSymbolRxIdle:
            case eFrCp_gdWakeupSymbolRxLow:
            case eFrCp_gdWakeupSymbolTxIdle:
            case eFrCp_gdWakeupSymbolTxLow:
            case eFrCp_gListenNoise:
            case eFrCp_gMaxWithoutClockCorrectionFatal:
            case eFrCp_gMaxWithoutClockCorrectionPassive:
            case eFrCp_gPayloadLengthStatic:
            case eFrCp_gSyncNodeMax:
            case eFrCp_gNetworkManagementVectorLength:
                cmd.append(static_cast<quint8>(value));
                break;
            case eFrCp_gdStaticSlot:
            case eFrCp_gdWakeupSymbolRxWindow:
            case eFrCp_gMacroPerCycle:
            case eFrCp_gNumberOfMinislots:
            case eFrCp_gNumberOfStaticSlots:
            case eFrCp_gOffsetCorrectionStart:
                cmd.append(Utils::Base::ux2ByteArray(value, 2));
                break;
            default:
                Q_ASSERT(false);
                break;
        }
    }
    else
    {
        switch (id)
        {
            case eFrNp_pAllowHaltDueToClock:
            case eFrNp_pAllowPassiveToActive:
            case eFrNp_pClusterDriftDamping:
            case eFrNp_pDecodingCorrection:
            case eFrNp_pDelayCompensation_A:
            case eFrNp_pDelayCompensation_B:
            case eFrNp_pExternOffsetCorrection:
            case eFrNp_pExternRateCorrection:
            case eFrNp_pKeySlotUsedForStartup:
            case eFrNp_pKeySlotUsedForSync:
            case eFrNp_pMacroInitialOffset_A:
            case eFrNp_pMacroInitialOffset_B:
            case eFrNp_pMicroInitialOffset_A:
            case eFrNp_pMicroInitialOffset_B:
            case eFrNp_pSingleSlotEnabled:
            case eFrNp_pWakeupChannel:
            case eFrNp_pWakeupPattern:
            case eFrNp_pPayloadLengthDynMax:
                cmd.append(static_cast<quint8>(value));
                break;
            case eFrNp_pdAcceptedStartupRange:
            case eFrNp_pKeySlotId:
            case eFrNp_pLatestTx:
            case eFrNp_pOffsetCorrectionOut:
            case eFrNp_pRateCorrectionOut:
                cmd.append(Utils::Base::ux2ByteArray(value, 2));
                break;
            case eFrNp_pdListenTimeout:
            case eFrNp_pMicroPerCycle:
                cmd.append(Utils::Base::ux2ByteArray(value, 4));
                break;
            default:
                Q_ASSERT(false);
                break;
        }
    }
    return cmd;
}

QVector<QString> parseFxrClusterRspParam(const QByteArray &rsp)
{
    QVector<QString> res;
    if(rsp.size()!=32) //总共用30字节，保留2字节
        return res;
    res.push_back(QString::number((quint8)rsp[0]));
    res.push_back(QString::number((quint8)rsp[1]));
    res.push_back(QString::number((quint8)rsp[2]));
    res.push_back(QString::number((quint8)rsp[3]));
    res.push_back(QString::number((quint8)rsp[4]));
    res.push_back(QString::number((quint8)rsp[5]));
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(6, 2), 2)));
    res.push_back(QString::number((quint8)rsp[8]));
    res.push_back(QString::number((quint8)rsp[9]));
    res.push_back(QString::number((quint8)rsp[10]));
    res.push_back(QString::number((quint8)rsp[11]));
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(12, 2), 2)));
    res.push_back(QString::number((quint8)rsp[14]));//不强制转换成quint8会显示-76
    res.push_back(QString::number((quint8)rsp[15]));
    res.push_back(QString::number((quint8)rsp[16]));
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(22, 2), 2))); //gMacroPerCycle

    res.push_back(QString::number((quint8)rsp[17])); //gMaxWithoutClockCorrectionFatal
    res.push_back(QString::number((quint8)rsp[18])); //gMaxWithoutClockCorrectionPassive
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(24, 2), 2))); //gNumberOfMinislots
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(26, 2), 2))); //gNumberOfStaticSlots
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(28, 2), 2))); //gOffsetCorrectionStart
    res.push_back(QString::number((quint8)rsp[19])); //gPayloadLengthStatic
    res.push_back(QString::number((quint8)rsp[20])); //gSyncNodeMax
    res.push_back(QString::number((quint8)rsp[21])); //gNetworkManagementVectorLength
    return res;
}

QVector<QString> parseFxrNodeRspParam(const QByteArray &rsp)
{

    QVector<QString> res;
    if(rsp.size()!=40) return res;

    res.push_back(QString::number((quint8)rsp[0]));
    res.push_back(QString::number((quint8)rsp[1]));
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(2, 2), 2)));
    res.push_back(QString::number((quint8)rsp[4]));
    res.push_back(QString::number((quint8)rsp[5]));
    res.push_back(QString::number((quint8)rsp[6]));
    res.push_back(QString::number((quint8)rsp[7]));
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(8, 4), 4)));
    res.push_back(QString::number((quint8)rsp[12]));
    res.push_back(QString::number((quint8)rsp[13]));
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(14, 2), 2)));
    res.push_back(QString::number((quint8)rsp[16]));
    res.push_back(QString::number((quint8)rsp[17]));
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(18, 2), 2)));
    res.push_back(QString::number((quint8)rsp[20]));
    res.push_back(QString::number((quint8)rsp[21]));
    res.push_back(QString::number((quint8)rsp[22]));
    res.push_back(QString::number((quint8)rsp[23]));
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(24, 4), 4)));
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(28, 2), 2)));
    res.push_back(QString::number(Utils::Base::byteArray2Ux(rsp.mid(30, 2), 2)));
    res.push_back(QString::number((quint8)rsp[32]));
    res.push_back(QString::number((quint8)rsp[33]));
    res.push_back(QString::number((quint8)rsp[34]));
    res.push_back(QString::number((quint8)rsp[35]));
    return res;
}
