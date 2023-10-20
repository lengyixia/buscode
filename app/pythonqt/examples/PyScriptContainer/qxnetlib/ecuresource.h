#ifndef XNL_NAMESPACE_ECURESOURCE_H
#define XNL_NAMESPACE_ECURESOURCE_H

#include "ecutypes.h"

namespace XNL_NAMESPACE {

// RTE signal IDs
#define RTE_SID_ActvRollBarSts                                          0
#define RTE_SID_AdjSpdLimnSts                                           1
#define RTE_SID_AsyALgtIndcr                                            2
#define RTE_SID_BrkFldLvl                                               3
#define RTE_SID_BrkMsgForHybWarnReq                                     4
#define RTE_SID_BrkMsgForLoVacReqd                                      5
#define RTE_SID_BrkMsgWarnReq                                           6
#define RTE_SID_BrkRelsWarnReq                                          7
#define RTE_SID_BrkSysWarnIndcnReq                                      8
#define RTE_SID_BrkSysWarnIndcnReqSec                                   9
#define RTE_SID_ChrgnLtgSts                                             10
#define RTE_SID_ChrgnSpd                                                11
#define RTE_SID_CrsCtrlOvrdn                                            12
#define RTE_SID_CrsCtrlrMsg                                             13
#define RTE_SID_CrsCtrlrSts                                             14
#define RTE_SID_DCChrgSt                                                15
#define RTE_SID_DispBattEgyIn                                           16
#define RTE_SID_DispBattEgyOut                                          17
#define RTE_SID_DispHvBattLvlOfChrg                                     18
#define RTE_SID_DispOfBrkPwrPercRgnMin                                  19
#define RTE_SID_DispOfPrpsnMod                                          20
#define RTE_SID_DispOfPrpsnPwrPercAct                                   21
#define RTE_SID_DispOfPrpsnPwrPercElecMax                               22
#define RTE_SID_DoorOpenerDrvrSts                                       23
#define RTE_SID_DstEstimdToEmptyForDrvgElec                             24
#define RTE_SID_DstEstimdToEmptyForDrvgElecPred                         25
#define RTE_SID_DstTrvldHiResl                                          26
#define RTE_SID_EngSpdDispd                                             27
#define RTE_SID_EpbDrvrDisp                                             28
#define RTE_SID_EpbDrvrDispSec                                          29
#define RTE_SID_GearLvrIndcn                                            30
#define RTE_SID_HvBattChrgnTiEstimd                                     31
#define RTE_SID_HvBattIDc1                                              32
#define RTE_SID_HvBattUDc                                               33
#define RTE_SID_HvBattUDc800                                            34
#define RTE_SID_IndcrDisp                                               35
#define RTE_SID_IsgIDc                                                  36
#define RTE_SID_IsgUDc                                                  37
#define RTE_SID_LVPwrSplyErrSts                                         38
#define RTE_SID_LampReqByVehHld                                         39
#define RTE_SID_MsgReqByHillDwnCtrl                                     40
#define RTE_SID_MvPwrSplyErrSts                                         41
#define RTE_SID_OnBdChrgrIAct                                           42
#define RTE_SID_OnBdChrgrSt                                             43
#define RTE_SID_OnBdChrgrUAct                                           44
#define RTE_SID_SetSpdForCrsCtrlFct                                     45
#define RTE_SID_SteerErrReq                                             46
#define RTE_SID_SysDirIndcnFailr                                        47
#define RTE_SID_TrfcSideSetReq                                          48
#define RTE_SID_WhlMotSysIdc                                            49
#define RTE_SID_WhlMotSysUdc                                            50
// signal groupAsyHandsOffIndcr
#define RTE_SID_AsyHandsOffIndcrAsyIndcrDispSts                         51
// signal groupBrkAndAbsWarnIndcnReq
#define RTE_SID_BrkAndAbsWarnIndcnReqAbsWarnIndcnReq                    52
#define RTE_SID_BrkAndAbsWarnIndcnReqBrkWarnIndcnReq                    53
// signal groupDrvModEscOff
#define RTE_SID_DrvModEscOffDrvModEscOff                                54
// signal groupDrvrPrsntSts
#define RTE_SID_DrvrPrsntStsDrvrPrsnt                                   55
// signal groupEPWISt
#define RTE_SID_EPWIStFrLe                                              56
#define RTE_SID_EPWIStFrRi                                              57
#define RTE_SID_EPWIStReLe                                              58
#define RTE_SID_EPWIStReRi                                              59
// signal groupEpbLampReq
#define RTE_SID_EpbLampReqEpbLampReq                                    60
// signal groupEpbLampReqSec
#define RTE_SID_EpbLampReqSecEpbLampReq                                 61
// signal groupEscSt
#define RTE_SID_EscStEscSt                                              62
// signal groupEscWarnIndcnReq
#define RTE_SID_EscWarnIndcnReqEscWarnIndcnReq                          63
// signal groupExtrLtgSts
#define RTE_SID_ExtrLtgStsAFS                                           64
#define RTE_SID_ExtrLtgStsAHL                                           65
#define RTE_SID_ExtrLtgStsDBL                                           66
#define RTE_SID_ExtrLtgStsFlash                                         67
#define RTE_SID_ExtrLtgStsFrntFog                                       68
#define RTE_SID_ExtrLtgStsHiBeam                                        69
#define RTE_SID_ExtrLtgStsHomeSafe                                      70
#define RTE_SID_ExtrLtgStsLoBeam                                        71
#define RTE_SID_ExtrLtgStsPosLiFrnt                                     72
#define RTE_SID_ExtrLtgStsPosLiRe                                       73
#define RTE_SID_ExtrLtgStsReFog                                         74
#define RTE_SID_ExtrLtgStsStopLi                                        75
// signal groupPitchAgGlb
#define RTE_SID_PitchAgGlbVal                                           76
// signal groupPosnFromSatlt
#define RTE_SID_PosnFromSatltPosnDir                                    77
// signal groupPtTqAtWhlFrntAct
#define RTE_SID_PtTqAtWhlFrntActPtTqAtAxleFrntAct                       78
// signal groupPtTqAtWhlReAct
#define RTE_SID_PtTqAtWhlReActPtTqAtAxleReAct                           79
// signal groupRoadIncln
#define RTE_SID_RoadInclnRoadIncln                                      80
// signal groupRollAgGlb
#define RTE_SID_RollAgGlbVal                                            81
// signal groupSecPwrSrcUloWarn
#define RTE_SID_SecPwrSrcUloWarnULoWarn                                 82
// signal groupSteerActReGroup
#define RTE_SID_SteerActReGroupSteerActrReSts                           83
// signal groupSteerWhlSnsr
#define RTE_SID_SteerWhlSnsrAg                                          84
// signal groupSuspPosnVertLe1
#define RTE_SID_SuspPosnVertLe1Frnt                                     85
#define RTE_SID_SuspPosnVertLe1Re                                       86
// signal groupSuspPosnVertRi1
#define RTE_SID_SuspPosnVertRi1SuspPosnVertRiFrnt                       87
#define RTE_SID_SuspPosnVertRi1SuspPosnVertRiRe                         88
// signal groupTrsmParkLockd
#define RTE_SID_TrsmParkLockdTrsmParkLockd                              89
// signal groupULoWarn
#define RTE_SID_ULoWarnULoWarn                                          90
// signal groupVehModMngtGlbSafe1
#define RTE_SID_VehModMngtGlbSafe1CarModSts1                            91
#define RTE_SID_VehModMngtGlbSafe1UsgModSts                             92
// signal groupVehSpdAvgIndcd
#define RTE_SID_VehSpdAvgIndcdVehSpdIndcd                               93
// signal groupVehSpdLgt
#define RTE_SID_VehSpdLgtA                                              94
#define RTE_SID_TOTAL_NUMBER                                            95

// signal IDs
#define COM_SID_ActvRollBarSts                                          0
#define COM_SID_AdjSpdLimnSts                                           1
#define COM_SID_AsyALgtIndcr                                            2
#define COM_SID_BrkFldLvl                                               3
#define COM_SID_BrkMsgForHybWarnReq                                     4
#define COM_SID_BrkMsgForLoVacReqd                                      5
#define COM_SID_BrkMsgWarnReq                                           6
#define COM_SID_BrkRelsWarnReq                                          7
#define COM_SID_BrkSysWarnIndcnReq                                      8
#define COM_SID_BrkSysWarnIndcnReqSec                                   9
#define COM_SID_ChrgnLtgSts                                             10
#define COM_SID_ChrgnSpd                                                11
#define COM_SID_CrsCtrlOvrdn                                            12
#define COM_SID_CrsCtrlrMsg                                             13
#define COM_SID_CrsCtrlrSts                                             14
#define COM_SID_DCChrgSt                                                15
#define COM_SID_DispBattEgyIn                                           16
#define COM_SID_DispBattEgyOut                                          17
#define COM_SID_DispHvBattLvlOfChrg                                     18
#define COM_SID_DispOfBrkPwrPercRgnMin                                  19
#define COM_SID_DispOfPrpsnMod                                          20
#define COM_SID_DispOfPrpsnPwrPercAct                                   21
#define COM_SID_DispOfPrpsnPwrPercElecMax                               22
#define COM_SID_DoorOpenerDrvrSts                                       23
#define COM_SID_DstEstimdToEmptyForDrvgElec                             24
#define COM_SID_DstEstimdToEmptyForDrvgElecPred                         25
#define COM_SID_DstTrvldHiResl                                          26
#define COM_SID_EngSpdDispd                                             27
#define COM_SID_EpbDrvrDisp                                             28
#define COM_SID_EpbDrvrDispSec                                          29
#define COM_SID_GearLvrIndcn                                            30
#define COM_SID_HvBattChrgnTiEstimd                                     31
#define COM_SID_HvBattIDc1                                              32
#define COM_SID_HvBattUDc                                               33
#define COM_SID_HvBattUDc800                                            34
#define COM_SID_IndcrDisp                                               35
#define COM_SID_IsgIDc                                                  36
#define COM_SID_IsgUDc                                                  37
#define COM_SID_LVPwrSplyErrSts                                         38
#define COM_SID_LampReqByVehHld                                         39
#define COM_SID_MsgReqByHillDwnCtrl                                     40
#define COM_SID_MvPwrSplyErrSts                                         41
#define COM_SID_OnBdChrgrIAct                                           42
#define COM_SID_OnBdChrgrSt                                             43
#define COM_SID_OnBdChrgrUAct                                           44
#define COM_SID_SetSpdForCrsCtrlFct                                     45
#define COM_SID_SteerErrReq                                             46
#define COM_SID_SysDirIndcnFailr                                        47
#define COM_SID_TrfcSideSetReq                                          48
#define COM_SID_WhlMotSysIdc                                            49
#define COM_SID_WhlMotSysUdc                                            50
// signal group IDs
#define COM_SID_AsyHandsOffIndcr                                        51
#define COM_SID_BrkAndAbsWarnIndcnReq                                   52
#define COM_SID_DrvModEscOff                                            53
#define COM_SID_DrvrPrsntSts                                            54
#define COM_SID_EPWISt                                                  55
#define COM_SID_EpbLampReq                                              56
#define COM_SID_EpbLampReqSec                                           57
#define COM_SID_EscSt                                                   58
#define COM_SID_EscWarnIndcnReq                                         59
#define COM_SID_ExtrLtgSts                                              60
#define COM_SID_PitchAgGlb                                              61
#define COM_SID_PosnFromSatlt                                           62
#define COM_SID_PtTqAtWhlFrntAct                                        63
#define COM_SID_PtTqAtWhlReAct                                          64
#define COM_SID_RoadIncln                                               65
#define COM_SID_RollAgGlb                                               66
#define COM_SID_SecPwrSrcUloWarn                                        67
#define COM_SID_SteerActReGroup                                         68
#define COM_SID_SteerWhlSnsr                                            69
#define COM_SID_SuspPosnVertLe1                                         70
#define COM_SID_SuspPosnVertRi1                                         71
#define COM_SID_TrsmParkLockd                                           72
#define COM_SID_ULoWarn                                                 73
#define COM_SID_VehModMngtGlbSafe1                                      74
#define COM_SID_VehSpdAvgIndcd                                          75
#define COM_SID_VehSpdLgt                                               76

// group signal IDs
// signal group AsyHandsOffIndcr
#define COM_GSID_AsyHandsOffIndcrAsyIndcrDispSts                        0
// signal group BrkAndAbsWarnIndcnReq
#define COM_GSID_BrkAndAbsWarnIndcnReqAbsWarnIndcnReq                   1
#define COM_GSID_BrkAndAbsWarnIndcnReqBrkWarnIndcnReq                   2
// signal group DrvModEscOff
#define COM_GSID_DrvModEscOffDrvModEscOff                               3
// signal group DrvrPrsntSts
#define COM_GSID_DrvrPrsntStsDrvrPrsnt                                  4
// signal group EPWISt
#define COM_GSID_EPWIStFrLe                                             5
#define COM_GSID_EPWIStFrRi                                             6
#define COM_GSID_EPWIStReLe                                             7
#define COM_GSID_EPWIStReRi                                             8
// signal group EpbLampReq
#define COM_GSID_EpbLampReqEpbLampReq                                   9
// signal group EpbLampReqSec
#define COM_GSID_EpbLampReqSecEpbLampReq                                10
// signal group EscSt
#define COM_GSID_EscStEscSt                                             11
// signal group EscWarnIndcnReq
#define COM_GSID_EscWarnIndcnReqEscWarnIndcnReq                         12
// signal group ExtrLtgSts
#define COM_GSID_ExtrLtgStsAFS                                          13
#define COM_GSID_ExtrLtgStsAHL                                          14
#define COM_GSID_ExtrLtgStsDBL                                          15
#define COM_GSID_ExtrLtgStsFlash                                        16
#define COM_GSID_ExtrLtgStsFrntFog                                      17
#define COM_GSID_ExtrLtgStsHiBeam                                       18
#define COM_GSID_ExtrLtgStsHomeSafe                                     19
#define COM_GSID_ExtrLtgStsLoBeam                                       20
#define COM_GSID_ExtrLtgStsPosLiFrnt                                    21
#define COM_GSID_ExtrLtgStsPosLiRe                                      22
#define COM_GSID_ExtrLtgStsReFog                                        23
#define COM_GSID_ExtrLtgStsStopLi                                       24
// signal group PitchAgGlb
#define COM_GSID_PitchAgGlbVal                                          25
// signal group PosnFromSatlt
#define COM_GSID_PosnFromSatltPosnDir                                   26
// signal group PtTqAtWhlFrntAct
#define COM_GSID_PtTqAtWhlFrntActPtTqAtAxleFrntAct                      27
// signal group PtTqAtWhlReAct
#define COM_GSID_PtTqAtWhlReActPtTqAtAxleReAct                          28
// signal group RoadIncln
#define COM_GSID_RoadInclnRoadIncln                                     29
// signal group RollAgGlb
#define COM_GSID_RollAgGlbVal                                           30
// signal group SecPwrSrcUloWarn
#define COM_GSID_SecPwrSrcUloWarnULoWarn                                31
// signal group SteerActReGroup
#define COM_GSID_SteerActReGroupSteerActrReSts                          32
// signal group SteerWhlSnsr
#define COM_GSID_SteerWhlSnsrAg                                         33
// signal group SuspPosnVertLe1
#define COM_GSID_SuspPosnVertLe1Frnt                                    34
#define COM_GSID_SuspPosnVertLe1Re                                      35
// signal group SuspPosnVertRi1
#define COM_GSID_SuspPosnVertRi1SuspPosnVertRiFrnt                      36
#define COM_GSID_SuspPosnVertRi1SuspPosnVertRiRe                        37
// signal group TrsmParkLockd
#define COM_GSID_TrsmParkLockdTrsmParkLockd                             38
// signal group ULoWarn
#define COM_GSID_ULoWarnULoWarn                                         39
// signal group VehModMngtGlbSafe1
#define COM_GSID_VehModMngtGlbSafe1CarModSts1                           40
#define COM_GSID_VehModMngtGlbSafe1UsgModSts                            41
// signal group VehSpdAvgIndcd
#define COM_GSID_VehSpdAvgIndcdVehSpdIndcd                              42
// signal group VehSpdLgt
#define COM_GSID_VehSpdLgtA                                             43

// frame IDs
#define COM_FID_AsdmBackBoneFr10                                        0
#define COM_FID_AsdmBackBoneFr11                                        1
#define COM_FID_BbmBackBoneFr04                                         2
#define COM_FID_BbmVcuBackBoneFr02                                      3
#define COM_FID_BbmVcuBackBoneFr05                                      4
#define COM_FID_BcmVddmBackBoneFr00                                     5
#define COM_FID_BcmVddmBackBoneFr03                                     6
#define COM_FID_BcmVddmBackBoneFr04                                     7
#define COM_FID_BcmVddmBackBoneFr06                                     8
#define COM_FID_BcmVddmBackBoneFr08                                     9
#define COM_FID_BcmVddmBackBoneFr13                                     10
#define COM_FID_BcmVddmBackBoneFr16                                     11
#define COM_FID_BcmVddmBackBoneFr39                                     12
#define COM_FID_CemBackBoneFr02                                         13
#define COM_FID_CemBackBoneFr03                                         14
#define COM_FID_CemBackBoneFr06                                         15
#define COM_FID_CemBackBoneFr08                                         16
#define COM_FID_CemBackBoneFr10                                         17
#define COM_FID_CemBackBoneFr26                                         18
#define COM_FID_CemBackBoneFr29                                         19
#define COM_FID_DimBackBoneFr04                                         20
#define COM_FID_DimBackBoneFr07                                         21
#define COM_FID_DimBackBoneFr08                                         22
#define COM_FID_IHUBackBoneFr08                                         23
#define COM_FID_VddmBackBoneFr00                                        24
#define COM_FID_VddmBackBoneFr02                                        25
#define COM_FID_VddmBackBoneFr03                                        26
#define COM_FID_VddmBackBoneFr06                                        27
#define COM_FID_VddmBackBoneFr08                                        28
#define COM_FID_VddmBackBoneFr10                                        29
#define COM_FID_VddmBackBoneFr11                                        30
#define COM_FID_VddmBackBoneFr16                                        31
#define COM_FID_VddmBackBoneFr17                                        32
#define COM_FID_VddmBackBoneFr18                                        33
#define COM_FID_VddmBackBoneFr20                                        34
#define COM_FID_VddmBackBoneFr22                                        35
#define COM_FID_VddmBackBoneFr30                                        36
#define COM_FID_VddmBackBoneFr39                                        37
#define COM_FID_VddmBackBoneFr41                                        38
#define COM_FID_VgmBackBoneFr02                                         39

#define COM_SIGNAL_TIMEOUT_INTERVAL 50
extern const Com_ConfigType ComConfig;
extern const Com_Arc_Config_type Com_Arc_Config;

#define COM_FR_SLOTID_MAX 1024
extern const ComFrFrame_type * const *ComFrFrameIdMap[COM_FR_SLOTID_MAX];
extern void ComFrFrameIdMap_init();

} // namespace XNL_NAMESPACE

#endif // XNL_NAMESPACE_ECURESOURCE_H
