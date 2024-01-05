#ifndef XNL_NAMESPACE_ECURESOURCE_H
#define XNL_NAMESPACE_ECURESOURCE_H
/// @date: 2023.08.30 change by name
/// @brief:
#include "ecutypes.h"

namespace XNL_NAMESPACE {

// RTE signal IDs
#define RTE_SID_AdjSpdLimnSts                                           0
#define RTE_SID_AsyALgtIndcr                                            1
#define RTE_SID_BrkFldLvl                                               2
#define RTE_SID_BrkMsgForHybWarnReq                                     3
#define RTE_SID_BrkMsgForLoVacReqd                                      4
#define RTE_SID_BrkMsgWarnReq                                           5
#define RTE_SID_BrkRelsWarnReq                                          6
#define RTE_SID_BrkSysWarnIndcnReq                                      7
#define RTE_SID_BrkSysWarnIndcnReqSec                                   8
#define RTE_SID_ChrgnLtgSts                                             9
#define RTE_SID_ChrgnSpd                                                10
#define RTE_SID_CrsCtrlOvrdn                                            11
#define RTE_SID_CrsCtrlrMsg                                             12
#define RTE_SID_CrsCtrlrSts                                             13
#define RTE_SID_DCChrgSt                                                14
#define RTE_SID_DispBattEgyIn                                           15
#define RTE_SID_DispBattEgyOut                                          16
#define RTE_SID_DispHvBattLvlOfChrg                                     17
#define RTE_SID_DispOfBrkPwrPercRgnMin                                  18
#define RTE_SID_DispOfPrpsnMod                                          19
#define RTE_SID_DispOfPrpsnPwrPercAct                                   20
#define RTE_SID_DispOfPrpsnPwrPercElecMax                               21
#define RTE_SID_DoorOpenerDrvrSts                                       22
#define RTE_SID_DstEstimdToEmptyForDrvgElec                             23
#define RTE_SID_DstEstimdToEmptyForDrvgElecPred                         24
#define RTE_SID_DstTrvldHiResl                                          25
#define RTE_SID_EngSpdDispd                                             26
#define RTE_SID_EpbDrvrDisp                                             27
#define RTE_SID_EpbDrvrDispSec                                          28
#define RTE_SID_HvBattChrgnTiEstimd                                     29
#define RTE_SID_HvBattIDc1                                              30
#define RTE_SID_HvBattUDc                                               31
#define RTE_SID_HvBattUDc800                                            32
#define RTE_SID_IndcrDisp                                               33
#define RTE_SID_LVPwrSplyErrSts                                         34
#define RTE_SID_LampReqByVehHld                                         35
#define RTE_SID_MsgReqByHillDwnCtrl                                     36
#define RTE_SID_MvPwrSplyErrSts                                         37
#define RTE_SID_OnBdChrgrIAct                                           38
#define RTE_SID_OnBdChrgrSt                                             39
#define RTE_SID_OnBdChrgrUAct                                           40
#define RTE_SID_SetSpdForCrsCtrlFct                                     41
#define RTE_SID_SysDirIndcnFailr                                        42
#define RTE_SID_TrfcSideSetReq                                          43
// signal groupAsyHandsOffIndcr
#define RTE_SID_AsyHandsOffIndcrAsyIndcrDispSts                         44
// signal groupBrkAndAbsWarnIndcnReq
#define RTE_SID_BrkAndAbsWarnIndcnReqAbsWarnIndcnReq                    45
#define RTE_SID_BrkAndAbsWarnIndcnReqBrkWarnIndcnReq                    46
// signal groupDrvModEscOff
#define RTE_SID_DrvModEscOffDrvModEscOff                                47
// signal groupDrvrPrsntSts
#define RTE_SID_DrvrPrsntStsDrvrPrsnt                                   48
// signal groupEPWISt
#define RTE_SID_EPWIStFrLe                                              49
#define RTE_SID_EPWIStFrRi                                              50
#define RTE_SID_EPWIStReLe                                              51
#define RTE_SID_EPWIStReRi                                              52
// signal groupEpbLampReq
#define RTE_SID_EpbLampReqEpbLampReq                                    53
// signal groupEpbLampReqSec
#define RTE_SID_EpbLampReqSecEpbLampReq                                 54
// signal groupEscSt
#define RTE_SID_EscStEscSt                                              55
// signal groupEscWarnIndcnReq
#define RTE_SID_EscWarnIndcnReqEscWarnIndcnReq                          56
// signal groupExtrLtgSts
#define RTE_SID_ExtrLtgStsAFS                                           57
#define RTE_SID_ExtrLtgStsAHL                                           58
#define RTE_SID_ExtrLtgStsDBL                                           59
#define RTE_SID_ExtrLtgStsFlash                                         60
#define RTE_SID_ExtrLtgStsHiBeam                                        61
#define RTE_SID_ExtrLtgStsHomeSafe                                      62
#define RTE_SID_ExtrLtgStsLoBeam                                        63
#define RTE_SID_ExtrLtgStsPosLiFrnt                                     64
#define RTE_SID_ExtrLtgStsPosLiRe                                       65
#define RTE_SID_ExtrLtgStsReFog                                         66
#define RTE_SID_ExtrLtgStsStopLi                                        67
// signal groupPitchAgGlb
#define RTE_SID_PitchAgGlbVal                                           68
// signal groupPosnFromSatlt
#define RTE_SID_PosnFromSatltPosnDir                                    69
// signal groupPtTqAtWhlFrntAct
#define RTE_SID_PtTqAtWhlFrntActPtTqAtAxleFrntAct                       70
// signal groupPtTqAtWhlReAct
#define RTE_SID_PtTqAtWhlReActPtTqAtAxleReAct                           71
// signal groupRoadIncln
#define RTE_SID_RoadInclnRoadIncln                                      72
// signal groupRollAgGlb
#define RTE_SID_RollAgGlbVal                                            73
// signal groupSecPwrSrcUloWarn
#define RTE_SID_SecPwrSrcUloWarnULoWarn                                 74
// signal groupSteerWhlSnsr
#define RTE_SID_SteerWhlSnsrAg                                          75
// signal groupSuspPosnVertLe1
#define RTE_SID_SuspPosnVertLe1Frnt                                     76
#define RTE_SID_SuspPosnVertLe1Re                                       77
// signal groupSuspPosnVertRi1
#define RTE_SID_SuspPosnVertRi1SuspPosnVertRiFrnt                       78
#define RTE_SID_SuspPosnVertRi1SuspPosnVertRiRe                         79
// signal groupULoWarn
#define RTE_SID_ULoWarnULoWarn                                          80
// signal groupVehModMngtGlbSafe1
#define RTE_SID_VehModMngtGlbSafe1CarModSts1                            81
#define RTE_SID_VehModMngtGlbSafe1UsgModSts                             82
// signal groupVehSpdAvgIndcd
#define RTE_SID_VehSpdAvgIndcdVehSpdIndcd                               83
// signal groupVehSpdLgt
#define RTE_SID_VehSpdLgtA                                              84
#define RTE_SID_TOTAL_NUMBER                                            85

// signal IDs
#define COM_SID_AdjSpdLimnSts                                           0
#define COM_SID_AsyALgtIndcr                                            1
#define COM_SID_BrkFldLvl                                               2
#define COM_SID_BrkMsgForHybWarnReq                                     3
#define COM_SID_BrkMsgForLoVacReqd                                      4
#define COM_SID_BrkMsgWarnReq                                           5
#define COM_SID_BrkRelsWarnReq                                          6
#define COM_SID_BrkSysWarnIndcnReq                                      7
#define COM_SID_BrkSysWarnIndcnReqSec                                   8
#define COM_SID_ChrgnLtgSts                                             9
#define COM_SID_ChrgnSpd                                                10
#define COM_SID_CrsCtrlOvrdn                                            11
#define COM_SID_CrsCtrlrMsg                                             12
#define COM_SID_CrsCtrlrSts                                             13
#define COM_SID_DCChrgSt                                                14
#define COM_SID_DispBattEgyIn                                           15
#define COM_SID_DispBattEgyOut                                          16
#define COM_SID_DispHvBattLvlOfChrg                                     17
#define COM_SID_DispOfBrkPwrPercRgnMin                                  18
#define COM_SID_DispOfPrpsnMod                                          19
#define COM_SID_DispOfPrpsnPwrPercAct                                   20
#define COM_SID_DispOfPrpsnPwrPercElecMax                               21
#define COM_SID_DoorOpenerDrvrSts                                       22
#define COM_SID_DstEstimdToEmptyForDrvgElec                             23
#define COM_SID_DstEstimdToEmptyForDrvgElecPred                         24
#define COM_SID_DstTrvldHiResl                                          25
#define COM_SID_EngSpdDispd                                             26
#define COM_SID_EpbDrvrDisp                                             27
#define COM_SID_EpbDrvrDispSec                                          28
#define COM_SID_HvBattChrgnTiEstimd                                     29
#define COM_SID_HvBattIDc1                                              30
#define COM_SID_HvBattUDc                                               31
#define COM_SID_HvBattUDc800                                            32
#define COM_SID_IndcrDisp                                               33
#define COM_SID_LVPwrSplyErrSts                                         34
#define COM_SID_LampReqByVehHld                                         35
#define COM_SID_MsgReqByHillDwnCtrl                                     36
#define COM_SID_MvPwrSplyErrSts                                         37
#define COM_SID_OnBdChrgrIAct                                           38
#define COM_SID_OnBdChrgrSt                                             39
#define COM_SID_OnBdChrgrUAct                                           40
#define COM_SID_SetSpdForCrsCtrlFct                                     41
#define COM_SID_SysDirIndcnFailr                                        42
#define COM_SID_TrfcSideSetReq                                          43
// signal group IDs
#define COM_SID_AsyHandsOffIndcr                                        44
#define COM_SID_BrkAndAbsWarnIndcnReq                                   45
#define COM_SID_DrvModEscOff                                            46
#define COM_SID_DrvrPrsntSts                                            47
#define COM_SID_EPWISt                                                  48
#define COM_SID_EpbLampReq                                              49
#define COM_SID_EpbLampReqSec                                           50
#define COM_SID_EscSt                                                   51
#define COM_SID_EscWarnIndcnReq                                         52
#define COM_SID_ExtrLtgSts                                              53
#define COM_SID_PitchAgGlb                                              54
#define COM_SID_PosnFromSatlt                                           55
#define COM_SID_PtTqAtWhlFrntAct                                        56
#define COM_SID_PtTqAtWhlReAct                                          57
#define COM_SID_RoadIncln                                               58
#define COM_SID_RollAgGlb                                               59
#define COM_SID_SecPwrSrcUloWarn                                        60
#define COM_SID_SteerWhlSnsr                                            61
#define COM_SID_SuspPosnVertLe1                                         62
#define COM_SID_SuspPosnVertRi1                                         63
#define COM_SID_ULoWarn                                                 64
#define COM_SID_VehModMngtGlbSafe1                                      65
#define COM_SID_VehSpdAvgIndcd                                          66
#define COM_SID_VehSpdLgt                                               67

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
#define COM_GSID_ExtrLtgStsHiBeam                                       17
#define COM_GSID_ExtrLtgStsHomeSafe                                     18
#define COM_GSID_ExtrLtgStsLoBeam                                       19
#define COM_GSID_ExtrLtgStsPosLiFrnt                                    20
#define COM_GSID_ExtrLtgStsPosLiRe                                      21
#define COM_GSID_ExtrLtgStsReFog                                        22
#define COM_GSID_ExtrLtgStsStopLi                                       23
// signal group PitchAgGlb
#define COM_GSID_PitchAgGlbVal                                          24
// signal group PosnFromSatlt
#define COM_GSID_PosnFromSatltPosnDir                                   25
// signal group PtTqAtWhlFrntAct
#define COM_GSID_PtTqAtWhlFrntActPtTqAtAxleFrntAct                      26
// signal group PtTqAtWhlReAct
#define COM_GSID_PtTqAtWhlReActPtTqAtAxleReAct                          27
// signal group RoadIncln
#define COM_GSID_RoadInclnRoadIncln                                     28
// signal group RollAgGlb
#define COM_GSID_RollAgGlbVal                                           29
// signal group SecPwrSrcUloWarn
#define COM_GSID_SecPwrSrcUloWarnULoWarn                                30
// signal group SteerWhlSnsr
#define COM_GSID_SteerWhlSnsrAg                                         31
// signal group SuspPosnVertLe1
#define COM_GSID_SuspPosnVertLe1Frnt                                    32
#define COM_GSID_SuspPosnVertLe1Re                                      33
// signal group SuspPosnVertRi1
#define COM_GSID_SuspPosnVertRi1SuspPosnVertRiFrnt                      34
#define COM_GSID_SuspPosnVertRi1SuspPosnVertRiRe                        35
// signal group ULoWarn
#define COM_GSID_ULoWarnULoWarn                                         36
// signal group VehModMngtGlbSafe1
#define COM_GSID_VehModMngtGlbSafe1CarModSts1                           37
#define COM_GSID_VehModMngtGlbSafe1UsgModSts                            38
// signal group VehSpdAvgIndcd
#define COM_GSID_VehSpdAvgIndcdVehSpdIndcd                              39
// signal group VehSpdLgt
#define COM_GSID_VehSpdLgtA                                             40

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
#define COM_FID_VddmBackBoneFr30                                        35
#define COM_FID_VddmBackBoneFr39                                        36
#define COM_FID_VddmBackBoneFr41                                        37
#define COM_FID_VgmBackBoneFr02                                         38

#define COM_SIGNAL_TIMEOUT_INTERVAL 50
extern const Com_ConfigType ComConfig;
extern const Com_Arc_Config_type Com_Arc_Config;

#define COM_FR_SLOTID_MAX 1024
extern const ComFrFrame_type * const *ComFrFrameIdMap[COM_FR_SLOTID_MAX];
extern void ComFrFrameIdMap_init();

} // namespace XNL_NAMESPACE

#endif // XNL_NAMESPACE_ECURESOURCE_H
