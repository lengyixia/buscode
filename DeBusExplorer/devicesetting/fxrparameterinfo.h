#ifndef FXRPARAMETERINFO_H
#define FXRPARAMETERINFO_H

#include <qglobal.h>

//struct fr_ClusterParameters {
//    quint8  gColdstartAttempts;
//    quint8  gdActionPointOffset;
//    quint8  gdCASRxLowMax;
//    quint8  gdDynamicSlotIdlePhase;
//    quint8  gdMinislot;
//    quint8  gdMinislotActionPointOffset;
//    quint16 gdStaticSlot;
//    quint8  gdSymbolWindow;
//    quint8  gdTSSTransmitter;
//    quint8  gdWakeupSymbolRxIdle;
//    quint8  gdWakeupSymbolRxLow;
//    quint16 gdWakeupSymbolRxWindow;
//    quint8  gdWakeupSymbolTxIdle;
//    quint8  gdWakeupSymbolTxLow;
//    quint8  gListenNoise;
//    quint8  gMaxWithoutClockCorrectionFatal;
//    quint8  gMaxWithoutClockCorrectionPassive;
//    quint8  gPayloadLengthStatic;
//    quint8  gSyncNodeMax;
//    quint8  gNetworkManagementVectorLength;
//    quint16 gMacroPerCycle;
//    quint16 gNumberOfMinislots;
//    quint16 gNumberOfStaticSlots;
//    quint16 gOffsetCorrectionStart;
//    quint8  _Reserved[2];
//};

//struct fr_NodeParameters {
//    quint8  pAllowHaltDueToClock;
//    quint8  pAllowPassiveToActive;
//    quint16 pdAcceptedStartupRange;
//    quint8  pClusterDriftDamping;
//    quint8  pDecodingCorrection;
//    quint8  pDelayCompensation_A;
//    quint8  pDelayCompensation_B;
//    quint32 pdListenTimeout;
//    quint8  pExternOffsetCorrection;
//    quint8  pExternRateCorrection;
//    quint16 pKeySlotId;
//    quint8  pKeySlotUsedForStartup;
//    quint8  pKeySlotUsedForSync;
//    quint16 pLatestTx;
//    quint8  pMacroInitialOffset_A;
//    quint8  pMacroInitialOffset_B;
//    quint8  pMicroInitialOffset_A;
//    quint8  pMicroInitialOffset_B;
//    quint32 pMicroPerCycle;
//    quint16 pOffsetCorrectionOut;
//    quint16 pRateCorrectionOut;
//    quint8  pSingleSlotEnabled;
//    quint8  pWakeupChannel;
//    quint8  pWakeupPattern;
//    quint8  pPayloadLengthDynMax;
//    quint16 _HeaderCrcForKeySlot;
//    quint8  _Reserved[2];
//};

enum FlexRayClusterParamIndex {
    eFrCp_gColdstartAttempts                = 0x00,
    eFrCp_gdActionPointOffset               = 0x01,
    eFrCp_gdCASRxLowMax                     = 0x02,
    eFrCp_gdDynamicSlotIdlePhase            = 0x03,
    eFrCp_gdMinislot                        = 0x04,
    eFrCp_gdMinislotActionPointOffset       = 0x05,
    eFrCp_gdStaticSlot                      = 0x06,
    eFrCp_gdSymbolWindow                    = 0x07,
    eFrCp_gdTSSTransmitter                  = 0x08,
    eFrCp_gdWakeupSymbolRxIdle              = 0x09,
    eFrCp_gdWakeupSymbolRxLow               = 0x10,
    eFrCp_gdWakeupSymbolRxWindow            = 0x11,
    eFrCp_gdWakeupSymbolTxIdle              = 0x12,
    eFrCp_gdWakeupSymbolTxLow               = 0x13,
    eFrCp_gListenNoise                      = 0x14,
    eFrCp_gMacroPerCycle                    = 0x15,
    eFrCp_gMaxWithoutClockCorrectionFatal   = 0x16,
    eFrCp_gMaxWithoutClockCorrectionPassive = 0x17,
    eFrCp_gNumberOfMinislots                = 0x18,
    eFrCp_gNumberOfStaticSlots              = 0x19,
    eFrCp_gOffsetCorrectionStart            = 0x20,
    eFrCp_gPayloadLengthStatic              = 0x21,
    eFrCp_gSyncNodeMax                      = 0x22,
    eFrCp_gNetworkManagementVectorLength    = 0x23,
};

enum FlexRayNodeParamIndex {
    eFrNp_pAllowHaltDueToClock              = 0x00,
    eFrNp_pAllowPassiveToActive             = 0x01,
    eFrNp_pdAcceptedStartupRange            = 0x02,
    eFrNp_pClusterDriftDamping              = 0x03,
    eFrNp_pDecodingCorrection               = 0x04,
    eFrNp_pDelayCompensation_A              = 0x05,
    eFrNp_pDelayCompensation_B              = 0x06,
    eFrNp_pdListenTimeout                   = 0x07,
    //eFrNp_pdMaxDrift                        = 0x08,
    eFrNp_pExternOffsetCorrection           = 0x09,
    eFrNp_pExternRateCorrection             = 0x10,
    eFrNp_pKeySlotId                        = 0x11,
    eFrNp_pKeySlotUsedForStartup            = 0x12,
    eFrNp_pKeySlotUsedForSync               = 0x13,
    eFrNp_pLatestTx                         = 0x14,
    eFrNp_pMacroInitialOffset_A             = 0x15,
    eFrNp_pMacroInitialOffset_B             = 0x16,
    eFrNp_pMicroInitialOffset_A             = 0x17,
    eFrNp_pMicroInitialOffset_B             = 0x18,
    eFrNp_pMicroPerCycle                    = 0x19,
    eFrNp_pOffsetCorrectionOut              = 0x20,
    eFrNp_pRateCorrectionOut                = 0x21,
    eFrNp_pSingleSlotEnabled                = 0x22,
    eFrNp_pWakeupChannel                    = 0x23,
    eFrNp_pWakeupPattern                    = 0x24,
    eFrNp_pPayloadLengthDynMax              = 0x26,
};

QByteArray buildFxrCmdSetParam(bool isCluster,quint8 id,quint64 value,bool isMaster);
QVector<QString> parseFxrClusterRspParam(const QByteArray &rsp);
QVector<QString> parseFxrNodeRspParam(const QByteArray &rsp);
#endif // FXRPARAMETERINFO_H
