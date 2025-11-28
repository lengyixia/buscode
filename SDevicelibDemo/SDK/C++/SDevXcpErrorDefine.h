#ifndef ERRORDEFINE_H
#define ERRORDEFINE_H

#define XCP_SUCCESS 0
#define XCP_OpenPortFail -1
#define XCP_SendCmdFail -2
#define XCP_RespOverTime -3
#define XCP_DevErrorOccored -4
#define XCP_ConnectFail -5
#define XCP_DevExeFail -6  //下位机返回错误
#define XCP_SeedKeyDLLNotLoaded -7  //没加载计算key的dll
#define XCP_CalKeyFail -8  //没加载计算key的dll
#define XCP_UNLOCK_FAIL -9  //
#define XCP_RESP_DATA_ANALYSIS_FAIL -10  //
#define XCP_BLOCK_DOWNLOAD_FAIL -11  //
#define XCP_VALUE_TYPE_NOT_SUPPORT -12  //
#define XCP_PARAMIT_ERROR -13  //
#define XCP_DEVICE_NOT_SUPPORT -14  //
#define XCP_NEED_MORE_SPACE -15  //
#define XCP_TRANSFER_NOT_SUPPORT -16  //
#define XCP_GET_VALUE_SIZE_ERROR -17  //
#define XCP_ARRAY_INDEX_OVER_RANGE -18  //
#define XCP_INVALID_HANDLE -19  //
#define XCP_SINGLE_BUFFER_NOT_ENABLED -20  //
#define XCP_READ_OVERTIME -21  //
#define XCP_WIZBUS_NOT_SUPPORT -22  //
#define XCP_BUS_NOT_SUPPORT -23  //
#define XCP_UNLOCK_DAQ_FAIL -24  //
#define XCP_UNLOCK_CAL_FAIL -24  //
#define XCP_GET_SEED_FAIL -25  //
#define CHANNEL_HAS_CONFIGED_STIM -26  //
#define CHANNEL_HAS_CONFIGED_DAQ -27  //
#define CHANNEL_NOT_CONFIGED_STIM -28  //
#define STIM_ELEMENT_NOT_CONFIGURED -29  //
#define OVER_RANGE_ERROR -100;
#define XCP_ERROR_UNKNOWN -127 //


//A2L操作相关错误
#define  A2L_ParseFailed   1
#define  A2L_InvalidInput 2
#define  A2L_NullPtr 3
#define  A2L_NotExist 4
#define  A2L_OpenFileFailed 5
#define  A2L_HasMultiEcu 6

#endif // ERRORDEFINE_H
