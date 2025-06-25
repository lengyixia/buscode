#ifndef ZLGCAN_H
#define ZLGCAN_H
#include <iostream>
#include <time.h>
#include "config.h"

#ifndef Q_DECL_EXPORT
#  define Q_DECL_EXPORT     __declspec(dllexport)
#  define Q_DECL_IMPORT     __declspec(dllimport)
#endif

#if defined(SPXLIB_LIBRARY)
#  define SPXLIBSHARED_EXPORT Q_DECL_EXPORT
#else
#  define SPXLIBSHARED_EXPORT //Q_DECL_IMPORT
#endif


#ifdef __cplusplus
extern "C"
{
#endif

#define INVALID_DEVICE_HANDLE 0
SPXLIBSHARED_EXPORT UINT FUNC_CALL WB_GetAllDevice(BYTE *deviceName, UINT len);
SPXLIBSHARED_EXPORT UINT FUNC_CALL WB_SetCanBaudrate(DEVICE_HANDLE hDev, UINT channelIdx, UINT baudrate);
SPXLIBSHARED_EXPORT UINT FUNC_CALL WB_SetCanDataBaudrate(DEVICE_HANDLE hDev, UINT channelIdx, UINT baudrate);
SPXLIBSHARED_EXPORT UINT FUNC_CALL WB_SetCanSamplePoint(DEVICE_HANDLE hDev, UINT channelIdx, float samplePoint);
SPXLIBSHARED_EXPORT UINT FUNC_CALL WB_SetDataCanSamplePoint(DEVICE_HANDLE hDev, UINT channelIdx, float samplePoint);
SPXLIBSHARED_EXPORT DEVICE_HANDLE FUNC_CALL ZCAN_OpenDevice(UINT device_type, UINT device_index, UINT reserved);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_CloseDevice(DEVICE_HANDLE device_handle);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_GetDeviceInf(DEVICE_HANDLE device_handle, ZCAN_DEVICE_INFO* pInfo);

SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_IsDeviceOnLine(DEVICE_HANDLE device_handle);

#define INVALID_CHANNEL_HANDLE 0
SPXLIBSHARED_EXPORT CHANNEL_HANDLE FUNC_CALL ZCAN_InitCAN(DEVICE_HANDLE device_handle, UINT can_index, ZCAN_CHANNEL_INIT_CONFIG* pInitConfig);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_StartCAN(CHANNEL_HANDLE channel_handle);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ResetCAN(CHANNEL_HANDLE channel_handle);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ClearBuffer(CHANNEL_HANDLE channel_handle);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ReadChannelErrInfo(CHANNEL_HANDLE channel_handle, ZCAN_CHANNEL_ERR_INFO* pErrInfo);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ReadChannelStatus(CHANNEL_HANDLE channel_handle, ZCAN_CHANNEL_STATUS* pCANStatus);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_GetReceiveNum(CHANNEL_HANDLE channel_handle, BYTE type);//type:TYPE_CAN, TYPE_CANFD, TYPE_ALL_DATA
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_Transmit(CHANNEL_HANDLE channel_handle, ZCAN_Transmit_Data* pTransmit, UINT len);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_Receive(CHANNEL_HANDLE channel_handle, ZCAN_Receive_Data* pReceive, UINT len, int wait_time DEF(-1));
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_TransmitFD(CHANNEL_HANDLE channel_handle, ZCAN_TransmitFD_Data* pTransmit, UINT len);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ReceiveFD(CHANNEL_HANDLE channel_handle, ZCAN_ReceiveFD_Data* pReceive, UINT len, int wait_time DEF(-1));

SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_TransmitData(DEVICE_HANDLE device_handle, ZCANDataObj* pTransmit, UINT len);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ReceiveData(DEVICE_HANDLE device_handle, ZCANDataObj* pReceive, UINT len, int wait_time DEF(-1));
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetValue(DEVICE_HANDLE device_handle, const char* path, const void* value);
SPXLIBSHARED_EXPORT const void* FUNC_CALL ZCAN_GetValue(DEVICE_HANDLE device_handle, const char* path);

SPXLIBSHARED_EXPORT IProperty* FUNC_CALL GetIProperty(DEVICE_HANDLE device_handle);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ReleaseIProperty(IProperty * pIProperty);

SPXLIBSHARED_EXPORT void FUNC_CALL ZCLOUD_SetServerInfo(const char* httpSvr, unsigned short httpPort, const char* authSvr, unsigned short authPort);
// return 0:success, 1:failure, 2:https error, 3:user login info error, 4:mqtt connection error, 5:no device
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCLOUD_ConnectServer(const char* username, const char* password);
SPXLIBSHARED_EXPORT bool FUNC_CALL ZCLOUD_IsConnected();
// return 0:success, 1:failure
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCLOUD_DisconnectServer();
SPXLIBSHARED_EXPORT const ZCLOUD_USER_DATA* FUNC_CALL ZCLOUD_GetUserData(int update DEF(0));
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCLOUD_ReceiveGPS(DEVICE_HANDLE device_handle, ZCLOUD_GPS_FRAME* pReceive, UINT len, int wait_time DEF(-1));

SPXLIBSHARED_EXPORT CHANNEL_HANDLE FUNC_CALL ZCAN_InitLIN(DEVICE_HANDLE device_handle, UINT can_index, PZCAN_LIN_INIT_CONFIG pLINInitConfig);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_StartLIN(CHANNEL_HANDLE channel_handle);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ResetLIN(CHANNEL_HANDLE channel_handle);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_TransmitLIN(CHANNEL_HANDLE channel_handle, PZCAN_LIN_MSG pSend, UINT Len);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_GetLINReceiveNum(CHANNEL_HANDLE channel_handle);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ReceiveLIN(CHANNEL_HANDLE channel_handle, PZCAN_LIN_MSG pReceive, UINT Len,int WaitTime);

SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetLINSubscribe(CHANNEL_HANDLE channel_handle, PZCAN_LIN_SUBSCIBE_CFG pSend, UINT nSubscribeCount);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetLINPublish(CHANNEL_HANDLE channel_handle, PZCAN_LIN_PUBLISH_CFG pSend, UINT nPublishCount);

SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetCANFDStandard(DEVICE_HANDLE hDev, UINT channelIdx, int canfd_standard);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetAbitBaud(DEVICE_HANDLE hDev, UINT channelIdx, UINT abitbaud);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetDbitBaud(DEVICE_HANDLE hDev, UINT channelIdx, UINT dbitbaud);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetBaudRateCustom(DEVICE_HANDLE hDev, UINT channelIdx, char *RateCustom);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_FilterClear(DEVICE_HANDLE hDev, UINT channelIdx, int clear);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_FilterAck(DEVICE_HANDLE hDev, UINT channelIdx, int ack);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_FilterMode(DEVICE_HANDLE hDev, UINT channelIdx, int send_type);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_FilterStart(DEVICE_HANDLE hDev, UINT channelIdx, char *filter_start);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_FilterEnd(DEVICE_HANDLE hDev, UINT channelIdx, char *filter_end);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetAutoSend(DEVICE_HANDLE hDev, UINT channelIdx, ZCAN_AUTO_TRANSMIT_OBJ *pData);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetAutoSendFD(DEVICE_HANDLE hDev, UINT channelIdx, ZCANFD_AUTO_TRANSMIT_OBJ *pData);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ApplyAutoSend(DEVICE_HANDLE hDev, UINT channelIdx);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ClearAutoSend(DEVICE_HANDLE hDev, UINT channelIdx);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetRecvMerge(DEVICE_HANDLE hDev, UINT channelIdx, UINT enable);

/**
 * @brief UDS诊断请求
 * @param[in] device_handle 设备句柄
 * @param[in] req 请求信息
 * @param[out] resp 响应信息, 可为nullptr, 表示不关心响应数据
 * @param[out] dataBuf 响应数据缓存区, 存放积极响应的诊断数据(不包含SID), 实际长度为resp.positive.data_len
 * @param[in] dataBufSize 响应数据缓存区总大小，如果小于响应诊断数据长度，返回 STATUS_BUFFER_TOO_SMALL
 * @return 执行结果状态
 */
ZCAN_RET_STATUS FUNC_CALL ZCAN_UDS_Request(DEVICE_HANDLE device_handle, const ZCAN_UDS_REQUEST* req, ZCAN_UDS_RESPONSE* resp, BYTE* dataBuf, UINT dataBufSize);


/**
 * @brief UDS诊断控制, 如停止正在执行的UDS请求
 * @param[in] device_handle 设备句柄
 * @param[in] ctrl 控制请求信息
 * @param[out] resp 响应信息, 可为nullptr, 表示不关心响应数据
 * @return 执行结果状态
 */
ZCAN_RET_STATUS FUNC_CALL ZCAN_UDS_Control(DEVICE_HANDLE device_handle, const ZCAN_UDS_CTRL_REQ *ctrl, ZCAN_UDS_CTRL_RESP* resp);

/**
* @brief UDS诊断请求(总)
* @param[in] device_handle 设备句柄
* @param[in] requestData 请求信息
* @param[out] resp 响应信息, 可为nullptr, 表示不关心响应数据
* @param[out] dataBuf 响应数据缓存区, 存放积极响应的诊断数据(不包含SID), 实际长度为resp.positive.data_len
* @param[in] dataBufSize 响应数据缓存区总大小，如果小于响应诊断数据长度，返回 STATUS_BUFFER_TOO_SMALL
*/
ZCAN_RET_STATUS FUNC_CALL ZCAN_UDS_RequestEX(DEVICE_HANDLE device_handle, const ZCANUdsRequestDataObj* requestData, ZCAN_UDS_RESPONSE* resp, BYTE* dataBuf, UINT dataBufSize);


/**
* @brief UDS诊断控制, 如停止正在执行的UDS请求(总)
* @param[in] device_handle 设备句柄
* @param[in] dataType 数据类型
* @param[in] ctrl 控制请求信息
* @param[out] resp 响应信息, 可为nullptr, 表示不关心响应数据
* @return 执行结果状态
*/
ZCAN_RET_STATUS FUNC_CALL ZCAN_UDS_ControlEX(DEVICE_HANDLE device_handle, ZCAN_UDS_DATA_DEF dataType, const ZCAN_UDS_CTRL_REQ *ctrl, ZCAN_UDS_CTRL_RESP* resp);

/*已弃用*/
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_SetLINSlaveMsg(CHANNEL_HANDLE channel_handle, PZCAN_LIN_MSG pSend, UINT nMsgCount);
SPXLIBSHARED_EXPORT UINT FUNC_CALL ZCAN_ClearLINSlaveMsg(CHANNEL_HANDLE channel_handle, BYTE* pLINID, UINT nIDCount);

#ifdef __cplusplus
}
#endif

#endif // DYTOCAN_H
