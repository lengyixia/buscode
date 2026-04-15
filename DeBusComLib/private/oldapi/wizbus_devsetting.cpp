#include "wizbus_devsetting.h"
#include "Debus_DeviceSetting.h"


int wbGetDevNames(wb_int8_t *nameList, wb_uint16_t len)
{
    return GetDevNames(nameList,len);
}

int wbGetChnsByDev(const wb_int8_t *devName, ChannelInfo *info, wb_uint16_t *len)
{
    return GetChnsOfDev(devName, info, len);
}

int wbGetDevFirmware(const wb_int8_t *devname, wb_int8_t *version, wb_uint16_t len)
{
    return GetDevFirmware(devname, version, len);
}

int wbGetDevType(const wb_int8_t *devname, wb_int8_t *type)
{
    return GetDevType(devname, type);
}

int wbSetDevChangeCallBack(DevInfoCallBack cb)
{
    return SetDevChangeCallBack(cb);
}

int wbClearDevChangeCallBack()
{
    return ClearDevChangeCallBack();
}

int wbSendRawDataToDev(const wb_int8_t *devName, wb_uint8_t *rawdata, wb_uint32_t len)
{
    return SendRawDataToDev(devName, rawdata, len);
}

int wbSendRawDataStrToDev(const wb_int8_t *devName, wb_uint8_t *rawdata)
{
    return SendRawDataStrToDev(devName, rawdata);
}

int wbSetRecvDevRawDataCallBack(const wb_int8_t *devName, DevRawDataCallBack cb)
{
    return SetRecvDevRawDataCallBack(devName, cb);
}

int wbClearRecvDevRawDataCallBack(const wb_int8_t *devName)
{
    return ClearRecvDevRawDataCallBack(devName);
}

int wbSendCommandWaitResponse(const wb_int8_t *devName, const wb_uint8_t *cmd, wb_uint32_t cmdLen, wb_uint8_t *resp, wb_uint32_t *respLen, wb_uint32_t maxWaitTime)
{
    return SendCommandWaitResponse(devName, cmd, cmdLen, resp, respLen, maxWaitTime);
}

int wbSendCommandStrWaitResponse(const wb_int8_t *devName, const wb_int8_t *cmd, wb_uint8_t *resp, wb_uint32_t *respLen, wb_uint32_t maxWaitTime)
{
    return SendCommandStrWaitResponse(devName, cmd, resp, respLen, maxWaitTime);
}

int wbEnableEmbeddedEmulation(const wb_int8_t *devName, wb_uint8_t enable)
{
    return EnableEmbeddedEmulation(devName, enable);
}

int wbGetEmbeddedEmulationState(const wb_int8_t *devName, wb_uint8_t *enable)
{
    return GetEmbeddedEmulationState(devName, enable);
}

int wbGetSdCardCrc(const wb_int8_t *devName, wb_uint8_t *crc, wb_uint8_t *len)
{
    return GetSdCardCrc(devName, crc, len);
}

int wbRebootDevice(const wb_int8_t *devName)
{
    return RebootDevice(devName);
}

int wbGetDevChnState(const wb_int8_t *devName, wb_uint8_t *state, wb_uint8_t *len)
{
    return GetDevChnState(devName, state, len);
}

int wbSetTrggerInEnable(const wb_int8_t *devName, wb_uint8_t ifenable)
{
    return SetTrggerInEnable(devName, ifenable);
}

int wbGetTrggerInEnable(const wb_int8_t *devName, wb_uint8_t *state)
{
    return GetTrggerInEnable(devName, state);
}

int wbReadTriggerInState(const wb_int8_t *devName, wb_uint32_t *state)
{
    return ReadTriggerInState(devName, state);
}

int wbSetTriggerInStateChangeCallback(const wb_int8_t *devName, DIInputCallBack cb)
{
    return SetTriggerInStateChangeCallback(devName,  cb);
}

int wbClearTriggerInStateChangeCallback(const wb_int8_t *devName)
{
    return ClearTriggerInStateChangeCallback(devName);
}

int wbClearAllTriggerInStateChangeCallback()
{
    return ClearAllTriggerInStateChangeCallback();
}

int wbSetTriggerOutMode(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t mode)
{
    return SetTriggerOutMode(devName, index, mode);
}

int wbGetTriggerOutMode(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t *mode)
{
    return GetTriggerOutMode(devName, index, mode);
}

int wbSetPwmFrequency(const wb_int8_t *devName, wb_uint8_t index, wb_uint16_t frequency)
{
    return SetPwmFrequency(devName, index, frequency);
}

int wbGetPwmFrequency(const wb_int8_t *devName, wb_uint8_t index, wb_uint16_t *frequency)
{
    return GetPwmFrequency(devName, index, frequency);
}

int wbSetPwmDutyRadio(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t duty)
{
    return SetPwmDutyRadio(devName, index, duty);
}

int wbGetPwmDutyRadio(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t *duty)
{
    return GetPwmDutyRadio(devName, index, duty);
}

int wbSetPwmTrgCanMsg(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t option, wb_uint16_t delay, const TxDataMessage *canMsg)
{
    return SetPwmTrgCanMsg(devName, index, option, delay, canMsg);
}

int wbGetPwmTrgCanMsg(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t *option, wb_uint16_t *delay, RxDataMessage *canMsg)
{
    return GetPwmTrgCanMsg(devName, index, option, delay, canMsg);
}

int wbTriggerOut(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t state)
{
    return TriggerOut(devName, index, state);
}

int wbGetTriggerOutState(const wb_int8_t *devName, wb_uint8_t index, wb_uint8_t *state)
{
    return GetTriggerOutState(devName, index, state);
}

int wbGetMacAddr(const wb_int8_t *devName, wb_uint8_t *addr, wb_uint8_t *len)
{
    return GetMacAddr(devName, addr, len);
}

int wbGetModelName(const wb_int8_t *devName, wb_uint8_t *modelName, wb_uint8_t *len)
{
    return GetModelName(devName, modelName, len);
}

int wbGetCustomName(const wb_int8_t *devName, wb_uint8_t *customName, wb_uint8_t *len)
{
    return GetCustomName(devName, customName, len);
}

int wbGetDeviceFunction(const wb_int8_t *devName, wb_uint32_t *function)
{
    return GetDeviceFunction(devName, function);
}

int wbGetDeviceFunctionFromDevice(const wb_int8_t *devName, wb_uint32_t *function)
{
    return GetDeviceFunctionFromDevice(devName, function);
}

int wbSaveUserConfig(const wb_int8_t *devName)
{
    return SaveUserConfig(devName);
}

int wbRestoreToDefault(const wb_int8_t *devName)
{
    return RestoreToDefault(devName);
}

int wbGetIpSettings(const wb_int8_t *devName, wb_uint32_t *ip, wb_uint32_t *mask, wb_uint32_t *gateway)
{
    return GetIpSettings(devName, ip, mask, gateway);
}

int wbGetVlanSettings(const wb_int8_t *devName, wb_uint16_t *vlanid)
{
    return GetVlanSettings(devName,vlanid);
}

int wbSetIpAddress(const wb_int8_t *devName, wb_uint32_t ip, wb_uint32_t mask, wb_uint32_t gateway)
{
    return SetIpAddress(devName, ip, mask, gateway);
}

int wbSetVlanSettings(const wb_int8_t *devName, wb_uint16_t vlanid)
{
    return SetVlanSettings(devName, vlanid);
}

int wbSetIPV6Address(const wb_int8_t *devName, wb_int8_t *ip, wb_int8_t mask)
{
    return SetIPV6Address(devName, ip, mask);
}

int wbGetIPV6Address(const wb_int8_t *devName, wb_int8_t *ip, wb_uint16_t len, wb_int8_t *mask)
{
    return GetIPV6Address(devName, ip, len, mask);
}

int wbGetUdpPort(const wb_int8_t *devName, wb_uint16_t *port)
{
    return GetUdpPort(devName, port);
}

int wbSetUdpPort(const wb_int8_t *devName, wb_uint16_t port)
{
    return SetUdpPort(devName, port);
}

int wbGetDeviceTime(const wb_int8_t *devName, wb_uint8_t *time, wb_uint8_t len)
{
    return GetDeviceTime(devName, time, len);
}

int wbSetLocalTimeToDevice(const wb_int8_t *devName)
{
    return SetLocalTimeToDevice(devName);
}

int wbSetUserTimeToDevice(const wb_int8_t *devName, wb_int8_t *time)
{
    return SetUserTimeToDevice(devName, time);
}

int wbSetiEngineHighSpeedEnable(const wb_int8_t *devName, bool enable)
{
    return SetDevDriverWorkMode(devName, enable?immediateSendMode:cyclelySendMode);
}

int wbSetEthDeviceWorkMode(const wb_int8_t *devName, char mode)
{
    return SetEthDeviceWorkMode(devName, mode);
}

int wbGetEthDeviceWorkMode(const wb_int8_t *devName, char *mode)
{
    return GetEthDeviceWorkMode(devName, mode);
}

int wbSetEthCPortStatisticEnable(const wb_int8_t *devName, wb_int8_t enable)
{
    return SetEthCPortStatisticEnable(devName, enable);
}

int wbGetEthCPortStatisticEnable(const wb_int8_t *devName, wb_int8_t *enable)
{
    return GetEthCPortStatisticEnable(devName, enable);
}

int wbReadEthCPortStatistic(const wb_int8_t *devName, EthStaticsticData *staticticData, TIMESTAMP *time)
{
    return ReadEthCPortStatistic(devName, staticticData, time);
}
