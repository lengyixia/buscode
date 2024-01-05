#include "ecuresource.h"

namespace XNL_NAMESPACE {

static const RteComSignalIdMap_type RteComSignalIdMap[] = {
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_ActvRollBarSts,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_AdjSpdLimnSts,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_AsyALgtIndcr,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_BrkFldLvl,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_BrkMsgForHybWarnReq,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_BrkMsgForLoVacReqd,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_BrkMsgWarnReq,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_BrkRelsWarnReq,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_BrkSysWarnIndcnReq,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_BrkSysWarnIndcnReqSec,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_ChrgnLtgSts,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_ChrgnSpd,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_CrsCtrlOvrdn,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_CrsCtrlrMsg,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_CrsCtrlrSts,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DCChrgSt,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DispBattEgyIn,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DispBattEgyOut,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DispHvBattLvlOfChrg,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DispOfBrkPwrPercRgnMin,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DispOfPrpsnMod,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DispOfPrpsnPwrPercAct,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DispOfPrpsnPwrPercElecMax,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DoorOpenerDrvrSts,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DstEstimdToEmptyForDrvgElec,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DstEstimdToEmptyForDrvgElecPred,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_DstTrvldHiResl,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_EngSpdDispd,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_EpbDrvrDisp,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_EpbDrvrDispSec,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_GearLvrIndcn,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_HvBattChrgnTiEstimd,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_HvBattIDc1,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_HvBattUDc,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_HvBattUDc800,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_IndcrDisp,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_IsgIDc,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_IsgUDc,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_LVPwrSplyErrSts,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_LampReqByVehHld,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_MsgReqByHillDwnCtrl,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_MvPwrSplyErrSts,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_OnBdChrgrIAct,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_OnBdChrgrSt,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_OnBdChrgrUAct,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_SetSpdForCrsCtrlFct,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_SteerErrReq,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_SysDirIndcnFailr,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_TrfcSideSetReq,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_WhlMotSysIdc,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      false,
        /* .ComHandleId =  */           COM_SID_WhlMotSysUdc,
        /* .ComSignalGroupId =  */      0,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_AsyHandsOffIndcrAsyIndcrDispSts,
        /* .ComSignalGroupId =  */      COM_SID_AsyHandsOffIndcr,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_BrkAndAbsWarnIndcnReqAbsWarnIndcnReq,
        /* .ComSignalGroupId =  */      COM_SID_BrkAndAbsWarnIndcnReq,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_BrkAndAbsWarnIndcnReqBrkWarnIndcnReq,
        /* .ComSignalGroupId =  */      COM_SID_BrkAndAbsWarnIndcnReq,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_DrvModEscOffDrvModEscOff,
        /* .ComSignalGroupId =  */      COM_SID_DrvModEscOff,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_DrvrPrsntStsDrvrPrsnt,
        /* .ComSignalGroupId =  */      COM_SID_DrvrPrsntSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_EPWIStFrLe,
        /* .ComSignalGroupId =  */      COM_SID_EPWISt,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_EPWIStFrRi,
        /* .ComSignalGroupId =  */      COM_SID_EPWISt,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_EPWIStReLe,
        /* .ComSignalGroupId =  */      COM_SID_EPWISt,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_EPWIStReRi,
        /* .ComSignalGroupId =  */      COM_SID_EPWISt,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_EpbLampReqEpbLampReq,
        /* .ComSignalGroupId =  */      COM_SID_EpbLampReq,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_EpbLampReqSecEpbLampReq,
        /* .ComSignalGroupId =  */      COM_SID_EpbLampReqSec,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_EscStEscSt,
        /* .ComSignalGroupId =  */      COM_SID_EscSt,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_EscWarnIndcnReqEscWarnIndcnReq,
        /* .ComSignalGroupId =  */      COM_SID_EscWarnIndcnReq,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsAFS,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsAHL,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsDBL,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsFlash,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsFrntFog,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsHiBeam,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsHomeSafe,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsLoBeam,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsPosLiFrnt,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsPosLiRe,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsReFog,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsStopLi,
        /* .ComSignalGroupId =  */      COM_SID_ExtrLtgSts,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_PitchAgGlbVal,
        /* .ComSignalGroupId =  */      COM_SID_PitchAgGlb,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_PosnFromSatltPosnDir,
        /* .ComSignalGroupId =  */      COM_SID_PosnFromSatlt,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_PtTqAtWhlFrntActPtTqAtAxleFrntAct,
        /* .ComSignalGroupId =  */      COM_SID_PtTqAtWhlFrntAct,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_PtTqAtWhlReActPtTqAtAxleReAct,
        /* .ComSignalGroupId =  */      COM_SID_PtTqAtWhlReAct,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_RoadInclnRoadIncln,
        /* .ComSignalGroupId =  */      COM_SID_RoadIncln,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_RollAgGlbVal,
        /* .ComSignalGroupId =  */      COM_SID_RollAgGlb,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_SecPwrSrcUloWarnULoWarn,
        /* .ComSignalGroupId =  */      COM_SID_SecPwrSrcUloWarn,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_SteerActReGroupSteerActrReSts,
        /* .ComSignalGroupId =  */      COM_SID_SteerActReGroup,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_SteerWhlSnsrAg,
        /* .ComSignalGroupId =  */      COM_SID_SteerWhlSnsr,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_SuspPosnVertLe1Frnt,
        /* .ComSignalGroupId =  */      COM_SID_SuspPosnVertLe1,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_SuspPosnVertLe1Re,
        /* .ComSignalGroupId =  */      COM_SID_SuspPosnVertLe1,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_SuspPosnVertRi1SuspPosnVertRiFrnt,
        /* .ComSignalGroupId =  */      COM_SID_SuspPosnVertRi1,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_SuspPosnVertRi1SuspPosnVertRiRe,
        /* .ComSignalGroupId =  */      COM_SID_SuspPosnVertRi1,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_TrsmParkLockdTrsmParkLockd,
        /* .ComSignalGroupId =  */      COM_SID_TrsmParkLockd,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_ULoWarnULoWarn,
        /* .ComSignalGroupId =  */      COM_SID_ULoWarn,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_VehModMngtGlbSafe1CarModSts1,
        /* .ComSignalGroupId =  */      COM_SID_VehModMngtGlbSafe1,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_VehModMngtGlbSafe1UsgModSts,
        /* .ComSignalGroupId =  */      COM_SID_VehModMngtGlbSafe1,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_VehSpdAvgIndcdVehSpdIndcd,
        /* .ComSignalGroupId =  */      COM_SID_VehSpdAvgIndcd,
    },
    {
        /* .ComIsGroupSignal =  */      true,
        /* .ComHandleId =  */           COM_GSID_VehSpdLgtA,
        /* .ComSignalGroupId =  */      COM_SID_VehSpdLgt,
    },
};

static const ComGroupSignal_type ComGroupSignal[] = {
    {
        /* .name =  */                  "AsyHandsOffIndcrAsyIndcrDispSts",
        /* .ComBitPosition =  */        6,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_GSID_AsyHandsOffIndcrAsyIndcrDispSts,
        /* .RteHandleId =  */           RTE_SID_AsyHandsOffIndcrAsyIndcrDispSts,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BrkAndAbsWarnIndcnReqAbsWarnIndcnReq",
        /* .ComBitPosition =  */        37,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_BrkAndAbsWarnIndcnReqAbsWarnIndcnReq,
        /* .RteHandleId =  */           RTE_SID_BrkAndAbsWarnIndcnReqAbsWarnIndcnReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    3.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BrkAndAbsWarnIndcnReqBrkWarnIndcnReq",
        /* .ComBitPosition =  */        38,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_GSID_BrkAndAbsWarnIndcnReqBrkWarnIndcnReq,
        /* .RteHandleId =  */           RTE_SID_BrkAndAbsWarnIndcnReqBrkWarnIndcnReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    1.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "DrvModEscOffDrvModEscOff",
        /* .ComBitPosition =  */        4,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_GSID_DrvModEscOffDrvModEscOff,
        /* .RteHandleId =  */           RTE_SID_DrvModEscOffDrvModEscOff,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "DrvrPrsntStsDrvrPrsnt",
        /* .ComBitPosition =  */        71,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_DrvrPrsntStsDrvrPrsnt,
        /* .RteHandleId =  */           RTE_SID_DrvrPrsntStsDrvrPrsnt,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "EPWIStFrLe",
        /* .ComBitPosition =  */        47,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_EPWIStFrLe,
        /* .RteHandleId =  */           RTE_SID_EPWIStFrLe,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "EPWIStFrRi",
        /* .ComBitPosition =  */        45,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_EPWIStFrRi,
        /* .RteHandleId =  */           RTE_SID_EPWIStFrRi,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "EPWIStReLe",
        /* .ComBitPosition =  */        43,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_EPWIStReLe,
        /* .RteHandleId =  */           RTE_SID_EPWIStReLe,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "EPWIStReRi",
        /* .ComBitPosition =  */        41,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_EPWIStReRi,
        /* .RteHandleId =  */           RTE_SID_EPWIStReRi,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "EpbLampReqEpbLampReq",
        /* .ComBitPosition =  */        21,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_EpbLampReqEpbLampReq,
        /* .RteHandleId =  */           RTE_SID_EpbLampReqEpbLampReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "EpbLampReqSecEpbLampReq",
        /* .ComBitPosition =  */        15,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_EpbLampReqSecEpbLampReq,
        /* .RteHandleId =  */           RTE_SID_EpbLampReqSecEpbLampReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "EscStEscSt",
        /* .ComBitPosition =  */        70,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_GSID_EscStEscSt,
        /* .RteHandleId =  */           RTE_SID_EscStEscSt,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    1.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "EscWarnIndcnReqEscWarnIndcnReq",
        /* .ComBitPosition =  */        5,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_EscWarnIndcnReqEscWarnIndcnReq,
        /* .RteHandleId =  */           RTE_SID_EscWarnIndcnReqEscWarnIndcnReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    3.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsAFS",
        /* .ComBitPosition =  */        23,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsAFS,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsAFS,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsAHL",
        /* .ComBitPosition =  */        19,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsAHL,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsAHL,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsDBL",
        /* .ComBitPosition =  */        27,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsDBL,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsDBL,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsFlash",
        /* .ComBitPosition =  */        39,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsFlash,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsFlash,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsFrntFog",
        /* .ComBitPosition =  */        37,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsFrntFog,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsFrntFog,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsHiBeam",
        /* .ComBitPosition =  */        33,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsHiBeam,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsHiBeam,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsHomeSafe",
        /* .ComBitPosition =  */        47,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsHomeSafe,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsHomeSafe,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsLoBeam",
        /* .ComBitPosition =  */        43,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsLoBeam,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsLoBeam,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsPosLiFrnt",
        /* .ComBitPosition =  */        55,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsPosLiFrnt,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsPosLiFrnt,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsPosLiRe",
        /* .ComBitPosition =  */        53,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsPosLiRe,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsPosLiRe,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsReFog",
        /* .ComBitPosition =  */        51,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsReFog,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsReFog,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ExtrLtgStsStopLi",
        /* .ComBitPosition =  */        63,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ExtrLtgStsStopLi,
        /* .RteHandleId =  */           RTE_SID_ExtrLtgStsStopLi,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "PitchAgGlbVal",
        /* .ComBitPosition =  */        55,
        /* .ComBitSize =  */            16,
        /* .ComHandleId =  */           COM_GSID_PitchAgGlbVal,
        /* .RteHandleId =  */           RTE_SID_PitchAgGlbVal,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       3.0518e-05,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "PosnFromSatltPosnDir",
        /* .ComBitPosition =  */        23,
        /* .ComBitSize =  */            16,
        /* .ComHandleId =  */           COM_GSID_PosnFromSatltPosnDir,
        /* .RteHandleId =  */           RTE_SID_PosnFromSatltPosnDir,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.01,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "PtTqAtWhlFrntActPtTqAtAxleFrntAct",
        /* .ComBitPosition =  */        135,
        /* .ComBitSize =  */            16,
        /* .ComHandleId =  */           COM_GSID_PtTqAtWhlFrntActPtTqAtAxleFrntAct,
        /* .RteHandleId =  */           RTE_SID_PtTqAtWhlFrntActPtTqAtAxleFrntAct,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "PtTqAtWhlReActPtTqAtAxleReAct",
        /* .ComBitPosition =  */        199,
        /* .ComBitSize =  */            16,
        /* .ComHandleId =  */           COM_GSID_PtTqAtWhlReActPtTqAtAxleReAct,
        /* .RteHandleId =  */           RTE_SID_PtTqAtWhlReActPtTqAtAxleReAct,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "RoadInclnRoadIncln",
        /* .ComBitPosition =  */        111,
        /* .ComBitSize =  */            16,
        /* .ComHandleId =  */           COM_GSID_RoadInclnRoadIncln,
        /* .RteHandleId =  */           RTE_SID_RoadInclnRoadIncln,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       3.0518e-05,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "RollAgGlbVal",
        /* .ComBitPosition =  */        175,
        /* .ComBitSize =  */            16,
        /* .ComHandleId =  */           COM_GSID_RollAgGlbVal,
        /* .RteHandleId =  */           RTE_SID_RollAgGlbVal,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       3.0518e-05,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "SecPwrSrcUloWarnULoWarn",
        /* .ComBitPosition =  */        59,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_SecPwrSrcUloWarnULoWarn,
        /* .RteHandleId =  */           RTE_SID_SecPwrSrcUloWarnULoWarn,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "SteerActReGroupSteerActrReSts",
        /* .ComBitPosition =  */        90,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_GSID_SteerActReGroupSteerActrReSts,
        /* .RteHandleId =  */           RTE_SID_SteerActReGroupSteerActrReSts,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "SteerWhlSnsrAg",
        /* .ComBitPosition =  */        110,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_GSID_SteerWhlSnsrAg,
        /* .RteHandleId =  */           RTE_SID_SteerWhlSnsrAg,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       0.000976563,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "SuspPosnVertLe1Frnt",
        /* .ComBitPosition =  */        215,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_GSID_SuspPosnVertLe1Frnt,
        /* .RteHandleId =  */           RTE_SID_SuspPosnVertLe1Frnt,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       6.2e-05,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "SuspPosnVertLe1Re",
        /* .ComBitPosition =  */        231,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_GSID_SuspPosnVertLe1Re,
        /* .RteHandleId =  */           RTE_SID_SuspPosnVertLe1Re,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       6.2e-05,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "SuspPosnVertRi1SuspPosnVertRiFrnt",
        /* .ComBitPosition =  */        191,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_GSID_SuspPosnVertRi1SuspPosnVertRiFrnt,
        /* .RteHandleId =  */           RTE_SID_SuspPosnVertRi1SuspPosnVertRiFrnt,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       6.2e-05,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "SuspPosnVertRi1SuspPosnVertRiRe",
        /* .ComBitPosition =  */        207,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_GSID_SuspPosnVertRi1SuspPosnVertRiRe,
        /* .RteHandleId =  */           RTE_SID_SuspPosnVertRi1SuspPosnVertRiRe,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       6.2e-05,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "TrsmParkLockdTrsmParkLockd",
        /* .ComBitPosition =  */        165,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_TrsmParkLockdTrsmParkLockd,
        /* .RteHandleId =  */           RTE_SID_TrsmParkLockdTrsmParkLockd,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    3.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "ULoWarnULoWarn",
        /* .ComBitPosition =  */        237,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_GSID_ULoWarnULoWarn,
        /* .RteHandleId =  */           RTE_SID_ULoWarnULoWarn,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VehModMngtGlbSafe1CarModSts1",
        /* .ComBitPosition =  */        111,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_GSID_VehModMngtGlbSafe1CarModSts1,
        /* .RteHandleId =  */           RTE_SID_VehModMngtGlbSafe1CarModSts1,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VehModMngtGlbSafe1UsgModSts",
        /* .ComBitPosition =  */        99,
        /* .ComBitSize =  */            4,
        /* .ComHandleId =  */           COM_GSID_VehModMngtGlbSafe1UsgModSts,
        /* .RteHandleId =  */           RTE_SID_VehModMngtGlbSafe1UsgModSts,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    1.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VehSpdAvgIndcdVehSpdIndcd",
        /* .ComBitPosition =  */        111,
        /* .ComBitSize =  */            9,
        /* .ComHandleId =  */           COM_GSID_VehSpdAvgIndcdVehSpdIndcd,
        /* .RteHandleId =  */           RTE_SID_VehSpdAvgIndcdVehSpdIndcd,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VehSpdLgtA",
        /* .ComBitPosition =  */        174,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_GSID_VehSpdLgtA,
        /* .RteHandleId =  */           RTE_SID_VehSpdLgtA,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.00391,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
    },
};

static const ComGroupSignal_type * const AsyHandsOffIndcr_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_AsyHandsOffIndcrAsyIndcrDispSts ],
    nullptr
};

static const ComGroupSignal_type * const BrkAndAbsWarnIndcnReq_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_BrkAndAbsWarnIndcnReqAbsWarnIndcnReq ],
    &ComGroupSignal[ COM_GSID_BrkAndAbsWarnIndcnReqBrkWarnIndcnReq ],
    nullptr
};

static const ComGroupSignal_type * const DrvModEscOff_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_DrvModEscOffDrvModEscOff ],
    nullptr
};

static const ComGroupSignal_type * const DrvrPrsntSts_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_DrvrPrsntStsDrvrPrsnt ],
    nullptr
};

static const ComGroupSignal_type * const EPWISt_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_EPWIStFrLe ],
    &ComGroupSignal[ COM_GSID_EPWIStFrRi ],
    &ComGroupSignal[ COM_GSID_EPWIStReLe ],
    &ComGroupSignal[ COM_GSID_EPWIStReRi ],
    nullptr
};

static const ComGroupSignal_type * const EpbLampReq_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_EpbLampReqEpbLampReq ],
    nullptr
};

static const ComGroupSignal_type * const EpbLampReqSec_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_EpbLampReqSecEpbLampReq ],
    nullptr
};

static const ComGroupSignal_type * const EscSt_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_EscStEscSt ],
    nullptr
};

static const ComGroupSignal_type * const EscWarnIndcnReq_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_EscWarnIndcnReqEscWarnIndcnReq ],
    nullptr
};

static const ComGroupSignal_type * const ExtrLtgSts_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_ExtrLtgStsAFS ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsAHL ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsDBL ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsFlash ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsFrntFog ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsHiBeam ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsHomeSafe ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsLoBeam ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsPosLiFrnt ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsPosLiRe ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsReFog ],
    &ComGroupSignal[ COM_GSID_ExtrLtgStsStopLi ],
    nullptr
};

static const ComGroupSignal_type * const PitchAgGlb_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_PitchAgGlbVal ],
    nullptr
};

static const ComGroupSignal_type * const PosnFromSatlt_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_PosnFromSatltPosnDir ],
    nullptr
};

static const ComGroupSignal_type * const PtTqAtWhlFrntAct_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_PtTqAtWhlFrntActPtTqAtAxleFrntAct ],
    nullptr
};

static const ComGroupSignal_type * const PtTqAtWhlReAct_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_PtTqAtWhlReActPtTqAtAxleReAct ],
    nullptr
};

static const ComGroupSignal_type * const RoadIncln_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_RoadInclnRoadIncln ],
    nullptr
};

static const ComGroupSignal_type * const RollAgGlb_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_RollAgGlbVal ],
    nullptr
};

static const ComGroupSignal_type * const SecPwrSrcUloWarn_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_SecPwrSrcUloWarnULoWarn ],
    nullptr
};

static const ComGroupSignal_type * const SteerActReGroup_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_SteerActReGroupSteerActrReSts ],
    nullptr
};

static const ComGroupSignal_type * const SteerWhlSnsr_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_SteerWhlSnsrAg ],
    nullptr
};

static const ComGroupSignal_type * const SuspPosnVertLe1_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_SuspPosnVertLe1Frnt ],
    &ComGroupSignal[ COM_GSID_SuspPosnVertLe1Re ],
    nullptr
};

static const ComGroupSignal_type * const SuspPosnVertRi1_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_SuspPosnVertRi1SuspPosnVertRiFrnt ],
    &ComGroupSignal[ COM_GSID_SuspPosnVertRi1SuspPosnVertRiRe ],
    nullptr
};

static const ComGroupSignal_type * const TrsmParkLockd_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_TrsmParkLockdTrsmParkLockd ],
    nullptr
};

static const ComGroupSignal_type * const ULoWarn_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_ULoWarnULoWarn ],
    nullptr
};

static const ComGroupSignal_type * const VehModMngtGlbSafe1_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_VehModMngtGlbSafe1CarModSts1 ],
    &ComGroupSignal[ COM_GSID_VehModMngtGlbSafe1UsgModSts ],
    nullptr
};

static const ComGroupSignal_type * const VehSpdAvgIndcd_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_VehSpdAvgIndcdVehSpdIndcd ],
    nullptr
};

static const ComGroupSignal_type * const VehSpdLgt_GrpSignalRefs[] = {
    &ComGroupSignal[ COM_GSID_VehSpdLgtA ],
    nullptr
};

static const ComSignal_type ComSignal[] = {
    {
        /* .name =  */                  "ActvRollBarSts",
        /* .ComBitPosition =  */        162,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_SID_ActvRollBarSts,
        /* .RteHandleId =  */           RTE_SID_ActvRollBarSts,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 0,
        /* .ComTimeoutFactor =  */      0,
        /* .ComUpdateBitPosition =  */  184,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr16,
    },
    {
        /* .name =  */                  "AdjSpdLimnSts",
        /* .ComBitPosition =  */        6,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_SID_AdjSpdLimnSts,
        /* .RteHandleId =  */           RTE_SID_AdjSpdLimnSts,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  7,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr03,
    },
    {
        /* .name =  */                  "AsyALgtIndcr",
        /* .ComBitPosition =  */        138,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_SID_AsyALgtIndcr,
        /* .RteHandleId =  */           RTE_SID_AsyALgtIndcr,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  139,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_AsdmBackBoneFr11,
    },
    {
        /* .name =  */                  "BrkFldLvl",
        /* .ComBitPosition =  */        61,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_SID_BrkFldLvl,
        /* .RteHandleId =  */           RTE_SID_BrkFldLvl,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  60,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr39,
    },
    {
        /* .name =  */                  "BrkMsgForHybWarnReq",
        /* .ComBitPosition =  */        55,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_SID_BrkMsgForHybWarnReq,
        /* .RteHandleId =  */           RTE_SID_BrkMsgForHybWarnReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  52,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr39,
    },
    {
        /* .name =  */                  "BrkMsgForLoVacReqd",
        /* .ComBitPosition =  */        59,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_SID_BrkMsgForLoVacReqd,
        /* .RteHandleId =  */           RTE_SID_BrkMsgForLoVacReqd,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  58,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr39,
    },
    {
        /* .name =  */                  "BrkMsgWarnReq",
        /* .ComBitPosition =  */        50,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_SID_BrkMsgWarnReq,
        /* .RteHandleId =  */           RTE_SID_BrkMsgWarnReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  51,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr39,
    },
    {
        /* .name =  */                  "BrkRelsWarnReq",
        /* .ComBitPosition =  */        71,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_SID_BrkRelsWarnReq,
        /* .RteHandleId =  */           RTE_SID_BrkRelsWarnReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  70,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr39,
    },
    {
        /* .name =  */                  "BrkSysWarnIndcnReq",
        /* .ComBitPosition =  */        7,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_SID_BrkSysWarnIndcnReq,
        /* .RteHandleId =  */           RTE_SID_BrkSysWarnIndcnReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  6,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr39,
    },
    {
        /* .name =  */                  "BrkSysWarnIndcnReqSec",
        /* .ComBitPosition =  */        19,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_SID_BrkSysWarnIndcnReqSec,
        /* .RteHandleId =  */           RTE_SID_BrkSysWarnIndcnReqSec,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  20,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BbmBackBoneFr04,
    },
    {
        /* .name =  */                  "ChrgnLtgSts",
        /* .ComBitPosition =  */        39,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_SID_ChrgnLtgSts,
        /* .RteHandleId =  */           RTE_SID_ChrgnLtgSts,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 16,
        /* .ComTimeoutFactor =  */      16,
        /* .ComUpdateBitPosition =  */  37,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_CemBackBoneFr26,
    },
    {
        /* .name =  */                  "ChrgnSpd",
        /* .ComBitPosition =  */        159,
        /* .ComBitSize =  */            11,
        /* .ComHandleId =  */           COM_SID_ChrgnSpd,
        /* .RteHandleId =  */           RTE_SID_ChrgnSpd,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 24,
        /* .ComTimeoutFactor =  */      24,
        /* .ComUpdateBitPosition =  */  145,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr39,
    },
    {
        /* .name =  */                  "CrsCtrlOvrdn",
        /* .ComBitPosition =  */        187,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_SID_CrsCtrlOvrdn,
        /* .RteHandleId =  */           RTE_SID_CrsCtrlOvrdn,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  188,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr00,
    },
    {
        /* .name =  */                  "CrsCtrlrMsg",
        /* .ComBitPosition =  */        146,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_SID_CrsCtrlrMsg,
        /* .RteHandleId =  */           RTE_SID_CrsCtrlrMsg,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  147,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr00,
    },
    {
        /* .name =  */                  "CrsCtrlrSts",
        /* .ComBitPosition =  */        98,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_SID_CrsCtrlrSts,
        /* .RteHandleId =  */           RTE_SID_CrsCtrlrSts,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    1.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  99,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr02,
    },
    {
        /* .name =  */                  "DCChrgSt",
        /* .ComBitPosition =  */        59,
        /* .ComBitSize =  */            4,
        /* .ComHandleId =  */           COM_SID_DCChrgSt,
        /* .RteHandleId =  */           RTE_SID_DCChrgSt,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 2,
        /* .ComTimeoutFactor =  */      2,
        /* .ComUpdateBitPosition =  */  70,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr20,
    },
    {
        /* .name =  */                  "DispBattEgyIn",
        /* .ComBitPosition =  */        31,
        /* .ComBitSize =  */            8,
        /* .ComHandleId =  */           COM_SID_DispBattEgyIn,
        /* .RteHandleId =  */           RTE_SID_DispBattEgyIn,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       0.5,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  109,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr18,
    },
    {
        /* .name =  */                  "DispBattEgyOut",
        /* .ComBitPosition =  */        255,
        /* .ComBitSize =  */            8,
        /* .ComHandleId =  */           COM_SID_DispBattEgyOut,
        /* .RteHandleId =  */           RTE_SID_DispBattEgyOut,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       0.5,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  217,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr08,
    },
    {
        /* .name =  */                  "DispHvBattLvlOfChrg",
        /* .ComBitPosition =  */        169,
        /* .ComBitSize =  */            10,
        /* .ComHandleId =  */           COM_SID_DispHvBattLvlOfChrg,
        /* .RteHandleId =  */           RTE_SID_DispHvBattLvlOfChrg,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  170,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr06,
    },
    {
        /* .name =  */                  "DispOfBrkPwrPercRgnMin",
        /* .ComBitPosition =  */        39,
        /* .ComBitSize =  */            10,
        /* .ComHandleId =  */           COM_SID_DispOfBrkPwrPercRgnMin,
        /* .RteHandleId =  */           RTE_SID_DispOfBrkPwrPercRgnMin,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       0.1,
        /* .ComSignalOffset =  */       -50,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  45,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr11,
    },
    {
        /* .name =  */                  "DispOfPrpsnMod",
        /* .ComBitPosition =  */        219,
        /* .ComBitSize =  */            4,
        /* .ComHandleId =  */           COM_SID_DispOfPrpsnMod,
        /* .RteHandleId =  */           RTE_SID_DispOfPrpsnMod,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  220,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr06,
    },
    {
        /* .name =  */                  "DispOfPrpsnPwrPercAct",
        /* .ComBitPosition =  */        191,
        /* .ComBitSize =  */            11,
        /* .ComHandleId =  */           COM_SID_DispOfPrpsnPwrPercAct,
        /* .RteHandleId =  */           RTE_SID_DispOfPrpsnPwrPercAct,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_SINT16,
        /* .ComSignalFactor =  */       0.1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  196,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr06,
    },
    {
        /* .name =  */                  "DispOfPrpsnPwrPercElecMax",
        /* .ComBitPosition =  */        41,
        /* .ComBitSize =  */            10,
        /* .ComHandleId =  */           COM_SID_DispOfPrpsnPwrPercElecMax,
        /* .RteHandleId =  */           RTE_SID_DispOfPrpsnPwrPercElecMax,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  42,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr11,
    },
    {
        /* .name =  */                  "DoorOpenerDrvrSts",
        /* .ComBitPosition =  */        63,
        /* .ComBitSize =  */            4,
        /* .ComHandleId =  */           COM_SID_DoorOpenerDrvrSts,
        /* .RteHandleId =  */           RTE_SID_DoorOpenerDrvrSts,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  44,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_CemBackBoneFr10,
    },
    {
        /* .name =  */                  "DstEstimdToEmptyForDrvgElec",
        /* .ComBitPosition =  */        209,
        /* .ComBitSize =  */            10,
        /* .ComHandleId =  */           COM_SID_DstEstimdToEmptyForDrvgElec,
        /* .RteHandleId =  */           RTE_SID_DstEstimdToEmptyForDrvgElec,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 33,
        /* .ComTimeoutFactor =  */      33,
        /* .ComUpdateBitPosition =  */  210,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr16,
    },
    {
        /* .name =  */                  "DstEstimdToEmptyForDrvgElecPred",
        /* .ComBitPosition =  */        121,
        /* .ComBitSize =  */            10,
        /* .ComHandleId =  */           COM_SID_DstEstimdToEmptyForDrvgElecPred,
        /* .RteHandleId =  */           RTE_SID_DstEstimdToEmptyForDrvgElecPred,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  122,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr17,
    },
    {
        /* .name =  */                  "DstTrvldHiResl",
        /* .ComBitPosition =  */        119,
        /* .ComBitSize =  */            8,
        /* .ComHandleId =  */           COM_SID_DstTrvldHiResl,
        /* .RteHandleId =  */           RTE_SID_DstTrvldHiResl,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  127,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_DimBackBoneFr07,
    },
    {
        /* .name =  */                  "EngSpdDispd",
        /* .ComBitPosition =  */        6,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_SID_EngSpdDispd,
        /* .RteHandleId =  */           RTE_SID_EngSpdDispd,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.5,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  7,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr11,
    },
    {
        /* .name =  */                  "EpbDrvrDisp",
        /* .ComBitPosition =  */        171,
        /* .ComBitSize =  */            4,
        /* .ComHandleId =  */           COM_SID_EpbDrvrDisp,
        /* .RteHandleId =  */           RTE_SID_EpbDrvrDisp,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  182,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr16,
    },
    {
        /* .name =  */                  "EpbDrvrDispSec",
        /* .ComBitPosition =  */        59,
        /* .ComBitSize =  */            4,
        /* .ComHandleId =  */           COM_SID_EpbDrvrDispSec,
        /* .RteHandleId =  */           RTE_SID_EpbDrvrDispSec,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  153,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BbmVcuBackBoneFr02,
    },
    {
        /* .name =  */                  "GearLvrIndcn",
        /* .ComBitPosition =  */        146,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_SID_GearLvrIndcn,
        /* .RteHandleId =  */           RTE_SID_GearLvrIndcn,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    7.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 10,
        /* .ComTimeoutFactor =  */      10,
        /* .ComUpdateBitPosition =  */  147,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr03,
    },
    {
        /* .name =  */                  "HvBattChrgnTiEstimd",
        /* .ComBitPosition =  */        10,
        /* .ComBitSize =  */            11,
        /* .ComHandleId =  */           COM_SID_HvBattChrgnTiEstimd,
        /* .RteHandleId =  */           RTE_SID_HvBattChrgnTiEstimd,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    2047.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 24,
        /* .ComTimeoutFactor =  */      24,
        /* .ComUpdateBitPosition =  */  11,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr20,
    },
    {
        /* .name =  */                  "HvBattIDc1",
        /* .ComBitPosition =  */        222,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_SID_HvBattIDc1,
        /* .RteHandleId =  */           RTE_SID_HvBattIDc1,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.1,
        /* .ComSignalOffset =  */       -1638,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 24,
        /* .ComTimeoutFactor =  */      24,
        /* .ComUpdateBitPosition =  */  223,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr03,
    },
    {
        /* .name =  */                  "HvBattUDc",
        /* .ComBitPosition =  */        239,
        /* .ComBitSize =  */            11,
        /* .ComHandleId =  */           COM_SID_HvBattUDc,
        /* .RteHandleId =  */           RTE_SID_HvBattUDc,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.25,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 24,
        /* .ComTimeoutFactor =  */      24,
        /* .ComUpdateBitPosition =  */  244,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr03,
    },
    {
        /* .name =  */                  "HvBattUDc800",
        /* .ComBitPosition =  */        59,
        /* .ComBitSize =  */            12,
        /* .ComHandleId =  */           COM_SID_HvBattUDc800,
        /* .RteHandleId =  */           RTE_SID_HvBattUDc800,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.25,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 30,
        /* .ComTimeoutFactor =  */      30,
        /* .ComUpdateBitPosition =  */  250,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr41,
    },
    {
        /* .name =  */                  "IndcrDisp",
        /* .ComBitPosition =  */        187,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_SID_IndcrDisp,
        /* .RteHandleId =  */           RTE_SID_IndcrDisp,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  189,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_CemBackBoneFr06,
    },
    {
        /* .name =  */                  "IsgIDc",
        /* .ComBitPosition =  */        157,
        /* .ComBitSize =  */            14,
        /* .ComHandleId =  */           COM_SID_IsgIDc,
        /* .RteHandleId =  */           RTE_SID_IsgIDc,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.1,
        /* .ComSignalOffset =  */       -818.8,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 30,
        /* .ComTimeoutFactor =  */      30,
        /* .ComUpdateBitPosition =  */  195,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr20,
    },
    {
        /* .name =  */                  "IsgUDc",
        /* .ComBitPosition =  */        176,
        /* .ComBitSize =  */            11,
        /* .ComHandleId =  */           COM_SID_IsgUDc,
        /* .RteHandleId =  */           RTE_SID_IsgUDc,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.25,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 30,
        /* .ComTimeoutFactor =  */      30,
        /* .ComUpdateBitPosition =  */  177,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr20,
    },
    {
        /* .name =  */                  "LVPwrSplyErrSts",
        /* .ComBitPosition =  */        246,
        /* .ComBitSize =  */            4,
        /* .ComHandleId =  */           COM_SID_LVPwrSplyErrSts,
        /* .RteHandleId =  */           RTE_SID_LVPwrSplyErrSts,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 30,
        /* .ComTimeoutFactor =  */      30,
        /* .ComUpdateBitPosition =  */  247,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_CemBackBoneFr06,
    },
    {
        /* .name =  */                  "LampReqByVehHld",
        /* .ComBitPosition =  */        6,
        /* .ComBitSize =  */            2,
        /* .ComHandleId =  */           COM_SID_LampReqByVehHld,
        /* .RteHandleId =  */           RTE_SID_LampReqByVehHld,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  7,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr04,
    },
    {
        /* .name =  */                  "MsgReqByHillDwnCtrl",
        /* .ComBitPosition =  */        23,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_SID_MsgReqByHillDwnCtrl,
        /* .RteHandleId =  */           RTE_SID_MsgReqByHillDwnCtrl,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  7,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr08,
    },
    {
        /* .name =  */                  "MvPwrSplyErrSts",
        /* .ComBitPosition =  */        240,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_SID_MvPwrSplyErrSts,
        /* .RteHandleId =  */           RTE_SID_MvPwrSplyErrSts,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  241,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr41,
    },
    {
        /* .name =  */                  "OnBdChrgrIAct",
        /* .ComBitPosition =  */        47,
        /* .ComBitSize =  */            12,
        /* .ComHandleId =  */           COM_SID_OnBdChrgrIAct,
        /* .RteHandleId =  */           RTE_SID_OnBdChrgrIAct,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.1,
        /* .ComSignalOffset =  */       -200,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 24,
        /* .ComTimeoutFactor =  */      24,
        /* .ComUpdateBitPosition =  */  167,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr30,
    },
    {
        /* .name =  */                  "OnBdChrgrSt",
        /* .ComBitPosition =  */        115,
        /* .ComBitSize =  */            4,
        /* .ComHandleId =  */           COM_SID_OnBdChrgrSt,
        /* .RteHandleId =  */           RTE_SID_OnBdChrgrSt,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 2,
        /* .ComTimeoutFactor =  */      2,
        /* .ComUpdateBitPosition =  */  105,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr20,
    },
    {
        /* .name =  */                  "OnBdChrgrUAct",
        /* .ComBitPosition =  */        50,
        /* .ComBitSize =  */            11,
        /* .ComHandleId =  */           COM_SID_OnBdChrgrUAct,
        /* .RteHandleId =  */           RTE_SID_OnBdChrgrUAct,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.25,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 24,
        /* .ComTimeoutFactor =  */      24,
        /* .ComUpdateBitPosition =  */  51,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr30,
    },
    {
        /* .name =  */                  "SetSpdForCrsCtrlFct",
        /* .ComBitPosition =  */        155,
        /* .ComBitSize =  */            12,
        /* .ComHandleId =  */           COM_SID_SetSpdForCrsCtrlFct,
        /* .RteHandleId =  */           RTE_SID_SetSpdForCrsCtrlFct,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.03125,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  156,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_DimBackBoneFr04,
    },
    {
        /* .name =  */                  "SteerErrReq",
        /* .ComBitPosition =  */        98,
        /* .ComBitSize =  */            3,
        /* .ComHandleId =  */           COM_SID_SteerErrReq,
        /* .RteHandleId =  */           RTE_SID_SteerErrReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    1.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  99,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr11,
    },
    {
        /* .name =  */                  "SysDirIndcnFailr",
        /* .ComBitPosition =  */        52,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_SID_SysDirIndcnFailr,
        /* .RteHandleId =  */           RTE_SID_SysDirIndcnFailr,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  53,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_CemBackBoneFr29,
    },
    {
        /* .name =  */                  "TrfcSideSetReq",
        /* .ComBitPosition =  */        225,
        /* .ComBitSize =  */            1,
        /* .ComHandleId =  */           COM_SID_TrfcSideSetReq,
        /* .RteHandleId =  */           RTE_SID_TrfcSideSetReq,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8,
        /* .ComSignalFactor =  */       1,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  224,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_IHUBackBoneFr08,
    },
    {
        /* .name =  */                  "WhlMotSysIdc",
        /* .ComBitPosition =  */        239,
        /* .ComBitSize =  */            14,
        /* .ComHandleId =  */           COM_SID_WhlMotSysIdc,
        /* .RteHandleId =  */           RTE_SID_WhlMotSysIdc,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.1,
        /* .ComSignalOffset =  */       -818.8,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 30,
        /* .ComTimeoutFactor =  */      30,
        /* .ComUpdateBitPosition =  */  215,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr00,
    },
    {
        /* .name =  */                  "WhlMotSysUdc",
        /* .ComBitPosition =  */        135,
        /* .ComBitSize =  */            11,
        /* .ComHandleId =  */           COM_SID_WhlMotSysUdc,
        /* .RteHandleId =  */           RTE_SID_WhlMotSysUdc,
        /* .ComSignalEndianess =  */    COM_BIG_ENDIAN,
        /* .ComSignalInitValue =  */    0.00,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT16,
        /* .ComSignalFactor =  */       0.25,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 30,
        /* .ComTimeoutFactor =  */      30,
        /* .ComUpdateBitPosition =  */  21,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ false,
        /* .ComGroupSignal =  */        nullptr,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr22,
    },
    {
        /* .name =  */                  "AsyHandsOffIndcr",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_SID_AsyHandsOffIndcr,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 13,
        /* .ComTimeoutFactor =  */      13,
        /* .ComUpdateBitPosition =  */  75,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        AsyHandsOffIndcr_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_AsdmBackBoneFr10,
    },
    {
        /* .name =  */                  "BrkAndAbsWarnIndcnReq",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_SID_BrkAndAbsWarnIndcnReq,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 30,
        /* .ComTimeoutFactor =  */      30,
        /* .ComUpdateBitPosition =  */  39,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        BrkAndAbsWarnIndcnReq_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr39,
    },
    {
        /* .name =  */                  "DrvModEscOff",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            13,
        /* .ComHandleId =  */           COM_SID_DrvModEscOff,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  5,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        DrvModEscOff_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr39,
    },
    {
        /* .name =  */                  "DrvrPrsntSts",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            16,
        /* .ComHandleId =  */           COM_SID_DrvrPrsntSts,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  87,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        DrvrPrsntSts_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_CemBackBoneFr03,
    },
    {
        /* .name =  */                  "EPWISt",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            8,
        /* .ComHandleId =  */           COM_SID_EPWISt,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  22,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        EPWISt_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr04,
    },
    {
        /* .name =  */                  "EpbLampReq",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            14,
        /* .ComHandleId =  */           COM_SID_EpbLampReq,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  22,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        EpbLampReq_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr39,
    },
    {
        /* .name =  */                  "EpbLampReqSec",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            16,
        /* .ComHandleId =  */           COM_SID_EpbLampReqSec,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  16,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        EpbLampReqSec_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BbmBackBoneFr04,
    },
    {
        /* .name =  */                  "EscSt",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            15,
        /* .ComHandleId =  */           COM_SID_EscSt,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  71,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        EscSt_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr03,
    },
    {
        /* .name =  */                  "EscWarnIndcnReq",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            14,
        /* .ComHandleId =  */           COM_SID_EscWarnIndcnReq,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 30,
        /* .ComTimeoutFactor =  */      30,
        /* .ComUpdateBitPosition =  */  6,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        EscWarnIndcnReq_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr08,
    },
    {
        /* .name =  */                  "ExtrLtgSts",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            60,
        /* .ComHandleId =  */           COM_SID_ExtrLtgSts,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  4,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        ExtrLtgSts_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_CemBackBoneFr02,
    },
    {
        /* .name =  */                  "PitchAgGlb",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            18,
        /* .ComHandleId =  */           COM_SID_PitchAgGlb,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  69,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        PitchAgGlb_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr04,
    },
    {
        /* .name =  */                  "PosnFromSatlt",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            216,
        /* .ComHandleId =  */           COM_SID_PosnFromSatlt,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 9,
        /* .ComTimeoutFactor =  */      9,
        /* .ComUpdateBitPosition =  */  223,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        PosnFromSatlt_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_VgmBackBoneFr02,
    },
    {
        /* .name =  */                  "PtTqAtWhlFrntAct",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            63,
        /* .ComHandleId =  */           COM_SID_PtTqAtWhlFrntAct,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  184,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        PtTqAtWhlFrntAct_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr10,
    },
    {
        /* .name =  */                  "PtTqAtWhlReAct",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            63,
        /* .ComHandleId =  */           COM_SID_PtTqAtWhlReAct,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  248,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        PtTqAtWhlReAct_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr10,
    },
    {
        /* .name =  */                  "RoadIncln",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            18,
        /* .ComHandleId =  */           COM_SID_RoadIncln,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  125,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        RoadIncln_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr00,
    },
    {
        /* .name =  */                  "RollAgGlb",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            18,
        /* .ComHandleId =  */           COM_SID_RollAgGlb,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  162,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        RollAgGlb_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr13,
    },
    {
        /* .name =  */                  "SecPwrSrcUloWarn",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            14,
        /* .ComHandleId =  */           COM_SID_SecPwrSrcUloWarn,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  57,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        SecPwrSrcUloWarn_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BbmVcuBackBoneFr05,
    },
    {
        /* .name =  */                  "SteerActReGroup",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            50,
        /* .ComHandleId =  */           COM_SID_SteerActReGroup,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 10,
        /* .ComTimeoutFactor =  */      10,
        /* .ComUpdateBitPosition =  */  55,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        SteerActReGroup_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr16,
    },
    {
        /* .name =  */                  "SteerWhlSnsr",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            43,
        /* .ComHandleId =  */           COM_SID_SteerWhlSnsr,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  111,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        SteerWhlSnsr_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr02,
    },
    {
        /* .name =  */                  "SuspPosnVertLe1",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            44,
        /* .ComHandleId =  */           COM_SID_SuspPosnVertLe1,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  202,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        SuspPosnVertLe1_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr18,
    },
    {
        /* .name =  */                  "SuspPosnVertRi1",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            44,
        /* .ComHandleId =  */           COM_SID_SuspPosnVertRi1,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  111,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        SuspPosnVertRi1_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr11,
    },
    {
        /* .name =  */                  "TrsmParkLockd",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            14,
        /* .ComHandleId =  */           COM_SID_TrsmParkLockd,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 20,
        /* .ComTimeoutFactor =  */      20,
        /* .ComUpdateBitPosition =  */  166,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        TrsmParkLockd_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_VddmBackBoneFr18,
    },
    {
        /* .name =  */                  "ULoWarn",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            14,
        /* .ComHandleId =  */           COM_SID_ULoWarn,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 60,
        /* .ComTimeoutFactor =  */      60,
        /* .ComUpdateBitPosition =  */  238,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        ULoWarn_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_CemBackBoneFr08,
    },
    {
        /* .name =  */                  "VehModMngtGlbSafe1",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            39,
        /* .ComHandleId =  */           COM_SID_VehModMngtGlbSafe1,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 5,
        /* .ComTimeoutFactor =  */      5,
        /* .ComUpdateBitPosition =  */  104,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        VehModMngtGlbSafe1_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_CemBackBoneFr02,
    },
    {
        /* .name =  */                  "VehSpdAvgIndcd",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            11,
        /* .ComHandleId =  */           COM_SID_VehSpdAvgIndcd,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 40,
        /* .ComTimeoutFactor =  */      40,
        /* .ComUpdateBitPosition =  */  92,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        VehSpdAvgIndcd_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_DimBackBoneFr08,
    },
    {
        /* .name =  */                  "VehSpdLgt",
        /* .ComBitPosition =  */        0,
        /* .ComBitSize =  */            29,
        /* .ComHandleId =  */           COM_SID_VehSpdLgt,
        /* .RteHandleId =  */           0,
        /* .ComSignalEndianess =  */    COM_OPAQUE,
        /* .ComSignalInitValue =  */    0.0,
        /* .ComSignalType =  */         COM_SIGNAL_TYPE_UINT8_N,
        /* .ComSignalFactor =  */       0,
        /* .ComSignalOffset =  */       0,
        /* .Com_Arc_EOL =  */           false,
        /* .ComFirstTimeoutFactor =  */ 6,
        /* .ComTimeoutFactor =  */      6,
        /* .ComUpdateBitPosition =  */  175,
        /* .ComSignalArcUseUpdateBit =  */true,
        /* .Com_Arc_IsSignalGroup =  */ true,
        /* .ComGroupSignal =  */        VehSpdLgt_GrpSignalRefs,
        /* .ComFrameHandleId =  */      COM_FID_BcmVddmBackBoneFr06,
    },
};

static const ComSignal_type * const AsdmBackBoneFr10_SignalRefs[] = {
    &ComSignal[ COM_SID_AsyHandsOffIndcr ],
    nullptr
};

static const ComSignal_type * const AsdmBackBoneFr11_SignalRefs[] = {
    &ComSignal[ COM_SID_AsyALgtIndcr ],
    nullptr
};

static const ComSignal_type * const BbmBackBoneFr04_SignalRefs[] = {
    &ComSignal[ COM_SID_BrkSysWarnIndcnReqSec ],
    &ComSignal[ COM_SID_EpbLampReqSec ],
    nullptr
};

static const ComSignal_type * const BbmVcuBackBoneFr02_SignalRefs[] = {
    &ComSignal[ COM_SID_EpbDrvrDispSec ],
    nullptr
};

static const ComSignal_type * const BbmVcuBackBoneFr05_SignalRefs[] = {
    &ComSignal[ COM_SID_SecPwrSrcUloWarn ],
    nullptr
};

static const ComSignal_type * const BcmVddmBackBoneFr00_SignalRefs[] = {
    &ComSignal[ COM_SID_RoadIncln ],
    nullptr
};

static const ComSignal_type * const BcmVddmBackBoneFr03_SignalRefs[] = {
    &ComSignal[ COM_SID_EscSt ],
    nullptr
};

static const ComSignal_type * const BcmVddmBackBoneFr04_SignalRefs[] = {
    &ComSignal[ COM_SID_LampReqByVehHld ],
    &ComSignal[ COM_SID_EPWISt ],
    &ComSignal[ COM_SID_PitchAgGlb ],
    nullptr
};

static const ComSignal_type * const BcmVddmBackBoneFr06_SignalRefs[] = {
    &ComSignal[ COM_SID_VehSpdLgt ],
    nullptr
};

static const ComSignal_type * const BcmVddmBackBoneFr08_SignalRefs[] = {
    &ComSignal[ COM_SID_MsgReqByHillDwnCtrl ],
    &ComSignal[ COM_SID_EscWarnIndcnReq ],
    nullptr
};

static const ComSignal_type * const BcmVddmBackBoneFr13_SignalRefs[] = {
    &ComSignal[ COM_SID_RollAgGlb ],
    nullptr
};

static const ComSignal_type * const BcmVddmBackBoneFr16_SignalRefs[] = {
    &ComSignal[ COM_SID_EpbDrvrDisp ],
    nullptr
};

static const ComSignal_type * const BcmVddmBackBoneFr39_SignalRefs[] = {
    &ComSignal[ COM_SID_BrkFldLvl ],
    &ComSignal[ COM_SID_BrkMsgForHybWarnReq ],
    &ComSignal[ COM_SID_BrkMsgForLoVacReqd ],
    &ComSignal[ COM_SID_BrkMsgWarnReq ],
    &ComSignal[ COM_SID_BrkRelsWarnReq ],
    &ComSignal[ COM_SID_BrkSysWarnIndcnReq ],
    &ComSignal[ COM_SID_BrkAndAbsWarnIndcnReq ],
    &ComSignal[ COM_SID_DrvModEscOff ],
    &ComSignal[ COM_SID_EpbLampReq ],
    nullptr
};

static const ComSignal_type * const CemBackBoneFr02_SignalRefs[] = {
    &ComSignal[ COM_SID_ExtrLtgSts ],
    &ComSignal[ COM_SID_VehModMngtGlbSafe1 ],
    nullptr
};

static const ComSignal_type * const CemBackBoneFr03_SignalRefs[] = {
    &ComSignal[ COM_SID_DrvrPrsntSts ],
    nullptr
};

static const ComSignal_type * const CemBackBoneFr06_SignalRefs[] = {
    &ComSignal[ COM_SID_IndcrDisp ],
    &ComSignal[ COM_SID_LVPwrSplyErrSts ],
    nullptr
};

static const ComSignal_type * const CemBackBoneFr08_SignalRefs[] = {
    &ComSignal[ COM_SID_ULoWarn ],
    nullptr
};

static const ComSignal_type * const CemBackBoneFr10_SignalRefs[] = {
    &ComSignal[ COM_SID_DoorOpenerDrvrSts ],
    nullptr
};

static const ComSignal_type * const CemBackBoneFr26_SignalRefs[] = {
    &ComSignal[ COM_SID_ChrgnLtgSts ],
    nullptr
};

static const ComSignal_type * const CemBackBoneFr29_SignalRefs[] = {
    &ComSignal[ COM_SID_SysDirIndcnFailr ],
    nullptr
};

static const ComSignal_type * const DimBackBoneFr04_SignalRefs[] = {
    &ComSignal[ COM_SID_SetSpdForCrsCtrlFct ],
    nullptr
};

static const ComSignal_type * const DimBackBoneFr07_SignalRefs[] = {
    &ComSignal[ COM_SID_DstTrvldHiResl ],
    nullptr
};

static const ComSignal_type * const DimBackBoneFr08_SignalRefs[] = {
    &ComSignal[ COM_SID_VehSpdAvgIndcd ],
    nullptr
};

static const ComSignal_type * const IHUBackBoneFr08_SignalRefs[] = {
    &ComSignal[ COM_SID_TrfcSideSetReq ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr00_SignalRefs[] = {
    &ComSignal[ COM_SID_CrsCtrlOvrdn ],
    &ComSignal[ COM_SID_CrsCtrlrMsg ],
    &ComSignal[ COM_SID_WhlMotSysIdc ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr02_SignalRefs[] = {
    &ComSignal[ COM_SID_CrsCtrlrSts ],
    &ComSignal[ COM_SID_SteerWhlSnsr ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr03_SignalRefs[] = {
    &ComSignal[ COM_SID_AdjSpdLimnSts ],
    &ComSignal[ COM_SID_GearLvrIndcn ],
    &ComSignal[ COM_SID_HvBattIDc1 ],
    &ComSignal[ COM_SID_HvBattUDc ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr06_SignalRefs[] = {
    &ComSignal[ COM_SID_DispHvBattLvlOfChrg ],
    &ComSignal[ COM_SID_DispOfPrpsnMod ],
    &ComSignal[ COM_SID_DispOfPrpsnPwrPercAct ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr08_SignalRefs[] = {
    &ComSignal[ COM_SID_DispBattEgyOut ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr10_SignalRefs[] = {
    &ComSignal[ COM_SID_PtTqAtWhlFrntAct ],
    &ComSignal[ COM_SID_PtTqAtWhlReAct ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr11_SignalRefs[] = {
    &ComSignal[ COM_SID_DispOfBrkPwrPercRgnMin ],
    &ComSignal[ COM_SID_DispOfPrpsnPwrPercElecMax ],
    &ComSignal[ COM_SID_EngSpdDispd ],
    &ComSignal[ COM_SID_SteerErrReq ],
    &ComSignal[ COM_SID_SuspPosnVertRi1 ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr16_SignalRefs[] = {
    &ComSignal[ COM_SID_ActvRollBarSts ],
    &ComSignal[ COM_SID_DstEstimdToEmptyForDrvgElec ],
    &ComSignal[ COM_SID_SteerActReGroup ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr17_SignalRefs[] = {
    &ComSignal[ COM_SID_DstEstimdToEmptyForDrvgElecPred ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr18_SignalRefs[] = {
    &ComSignal[ COM_SID_DispBattEgyIn ],
    &ComSignal[ COM_SID_SuspPosnVertLe1 ],
    &ComSignal[ COM_SID_TrsmParkLockd ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr20_SignalRefs[] = {
    &ComSignal[ COM_SID_DCChrgSt ],
    &ComSignal[ COM_SID_HvBattChrgnTiEstimd ],
    &ComSignal[ COM_SID_IsgIDc ],
    &ComSignal[ COM_SID_IsgUDc ],
    &ComSignal[ COM_SID_OnBdChrgrSt ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr22_SignalRefs[] = {
    &ComSignal[ COM_SID_WhlMotSysUdc ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr30_SignalRefs[] = {
    &ComSignal[ COM_SID_OnBdChrgrIAct ],
    &ComSignal[ COM_SID_OnBdChrgrUAct ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr39_SignalRefs[] = {
    &ComSignal[ COM_SID_ChrgnSpd ],
    nullptr
};

static const ComSignal_type * const VddmBackBoneFr41_SignalRefs[] = {
    &ComSignal[ COM_SID_HvBattUDc800 ],
    &ComSignal[ COM_SID_MvPwrSplyErrSts ],
    nullptr
};

static const ComSignal_type * const VgmBackBoneFr02_SignalRefs[] = {
    &ComSignal[ COM_SID_PosnFromSatlt ],
    nullptr
};

static const ComFrFrame_type ComFrFrame[] = {
    {
        /* .name =  */                  "AsdmBackBoneFr10",
        /* .ComHandleId =  */           COM_FID_AsdmBackBoneFr10,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             32,
        /* .ComBaseCycle =  */          3,
        /* .ComCycleRepetition =  */    8,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          AsdmBackBoneFr10_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "AsdmBackBoneFr11",
        /* .ComHandleId =  */           COM_FID_AsdmBackBoneFr11,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             32,
        /* .ComBaseCycle =  */          4,
        /* .ComCycleRepetition =  */    16,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          AsdmBackBoneFr11_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BbmBackBoneFr04",
        /* .ComHandleId =  */           COM_FID_BbmBackBoneFr04,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             7,
        /* .ComBaseCycle =  */          8,
        /* .ComCycleRepetition =  */    64,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BbmBackBoneFr04_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BbmVcuBackBoneFr02",
        /* .ComHandleId =  */           COM_FID_BbmVcuBackBoneFr02,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             7,
        /* .ComBaseCycle =  */          2,
        /* .ComCycleRepetition =  */    4,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BbmVcuBackBoneFr02_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BbmVcuBackBoneFr05",
        /* .ComHandleId =  */           COM_FID_BbmVcuBackBoneFr05,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             7,
        /* .ComBaseCycle =  */          1,
        /* .ComCycleRepetition =  */    2,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BbmVcuBackBoneFr05_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BcmVddmBackBoneFr00",
        /* .ComHandleId =  */           COM_FID_BcmVddmBackBoneFr00,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             55,
        /* .ComBaseCycle =  */          0,
        /* .ComCycleRepetition =  */    1,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BcmVddmBackBoneFr00_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BcmVddmBackBoneFr03",
        /* .ComHandleId =  */           COM_FID_BcmVddmBackBoneFr03,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             56,
        /* .ComBaseCycle =  */          1,
        /* .ComCycleRepetition =  */    2,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BcmVddmBackBoneFr03_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BcmVddmBackBoneFr04",
        /* .ComHandleId =  */           COM_FID_BcmVddmBackBoneFr04,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             57,
        /* .ComBaseCycle =  */          7,
        /* .ComCycleRepetition =  */    32,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BcmVddmBackBoneFr04_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BcmVddmBackBoneFr06",
        /* .ComHandleId =  */           COM_FID_BcmVddmBackBoneFr06,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             57,
        /* .ComBaseCycle =  */          0,
        /* .ComCycleRepetition =  */    4,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BcmVddmBackBoneFr06_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BcmVddmBackBoneFr08",
        /* .ComHandleId =  */           COM_FID_BcmVddmBackBoneFr08,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             57,
        /* .ComBaseCycle =  */          5,
        /* .ComCycleRepetition =  */    8,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BcmVddmBackBoneFr08_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BcmVddmBackBoneFr13",
        /* .ComHandleId =  */           COM_FID_BcmVddmBackBoneFr13,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             57,
        /* .ComBaseCycle =  */          2,
        /* .ComCycleRepetition =  */    4,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BcmVddmBackBoneFr13_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BcmVddmBackBoneFr16",
        /* .ComHandleId =  */           COM_FID_BcmVddmBackBoneFr16,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             57,
        /* .ComBaseCycle =  */          1,
        /* .ComCycleRepetition =  */    8,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BcmVddmBackBoneFr16_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "BcmVddmBackBoneFr39",
        /* .ComHandleId =  */           COM_FID_BcmVddmBackBoneFr39,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             57,
        /* .ComBaseCycle =  */          23,
        /* .ComCycleRepetition =  */    64,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          BcmVddmBackBoneFr39_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "CemBackBoneFr02",
        /* .ComHandleId =  */           COM_FID_CemBackBoneFr02,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             36,
        /* .ComBaseCycle =  */          0,
        /* .ComCycleRepetition =  */    1,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          CemBackBoneFr02_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "CemBackBoneFr03",
        /* .ComHandleId =  */           COM_FID_CemBackBoneFr03,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             37,
        /* .ComBaseCycle =  */          0,
        /* .ComCycleRepetition =  */    2,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          CemBackBoneFr03_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "CemBackBoneFr06",
        /* .ComHandleId =  */           COM_FID_CemBackBoneFr06,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             8,
        /* .ComBaseCycle =  */          1,
        /* .ComCycleRepetition =  */    4,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          CemBackBoneFr06_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "CemBackBoneFr08",
        /* .ComHandleId =  */           COM_FID_CemBackBoneFr08,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             39,
        /* .ComBaseCycle =  */          2,
        /* .ComCycleRepetition =  */    8,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          CemBackBoneFr08_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "CemBackBoneFr10",
        /* .ComHandleId =  */           COM_FID_CemBackBoneFr10,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             39,
        /* .ComBaseCycle =  */          4,
        /* .ComCycleRepetition =  */    8,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          CemBackBoneFr10_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "CemBackBoneFr26",
        /* .ComHandleId =  */           COM_FID_CemBackBoneFr26,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             39,
        /* .ComBaseCycle =  */          14,
        /* .ComCycleRepetition =  */    16,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          CemBackBoneFr26_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "CemBackBoneFr29",
        /* .ComHandleId =  */           COM_FID_CemBackBoneFr29,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             38,
        /* .ComBaseCycle =  */          40,
        /* .ComCycleRepetition =  */    64,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          CemBackBoneFr29_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "DimBackBoneFr04",
        /* .ComHandleId =  */           COM_FID_DimBackBoneFr04,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             17,
        /* .ComBaseCycle =  */          1,
        /* .ComCycleRepetition =  */    2,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          DimBackBoneFr04_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "DimBackBoneFr07",
        /* .ComHandleId =  */           COM_FID_DimBackBoneFr07,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             16,
        /* .ComBaseCycle =  */          0,
        /* .ComCycleRepetition =  */    8,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          DimBackBoneFr07_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "DimBackBoneFr08",
        /* .ComHandleId =  */           COM_FID_DimBackBoneFr08,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             16,
        /* .ComBaseCycle =  */          12,
        /* .ComCycleRepetition =  */    64,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          DimBackBoneFr08_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "IHUBackBoneFr08",
        /* .ComHandleId =  */           COM_FID_IHUBackBoneFr08,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             27,
        /* .ComBaseCycle =  */          6,
        /* .ComCycleRepetition =  */    16,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          IHUBackBoneFr08_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr00",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr00,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             46,
        /* .ComBaseCycle =  */          0,
        /* .ComCycleRepetition =  */    1,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr00_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr02",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr02,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             47,
        /* .ComBaseCycle =  */          0,
        /* .ComCycleRepetition =  */    1,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr02_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr03",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr03,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             50,
        /* .ComBaseCycle =  */          0,
        /* .ComCycleRepetition =  */    2,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr03_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr06",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr06,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             48,
        /* .ComBaseCycle =  */          1,
        /* .ComCycleRepetition =  */    4,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr06_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr08",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr08,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             48,
        /* .ComBaseCycle =  */          2,
        /* .ComCycleRepetition =  */    8,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr08_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr10",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr10,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             50,
        /* .ComBaseCycle =  */          1,
        /* .ComCycleRepetition =  */    2,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr10_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr11",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr11,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             2,
        /* .ComBaseCycle =  */          1,
        /* .ComCycleRepetition =  */    4,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr11_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr16",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr16,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             48,
        /* .ComBaseCycle =  */          6,
        /* .ComCycleRepetition =  */    8,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr16_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr17",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr17,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             49,
        /* .ComBaseCycle =  */          6,
        /* .ComCycleRepetition =  */    32,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr17_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr18",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr18,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             48,
        /* .ComBaseCycle =  */          0,
        /* .ComCycleRepetition =  */    4,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr18_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr20",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr20,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             49,
        /* .ComBaseCycle =  */          4,
        /* .ComCycleRepetition =  */    16,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr20_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr22",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr22,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             48,
        /* .ComBaseCycle =  */          7,
        /* .ComCycleRepetition =  */    8,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr22_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr30",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr30,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             49,
        /* .ComBaseCycle =  */          15,
        /* .ComCycleRepetition =  */    32,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr30_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr39",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr39,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             49,
        /* .ComBaseCycle =  */          27,
        /* .ComCycleRepetition =  */    64,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr39_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VddmBackBoneFr41",
        /* .ComHandleId =  */           COM_FID_VddmBackBoneFr41,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             49,
        /* .ComBaseCycle =  */          58,
        /* .ComCycleRepetition =  */    64,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VddmBackBoneFr41_SignalRefs,
        /* .Com_Arc_EOL =  */           false,
    },
    {
        /* .name =  */                  "VgmBackBoneFr02",
        /* .ComHandleId =  */           COM_FID_VgmBackBoneFr02,
        /* .ComByteOrder =  */          COM_BIG_ENDIAN,
        /* .ComSlotId =  */             42,
        /* .ComBaseCycle =  */          0,
        /* .ComCycleRepetition =  */    2,
        /* .ComNumberPdusInFrame =  */  1,
        /* .ComLSduLength =  */         32,
        /* .ComChannel =  */            FR_CHANNEL_A,
        /* .ComSignalRef =  */          VgmBackBoneFr02_SignalRefs,
        /* .Com_Arc_EOL =  */           true,
    },
};

const Com_ConfigType ComConfig = {
    /* .ComSignal =  */             ComSignal,
    /* .ComGroupSignal =  */        ComGroupSignal,
    /* .ComFrFrame =  */            ComFrFrame,
    /* .RteComSignalIdMap =  */     RteComSignalIdMap,
};

static Com_Arc_Signal_type Com_Arc_Signal[] = {
    { // signal ActvRollBarSts
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal AdjSpdLimnSts
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal AsyALgtIndcr
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal BrkFldLvl
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal BrkMsgForHybWarnReq
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal BrkMsgForLoVacReqd
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal BrkMsgWarnReq
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal BrkRelsWarnReq
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal BrkSysWarnIndcnReq
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal BrkSysWarnIndcnReqSec
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal ChrgnLtgSts
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal ChrgnSpd
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal CrsCtrlOvrdn
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal CrsCtrlrMsg
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal CrsCtrlrSts
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DCChrgSt
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DispBattEgyIn
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DispBattEgyOut
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DispHvBattLvlOfChrg
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DispOfBrkPwrPercRgnMin
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DispOfPrpsnMod
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DispOfPrpsnPwrPercAct
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DispOfPrpsnPwrPercElecMax
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DoorOpenerDrvrSts
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DstEstimdToEmptyForDrvgElec
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DstEstimdToEmptyForDrvgElecPred
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal DstTrvldHiResl
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal EngSpdDispd
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal EpbDrvrDisp
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal EpbDrvrDispSec
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal GearLvrIndcn
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal HvBattChrgnTiEstimd
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal HvBattIDc1
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal HvBattUDc
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal HvBattUDc800
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal IndcrDisp
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal IsgIDc
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal IsgUDc
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal LVPwrSplyErrSts
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal LampReqByVehHld
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal MsgReqByHillDwnCtrl
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal MvPwrSplyErrSts
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal OnBdChrgrIAct
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal OnBdChrgrSt
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal OnBdChrgrUAct
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal SetSpdForCrsCtrlFct
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal SteerErrReq
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal SysDirIndcnFailr
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal TrfcSideSetReq
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal WhlMotSysIdc
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal WhlMotSysUdc
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group AsyHandsOffIndcr
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group BrkAndAbsWarnIndcnReq
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group DrvModEscOff
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group DrvrPrsntSts
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group EPWISt
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group EpbLampReq
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group EpbLampReqSec
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group EscSt
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group EscWarnIndcnReq
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group ExtrLtgSts
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group PitchAgGlb
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group PosnFromSatlt
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group PtTqAtWhlFrntAct
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group PtTqAtWhlReAct
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group RoadIncln
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group RollAgGlb
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group SecPwrSrcUloWarn
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group SteerActReGroup
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group SteerWhlSnsr
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group SuspPosnVertLe1
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group SuspPosnVertRi1
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group TrsmParkLockd
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group ULoWarn
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group VehModMngtGlbSafe1
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group VehSpdAvgIndcd
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
    { // signal group VehSpdLgt
        /* .Com_Arc_DeadlineCounter =  */0,
        /* .ComSignalTimeouted =  */    false
    },
};

const Com_Arc_Config_type Com_Arc_Config = {
    /* .ComSignal =  */             Com_Arc_Signal
};

static const ComFrFrame_type * const IdCycle_2_FrameRefs[] = {
    nullptr,// 0
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 1
    nullptr,// 2
    nullptr,// 3
    nullptr,// 4
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 5
    nullptr,// 6
    nullptr,// 7
    nullptr,// 8
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 9
    nullptr,// 10
    nullptr,// 11
    nullptr,// 12
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 13
    nullptr,// 14
    nullptr,// 15
    nullptr,// 16
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 17
    nullptr,// 18
    nullptr,// 19
    nullptr,// 20
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 21
    nullptr,// 22
    nullptr,// 23
    nullptr,// 24
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 25
    nullptr,// 26
    nullptr,// 27
    nullptr,// 28
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 29
    nullptr,// 30
    nullptr,// 31
    nullptr,// 32
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 33
    nullptr,// 34
    nullptr,// 35
    nullptr,// 36
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 37
    nullptr,// 38
    nullptr,// 39
    nullptr,// 40
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 41
    nullptr,// 42
    nullptr,// 43
    nullptr,// 44
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 45
    nullptr,// 46
    nullptr,// 47
    nullptr,// 48
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 49
    nullptr,// 50
    nullptr,// 51
    nullptr,// 52
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 53
    nullptr,// 54
    nullptr,// 55
    nullptr,// 56
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 57
    nullptr,// 58
    nullptr,// 59
    nullptr,// 60
    &ComFrFrame[ COM_FID_VddmBackBoneFr11 ],// 61
    nullptr,// 62
    nullptr,// 63
};

static const ComFrFrame_type * const IdCycle_7_FrameRefs[] = {
    nullptr,// 0
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 1
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 2
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 3
    nullptr,// 4
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 5
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 6
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 7
    &ComFrFrame[ COM_FID_BbmBackBoneFr04 ],// 8
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 9
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 10
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 11
    nullptr,// 12
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 13
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 14
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 15
    nullptr,// 16
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 17
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 18
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 19
    nullptr,// 20
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 21
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 22
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 23
    nullptr,// 24
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 25
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 26
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 27
    nullptr,// 28
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 29
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 30
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 31
    nullptr,// 32
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 33
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 34
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 35
    nullptr,// 36
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 37
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 38
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 39
    nullptr,// 40
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 41
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 42
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 43
    nullptr,// 44
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 45
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 46
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 47
    nullptr,// 48
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 49
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 50
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 51
    nullptr,// 52
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 53
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 54
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 55
    nullptr,// 56
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 57
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 58
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 59
    nullptr,// 60
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 61
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr02 ],// 62
    &ComFrFrame[ COM_FID_BbmVcuBackBoneFr05 ],// 63
};

static const ComFrFrame_type * const IdCycle_8_FrameRefs[] = {
    nullptr,// 0
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 1
    nullptr,// 2
    nullptr,// 3
    nullptr,// 4
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 5
    nullptr,// 6
    nullptr,// 7
    nullptr,// 8
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 9
    nullptr,// 10
    nullptr,// 11
    nullptr,// 12
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 13
    nullptr,// 14
    nullptr,// 15
    nullptr,// 16
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 17
    nullptr,// 18
    nullptr,// 19
    nullptr,// 20
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 21
    nullptr,// 22
    nullptr,// 23
    nullptr,// 24
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 25
    nullptr,// 26
    nullptr,// 27
    nullptr,// 28
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 29
    nullptr,// 30
    nullptr,// 31
    nullptr,// 32
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 33
    nullptr,// 34
    nullptr,// 35
    nullptr,// 36
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 37
    nullptr,// 38
    nullptr,// 39
    nullptr,// 40
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 41
    nullptr,// 42
    nullptr,// 43
    nullptr,// 44
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 45
    nullptr,// 46
    nullptr,// 47
    nullptr,// 48
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 49
    nullptr,// 50
    nullptr,// 51
    nullptr,// 52
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 53
    nullptr,// 54
    nullptr,// 55
    nullptr,// 56
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 57
    nullptr,// 58
    nullptr,// 59
    nullptr,// 60
    &ComFrFrame[ COM_FID_CemBackBoneFr06 ],// 61
    nullptr,// 62
    nullptr,// 63
};

static const ComFrFrame_type * const IdCycle_16_FrameRefs[] = {
    &ComFrFrame[ COM_FID_DimBackBoneFr07 ],// 0
    nullptr,// 1
    nullptr,// 2
    nullptr,// 3
    nullptr,// 4
    nullptr,// 5
    nullptr,// 6
    nullptr,// 7
    &ComFrFrame[ COM_FID_DimBackBoneFr07 ],// 8
    nullptr,// 9
    nullptr,// 10
    nullptr,// 11
    &ComFrFrame[ COM_FID_DimBackBoneFr08 ],// 12
    nullptr,// 13
    nullptr,// 14
    nullptr,// 15
    &ComFrFrame[ COM_FID_DimBackBoneFr07 ],// 16
    nullptr,// 17
    nullptr,// 18
    nullptr,// 19
    nullptr,// 20
    nullptr,// 21
    nullptr,// 22
    nullptr,// 23
    &ComFrFrame[ COM_FID_DimBackBoneFr07 ],// 24
    nullptr,// 25
    nullptr,// 26
    nullptr,// 27
    nullptr,// 28
    nullptr,// 29
    nullptr,// 30
    nullptr,// 31
    &ComFrFrame[ COM_FID_DimBackBoneFr07 ],// 32
    nullptr,// 33
    nullptr,// 34
    nullptr,// 35
    nullptr,// 36
    nullptr,// 37
    nullptr,// 38
    nullptr,// 39
    &ComFrFrame[ COM_FID_DimBackBoneFr07 ],// 40
    nullptr,// 41
    nullptr,// 42
    nullptr,// 43
    nullptr,// 44
    nullptr,// 45
    nullptr,// 46
    nullptr,// 47
    &ComFrFrame[ COM_FID_DimBackBoneFr07 ],// 48
    nullptr,// 49
    nullptr,// 50
    nullptr,// 51
    nullptr,// 52
    nullptr,// 53
    nullptr,// 54
    nullptr,// 55
    &ComFrFrame[ COM_FID_DimBackBoneFr07 ],// 56
    nullptr,// 57
    nullptr,// 58
    nullptr,// 59
    nullptr,// 60
    nullptr,// 61
    nullptr,// 62
    nullptr,// 63
};

static const ComFrFrame_type * const IdCycle_17_FrameRefs[] = {
    nullptr,// 0
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 1
    nullptr,// 2
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 3
    nullptr,// 4
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 5
    nullptr,// 6
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 7
    nullptr,// 8
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 9
    nullptr,// 10
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 11
    nullptr,// 12
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 13
    nullptr,// 14
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 15
    nullptr,// 16
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 17
    nullptr,// 18
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 19
    nullptr,// 20
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 21
    nullptr,// 22
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 23
    nullptr,// 24
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 25
    nullptr,// 26
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 27
    nullptr,// 28
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 29
    nullptr,// 30
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 31
    nullptr,// 32
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 33
    nullptr,// 34
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 35
    nullptr,// 36
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 37
    nullptr,// 38
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 39
    nullptr,// 40
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 41
    nullptr,// 42
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 43
    nullptr,// 44
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 45
    nullptr,// 46
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 47
    nullptr,// 48
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 49
    nullptr,// 50
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 51
    nullptr,// 52
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 53
    nullptr,// 54
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 55
    nullptr,// 56
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 57
    nullptr,// 58
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 59
    nullptr,// 60
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 61
    nullptr,// 62
    &ComFrFrame[ COM_FID_DimBackBoneFr04 ],// 63
};

static const ComFrFrame_type * const IdCycle_27_FrameRefs[] = {
    nullptr,// 0
    nullptr,// 1
    nullptr,// 2
    nullptr,// 3
    nullptr,// 4
    nullptr,// 5
    &ComFrFrame[ COM_FID_IHUBackBoneFr08 ],// 6
    nullptr,// 7
    nullptr,// 8
    nullptr,// 9
    nullptr,// 10
    nullptr,// 11
    nullptr,// 12
    nullptr,// 13
    nullptr,// 14
    nullptr,// 15
    nullptr,// 16
    nullptr,// 17
    nullptr,// 18
    nullptr,// 19
    nullptr,// 20
    nullptr,// 21
    &ComFrFrame[ COM_FID_IHUBackBoneFr08 ],// 22
    nullptr,// 23
    nullptr,// 24
    nullptr,// 25
    nullptr,// 26
    nullptr,// 27
    nullptr,// 28
    nullptr,// 29
    nullptr,// 30
    nullptr,// 31
    nullptr,// 32
    nullptr,// 33
    nullptr,// 34
    nullptr,// 35
    nullptr,// 36
    nullptr,// 37
    &ComFrFrame[ COM_FID_IHUBackBoneFr08 ],// 38
    nullptr,// 39
    nullptr,// 40
    nullptr,// 41
    nullptr,// 42
    nullptr,// 43
    nullptr,// 44
    nullptr,// 45
    nullptr,// 46
    nullptr,// 47
    nullptr,// 48
    nullptr,// 49
    nullptr,// 50
    nullptr,// 51
    nullptr,// 52
    nullptr,// 53
    &ComFrFrame[ COM_FID_IHUBackBoneFr08 ],// 54
    nullptr,// 55
    nullptr,// 56
    nullptr,// 57
    nullptr,// 58
    nullptr,// 59
    nullptr,// 60
    nullptr,// 61
    nullptr,// 62
    nullptr,// 63
};

static const ComFrFrame_type * const IdCycle_32_FrameRefs[] = {
    nullptr,// 0
    nullptr,// 1
    nullptr,// 2
    &ComFrFrame[ COM_FID_AsdmBackBoneFr10 ],// 3
    &ComFrFrame[ COM_FID_AsdmBackBoneFr11 ],// 4
    nullptr,// 5
    nullptr,// 6
    nullptr,// 7
    nullptr,// 8
    nullptr,// 9
    nullptr,// 10
    &ComFrFrame[ COM_FID_AsdmBackBoneFr10 ],// 11
    nullptr,// 12
    nullptr,// 13
    nullptr,// 14
    nullptr,// 15
    nullptr,// 16
    nullptr,// 17
    nullptr,// 18
    &ComFrFrame[ COM_FID_AsdmBackBoneFr10 ],// 19
    &ComFrFrame[ COM_FID_AsdmBackBoneFr11 ],// 20
    nullptr,// 21
    nullptr,// 22
    nullptr,// 23
    nullptr,// 24
    nullptr,// 25
    nullptr,// 26
    &ComFrFrame[ COM_FID_AsdmBackBoneFr10 ],// 27
    nullptr,// 28
    nullptr,// 29
    nullptr,// 30
    nullptr,// 31
    nullptr,// 32
    nullptr,// 33
    nullptr,// 34
    &ComFrFrame[ COM_FID_AsdmBackBoneFr10 ],// 35
    &ComFrFrame[ COM_FID_AsdmBackBoneFr11 ],// 36
    nullptr,// 37
    nullptr,// 38
    nullptr,// 39
    nullptr,// 40
    nullptr,// 41
    nullptr,// 42
    &ComFrFrame[ COM_FID_AsdmBackBoneFr10 ],// 43
    nullptr,// 44
    nullptr,// 45
    nullptr,// 46
    nullptr,// 47
    nullptr,// 48
    nullptr,// 49
    nullptr,// 50
    &ComFrFrame[ COM_FID_AsdmBackBoneFr10 ],// 51
    &ComFrFrame[ COM_FID_AsdmBackBoneFr11 ],// 52
    nullptr,// 53
    nullptr,// 54
    nullptr,// 55
    nullptr,// 56
    nullptr,// 57
    nullptr,// 58
    &ComFrFrame[ COM_FID_AsdmBackBoneFr10 ],// 59
    nullptr,// 60
    nullptr,// 61
    nullptr,// 62
    nullptr,// 63
};

static const ComFrFrame_type * const IdCycle_36_FrameRefs[] = {
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 0
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 1
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 2
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 3
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 4
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 5
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 6
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 7
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 8
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 9
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 10
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 11
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 12
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 13
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 14
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 15
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 16
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 17
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 18
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 19
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 20
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 21
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 22
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 23
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 24
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 25
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 26
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 27
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 28
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 29
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 30
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 31
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 32
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 33
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 34
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 35
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 36
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 37
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 38
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 39
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 40
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 41
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 42
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 43
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 44
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 45
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 46
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 47
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 48
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 49
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 50
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 51
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 52
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 53
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 54
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 55
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 56
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 57
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 58
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 59
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 60
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 61
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 62
    &ComFrFrame[ COM_FID_CemBackBoneFr02 ],// 63
};

static const ComFrFrame_type * const IdCycle_37_FrameRefs[] = {
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 0
    nullptr,// 1
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 2
    nullptr,// 3
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 4
    nullptr,// 5
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 6
    nullptr,// 7
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 8
    nullptr,// 9
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 10
    nullptr,// 11
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 12
    nullptr,// 13
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 14
    nullptr,// 15
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 16
    nullptr,// 17
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 18
    nullptr,// 19
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 20
    nullptr,// 21
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 22
    nullptr,// 23
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 24
    nullptr,// 25
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 26
    nullptr,// 27
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 28
    nullptr,// 29
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 30
    nullptr,// 31
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 32
    nullptr,// 33
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 34
    nullptr,// 35
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 36
    nullptr,// 37
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 38
    nullptr,// 39
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 40
    nullptr,// 41
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 42
    nullptr,// 43
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 44
    nullptr,// 45
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 46
    nullptr,// 47
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 48
    nullptr,// 49
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 50
    nullptr,// 51
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 52
    nullptr,// 53
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 54
    nullptr,// 55
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 56
    nullptr,// 57
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 58
    nullptr,// 59
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 60
    nullptr,// 61
    &ComFrFrame[ COM_FID_CemBackBoneFr03 ],// 62
    nullptr,// 63
};

static const ComFrFrame_type * const IdCycle_38_FrameRefs[] = {
    nullptr,// 0
    nullptr,// 1
    nullptr,// 2
    nullptr,// 3
    nullptr,// 4
    nullptr,// 5
    nullptr,// 6
    nullptr,// 7
    nullptr,// 8
    nullptr,// 9
    nullptr,// 10
    nullptr,// 11
    nullptr,// 12
    nullptr,// 13
    nullptr,// 14
    nullptr,// 15
    nullptr,// 16
    nullptr,// 17
    nullptr,// 18
    nullptr,// 19
    nullptr,// 20
    nullptr,// 21
    nullptr,// 22
    nullptr,// 23
    nullptr,// 24
    nullptr,// 25
    nullptr,// 26
    nullptr,// 27
    nullptr,// 28
    nullptr,// 29
    nullptr,// 30
    nullptr,// 31
    nullptr,// 32
    nullptr,// 33
    nullptr,// 34
    nullptr,// 35
    nullptr,// 36
    nullptr,// 37
    nullptr,// 38
    nullptr,// 39
    &ComFrFrame[ COM_FID_CemBackBoneFr29 ],// 40
    nullptr,// 41
    nullptr,// 42
    nullptr,// 43
    nullptr,// 44
    nullptr,// 45
    nullptr,// 46
    nullptr,// 47
    nullptr,// 48
    nullptr,// 49
    nullptr,// 50
    nullptr,// 51
    nullptr,// 52
    nullptr,// 53
    nullptr,// 54
    nullptr,// 55
    nullptr,// 56
    nullptr,// 57
    nullptr,// 58
    nullptr,// 59
    nullptr,// 60
    nullptr,// 61
    nullptr,// 62
    nullptr,// 63
};

static const ComFrFrame_type * const IdCycle_39_FrameRefs[] = {
    nullptr,// 0
    nullptr,// 1
    &ComFrFrame[ COM_FID_CemBackBoneFr08 ],// 2
    nullptr,// 3
    &ComFrFrame[ COM_FID_CemBackBoneFr10 ],// 4
    nullptr,// 5
    nullptr,// 6
    nullptr,// 7
    nullptr,// 8
    nullptr,// 9
    &ComFrFrame[ COM_FID_CemBackBoneFr08 ],// 10
    nullptr,// 11
    &ComFrFrame[ COM_FID_CemBackBoneFr10 ],// 12
    nullptr,// 13
    &ComFrFrame[ COM_FID_CemBackBoneFr26 ],// 14
    nullptr,// 15
    nullptr,// 16
    nullptr,// 17
    &ComFrFrame[ COM_FID_CemBackBoneFr08 ],// 18
    nullptr,// 19
    &ComFrFrame[ COM_FID_CemBackBoneFr10 ],// 20
    nullptr,// 21
    nullptr,// 22
    nullptr,// 23
    nullptr,// 24
    nullptr,// 25
    &ComFrFrame[ COM_FID_CemBackBoneFr08 ],// 26
    nullptr,// 27
    &ComFrFrame[ COM_FID_CemBackBoneFr10 ],// 28
    nullptr,// 29
    &ComFrFrame[ COM_FID_CemBackBoneFr26 ],// 30
    nullptr,// 31
    nullptr,// 32
    nullptr,// 33
    &ComFrFrame[ COM_FID_CemBackBoneFr08 ],// 34
    nullptr,// 35
    &ComFrFrame[ COM_FID_CemBackBoneFr10 ],// 36
    nullptr,// 37
    nullptr,// 38
    nullptr,// 39
    nullptr,// 40
    nullptr,// 41
    &ComFrFrame[ COM_FID_CemBackBoneFr08 ],// 42
    nullptr,// 43
    &ComFrFrame[ COM_FID_CemBackBoneFr10 ],// 44
    nullptr,// 45
    &ComFrFrame[ COM_FID_CemBackBoneFr26 ],// 46
    nullptr,// 47
    nullptr,// 48
    nullptr,// 49
    &ComFrFrame[ COM_FID_CemBackBoneFr08 ],// 50
    nullptr,// 51
    &ComFrFrame[ COM_FID_CemBackBoneFr10 ],// 52
    nullptr,// 53
    nullptr,// 54
    nullptr,// 55
    nullptr,// 56
    nullptr,// 57
    &ComFrFrame[ COM_FID_CemBackBoneFr08 ],// 58
    nullptr,// 59
    &ComFrFrame[ COM_FID_CemBackBoneFr10 ],// 60
    nullptr,// 61
    &ComFrFrame[ COM_FID_CemBackBoneFr26 ],// 62
    nullptr,// 63
};

static const ComFrFrame_type * const IdCycle_42_FrameRefs[] = {
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 0
    nullptr,// 1
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 2
    nullptr,// 3
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 4
    nullptr,// 5
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 6
    nullptr,// 7
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 8
    nullptr,// 9
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 10
    nullptr,// 11
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 12
    nullptr,// 13
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 14
    nullptr,// 15
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 16
    nullptr,// 17
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 18
    nullptr,// 19
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 20
    nullptr,// 21
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 22
    nullptr,// 23
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 24
    nullptr,// 25
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 26
    nullptr,// 27
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 28
    nullptr,// 29
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 30
    nullptr,// 31
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 32
    nullptr,// 33
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 34
    nullptr,// 35
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 36
    nullptr,// 37
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 38
    nullptr,// 39
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 40
    nullptr,// 41
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 42
    nullptr,// 43
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 44
    nullptr,// 45
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 46
    nullptr,// 47
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 48
    nullptr,// 49
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 50
    nullptr,// 51
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 52
    nullptr,// 53
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 54
    nullptr,// 55
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 56
    nullptr,// 57
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 58
    nullptr,// 59
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 60
    nullptr,// 61
    &ComFrFrame[ COM_FID_VgmBackBoneFr02 ],// 62
    nullptr,// 63
};

static const ComFrFrame_type * const IdCycle_46_FrameRefs[] = {
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 0
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 1
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 2
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 3
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 4
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 5
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 6
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 7
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 8
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 9
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 10
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 11
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 12
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 13
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 14
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 15
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 16
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 17
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 18
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 19
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 20
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 21
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 22
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 23
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 24
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 25
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 26
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 27
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 28
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 29
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 30
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 31
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 32
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 33
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 34
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 35
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 36
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 37
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 38
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 39
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 40
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 41
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 42
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 43
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 44
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 45
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 46
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 47
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 48
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 49
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 50
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 51
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 52
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 53
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 54
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 55
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 56
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 57
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 58
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 59
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 60
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 61
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 62
    &ComFrFrame[ COM_FID_VddmBackBoneFr00 ],// 63
};

static const ComFrFrame_type * const IdCycle_47_FrameRefs[] = {
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 0
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 1
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 2
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 3
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 4
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 5
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 6
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 7
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 8
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 9
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 10
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 11
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 12
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 13
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 14
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 15
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 16
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 17
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 18
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 19
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 20
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 21
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 22
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 23
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 24
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 25
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 26
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 27
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 28
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 29
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 30
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 31
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 32
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 33
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 34
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 35
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 36
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 37
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 38
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 39
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 40
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 41
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 42
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 43
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 44
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 45
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 46
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 47
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 48
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 49
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 50
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 51
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 52
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 53
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 54
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 55
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 56
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 57
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 58
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 59
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 60
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 61
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 62
    &ComFrFrame[ COM_FID_VddmBackBoneFr02 ],// 63
};

static const ComFrFrame_type * const IdCycle_48_FrameRefs[] = {
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 0
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 1
    &ComFrFrame[ COM_FID_VddmBackBoneFr08 ],// 2
    nullptr,// 3
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 4
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 5
    &ComFrFrame[ COM_FID_VddmBackBoneFr16 ],// 6
    &ComFrFrame[ COM_FID_VddmBackBoneFr22 ],// 7
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 8
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 9
    &ComFrFrame[ COM_FID_VddmBackBoneFr08 ],// 10
    nullptr,// 11
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 12
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 13
    &ComFrFrame[ COM_FID_VddmBackBoneFr16 ],// 14
    &ComFrFrame[ COM_FID_VddmBackBoneFr22 ],// 15
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 16
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 17
    &ComFrFrame[ COM_FID_VddmBackBoneFr08 ],// 18
    nullptr,// 19
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 20
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 21
    &ComFrFrame[ COM_FID_VddmBackBoneFr16 ],// 22
    &ComFrFrame[ COM_FID_VddmBackBoneFr22 ],// 23
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 24
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 25
    &ComFrFrame[ COM_FID_VddmBackBoneFr08 ],// 26
    nullptr,// 27
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 28
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 29
    &ComFrFrame[ COM_FID_VddmBackBoneFr16 ],// 30
    &ComFrFrame[ COM_FID_VddmBackBoneFr22 ],// 31
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 32
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 33
    &ComFrFrame[ COM_FID_VddmBackBoneFr08 ],// 34
    nullptr,// 35
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 36
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 37
    &ComFrFrame[ COM_FID_VddmBackBoneFr16 ],// 38
    &ComFrFrame[ COM_FID_VddmBackBoneFr22 ],// 39
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 40
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 41
    &ComFrFrame[ COM_FID_VddmBackBoneFr08 ],// 42
    nullptr,// 43
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 44
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 45
    &ComFrFrame[ COM_FID_VddmBackBoneFr16 ],// 46
    &ComFrFrame[ COM_FID_VddmBackBoneFr22 ],// 47
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 48
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 49
    &ComFrFrame[ COM_FID_VddmBackBoneFr08 ],// 50
    nullptr,// 51
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 52
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 53
    &ComFrFrame[ COM_FID_VddmBackBoneFr16 ],// 54
    &ComFrFrame[ COM_FID_VddmBackBoneFr22 ],// 55
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 56
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 57
    &ComFrFrame[ COM_FID_VddmBackBoneFr08 ],// 58
    nullptr,// 59
    &ComFrFrame[ COM_FID_VddmBackBoneFr18 ],// 60
    &ComFrFrame[ COM_FID_VddmBackBoneFr06 ],// 61
    &ComFrFrame[ COM_FID_VddmBackBoneFr16 ],// 62
    &ComFrFrame[ COM_FID_VddmBackBoneFr22 ],// 63
};

static const ComFrFrame_type * const IdCycle_49_FrameRefs[] = {
    nullptr,// 0
    nullptr,// 1
    nullptr,// 2
    nullptr,// 3
    &ComFrFrame[ COM_FID_VddmBackBoneFr20 ],// 4
    nullptr,// 5
    &ComFrFrame[ COM_FID_VddmBackBoneFr17 ],// 6
    nullptr,// 7
    nullptr,// 8
    nullptr,// 9
    nullptr,// 10
    nullptr,// 11
    nullptr,// 12
    nullptr,// 13
    nullptr,// 14
    &ComFrFrame[ COM_FID_VddmBackBoneFr30 ],// 15
    nullptr,// 16
    nullptr,// 17
    nullptr,// 18
    nullptr,// 19
    &ComFrFrame[ COM_FID_VddmBackBoneFr20 ],// 20
    nullptr,// 21
    nullptr,// 22
    nullptr,// 23
    nullptr,// 24
    nullptr,// 25
    nullptr,// 26
    &ComFrFrame[ COM_FID_VddmBackBoneFr39 ],// 27
    nullptr,// 28
    nullptr,// 29
    nullptr,// 30
    nullptr,// 31
    nullptr,// 32
    nullptr,// 33
    nullptr,// 34
    nullptr,// 35
    &ComFrFrame[ COM_FID_VddmBackBoneFr20 ],// 36
    nullptr,// 37
    &ComFrFrame[ COM_FID_VddmBackBoneFr17 ],// 38
    nullptr,// 39
    nullptr,// 40
    nullptr,// 41
    nullptr,// 42
    nullptr,// 43
    nullptr,// 44
    nullptr,// 45
    nullptr,// 46
    &ComFrFrame[ COM_FID_VddmBackBoneFr30 ],// 47
    nullptr,// 48
    nullptr,// 49
    nullptr,// 50
    nullptr,// 51
    &ComFrFrame[ COM_FID_VddmBackBoneFr20 ],// 52
    nullptr,// 53
    nullptr,// 54
    nullptr,// 55
    nullptr,// 56
    nullptr,// 57
    &ComFrFrame[ COM_FID_VddmBackBoneFr41 ],// 58
    nullptr,// 59
    nullptr,// 60
    nullptr,// 61
    nullptr,// 62
    nullptr,// 63
};

static const ComFrFrame_type * const IdCycle_50_FrameRefs[] = {
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 0
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 1
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 2
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 3
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 4
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 5
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 6
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 7
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 8
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 9
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 10
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 11
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 12
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 13
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 14
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 15
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 16
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 17
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 18
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 19
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 20
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 21
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 22
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 23
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 24
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 25
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 26
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 27
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 28
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 29
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 30
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 31
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 32
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 33
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 34
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 35
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 36
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 37
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 38
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 39
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 40
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 41
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 42
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 43
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 44
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 45
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 46
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 47
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 48
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 49
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 50
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 51
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 52
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 53
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 54
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 55
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 56
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 57
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 58
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 59
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 60
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 61
    &ComFrFrame[ COM_FID_VddmBackBoneFr03 ],// 62
    &ComFrFrame[ COM_FID_VddmBackBoneFr10 ],// 63
};

static const ComFrFrame_type * const IdCycle_55_FrameRefs[] = {
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 0
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 1
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 2
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 3
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 4
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 5
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 6
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 7
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 8
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 9
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 10
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 11
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 12
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 13
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 14
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 15
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 16
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 17
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 18
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 19
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 20
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 21
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 22
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 23
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 24
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 25
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 26
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 27
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 28
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 29
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 30
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 31
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 32
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 33
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 34
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 35
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 36
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 37
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 38
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 39
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 40
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 41
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 42
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 43
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 44
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 45
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 46
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 47
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 48
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 49
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 50
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 51
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 52
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 53
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 54
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 55
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 56
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 57
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 58
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 59
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 60
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 61
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 62
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr00 ],// 63
};

static const ComFrFrame_type * const IdCycle_56_FrameRefs[] = {
    nullptr,// 0
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 1
    nullptr,// 2
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 3
    nullptr,// 4
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 5
    nullptr,// 6
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 7
    nullptr,// 8
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 9
    nullptr,// 10
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 11
    nullptr,// 12
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 13
    nullptr,// 14
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 15
    nullptr,// 16
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 17
    nullptr,// 18
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 19
    nullptr,// 20
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 21
    nullptr,// 22
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 23
    nullptr,// 24
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 25
    nullptr,// 26
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 27
    nullptr,// 28
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 29
    nullptr,// 30
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 31
    nullptr,// 32
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 33
    nullptr,// 34
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 35
    nullptr,// 36
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 37
    nullptr,// 38
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 39
    nullptr,// 40
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 41
    nullptr,// 42
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 43
    nullptr,// 44
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 45
    nullptr,// 46
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 47
    nullptr,// 48
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 49
    nullptr,// 50
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 51
    nullptr,// 52
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 53
    nullptr,// 54
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 55
    nullptr,// 56
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 57
    nullptr,// 58
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 59
    nullptr,// 60
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 61
    nullptr,// 62
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr03 ],// 63
};

static const ComFrFrame_type * const IdCycle_57_FrameRefs[] = {
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 0
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr16 ],// 1
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 2
    nullptr,// 3
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 4
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr08 ],// 5
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 6
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr04 ],// 7
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 8
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr16 ],// 9
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 10
    nullptr,// 11
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 12
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr08 ],// 13
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 14
    nullptr,// 15
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 16
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr16 ],// 17
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 18
    nullptr,// 19
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 20
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr08 ],// 21
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 22
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr39 ],// 23
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 24
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr16 ],// 25
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 26
    nullptr,// 27
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 28
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr08 ],// 29
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 30
    nullptr,// 31
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 32
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr16 ],// 33
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 34
    nullptr,// 35
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 36
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr08 ],// 37
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 38
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr04 ],// 39
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 40
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr16 ],// 41
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 42
    nullptr,// 43
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 44
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr08 ],// 45
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 46
    nullptr,// 47
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 48
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr16 ],// 49
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 50
    nullptr,// 51
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 52
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr08 ],// 53
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 54
    nullptr,// 55
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 56
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr16 ],// 57
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 58
    nullptr,// 59
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr06 ],// 60
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr08 ],// 61
    &ComFrFrame[ COM_FID_BcmVddmBackBoneFr13 ],// 62
    nullptr,// 63
};

const ComFrFrame_type * const *ComFrFrameIdMap[COM_FR_SLOTID_MAX];
void ComFrFrameIdMap_init()
{
    for (int i = 0; i < COM_FR_SLOTID_MAX; ++i) {
        ComFrFrameIdMap[i] = nullptr;
    }
    ComFrFrameIdMap[2]      = IdCycle_2_FrameRefs;
    ComFrFrameIdMap[7]      = IdCycle_7_FrameRefs;
    ComFrFrameIdMap[8]      = IdCycle_8_FrameRefs;
    ComFrFrameIdMap[16]     = IdCycle_16_FrameRefs;
    ComFrFrameIdMap[17]     = IdCycle_17_FrameRefs;
    ComFrFrameIdMap[27]     = IdCycle_27_FrameRefs;
    ComFrFrameIdMap[32]     = IdCycle_32_FrameRefs;
    ComFrFrameIdMap[36]     = IdCycle_36_FrameRefs;
    ComFrFrameIdMap[37]     = IdCycle_37_FrameRefs;
    ComFrFrameIdMap[38]     = IdCycle_38_FrameRefs;
    ComFrFrameIdMap[39]     = IdCycle_39_FrameRefs;
    ComFrFrameIdMap[42]     = IdCycle_42_FrameRefs;
    ComFrFrameIdMap[46]     = IdCycle_46_FrameRefs;
    ComFrFrameIdMap[47]     = IdCycle_47_FrameRefs;
    ComFrFrameIdMap[48]     = IdCycle_48_FrameRefs;
    ComFrFrameIdMap[49]     = IdCycle_49_FrameRefs;
    ComFrFrameIdMap[50]     = IdCycle_50_FrameRefs;
    ComFrFrameIdMap[55]     = IdCycle_55_FrameRefs;
    ComFrFrameIdMap[56]     = IdCycle_56_FrameRefs;
    ComFrFrameIdMap[57]     = IdCycle_57_FrameRefs;
};


} // namespace XNL_NAMESPACE
