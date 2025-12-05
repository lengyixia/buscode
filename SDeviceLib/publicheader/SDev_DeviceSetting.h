#ifndef SDEV_DEVICESETTING_H
#define SDEV_DEVICESETTING_H
#include "SDev_Types.h"

/*
 *The package includes interfaces for setting common parameters of Simulation devices.
 *
 */

using namespace SDevice;
#ifdef __cplusplus
extern "C" {
#endif

/*!
 *  Retrieve all devices connectting,
 *  and the list of port names returned is a comma separated string, such as "dev1,dev2".
 *  The application layer parses each device name
 * \param@in/out Chns: user input a pointer of a c_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetDevNames(c_int8_t *nameList, c_uint16_t len);

/*!
 *  Retrieve all avaliable chn of a device,
 *  and the list of port names returned is a comma separated string, such as "dev1,dev2".
 *  The application layer parses each device name
 * \param@in/out Chns: user input a pointer of a c_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetChnsOfDev(const c_int8_t *devName, ChannelInfo* info, c_uint16_t*len);
/*!
 * Obtain the firmware version of the SDevcie
 * \param@in devname: the device's name to be operate
 * \param@in/out version: user input a pointer of a c_int8_t array and function will put the result \version in it.
 * \param@in len: the size of the array.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_GetDevFirmware(const c_int8_t *devname, c_int8_t*version,c_uint16_t len);

/**
 * @brief SDev_GetDevType
 * @param devname
 * @param type   which is defined in TagDeviceType
 * @return
 */
SDEVICE_EXPORT int    SDev_GetDevType(const c_int8_t *devname, c_int8_t*type);

/*!
 *  Set/Clear the callback function for detection device change
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetDevChangeCallBack(DevInfoCallBack cb);
SDEVICE_EXPORT int    SDev_ClearDevChangeCallBack();

/*!
 *  Send raw data to the lower computer in cmd format as a byte array, such as 0xaf, 0x80, 0xc5
 * \param@in devName: the device's name to be operate
 * \param@in rawdata: a pointer to a byte array
 * \param@in len: byte array's size
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SendRawDataToDev(const c_int8_t *devName,
                                        c_uint8_t* rawdata,
                                        c_uint32_t len
                                        );
/*!
 *  Send raw data to the lower computer in cmd format as a string, such as "af80c5"
 * \param@in devName: the device's name to be operate
 * \param@in rawdata: a pointer to a C string
 * \param@in len: byte array's size
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SendRawDataStrToDev(const c_int8_t *devName,
                                                    c_uint8_t* rawdata
                                           );
/*!
 *  Set/clear the callback function for reading device raw data
 * \param@in devname: the dest device to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SetRecvDevRawDataCallBack(const c_int8_t *devName,
                                                          DevRawDataCallBack cb
                                                 );
SDEVICE_EXPORT int    SDev_ClearRecvDevRawDataCallBack(const c_int8_t *devName
                                                   );


/*!
 *  Send raw data to the lower computer and wait for response. The cmd's format is a byte array, such as 0xaf, 0x80, 0xc5
 * \param@in devName: the device's name to be operate
 * \param@in rawdata: a pointer to a byte array
 * \param@in cmdLen: byte array's size
 * \param@in/out resp: a pointer of a byte array and function will put the response in it.
 * \param@in/out respLen: resp byte array's size
 * \param@in maxWaitTime: max waiting for response's time
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SendCommandWaitResponse(const c_int8_t *devName,
                                               const c_uint8_t* cmd,
                                               c_uint32_t cmdLen,
                                               c_uint8_t* resp,
                                               c_uint32_t* respLen,
                                               c_uint32_t maxWaitTime
                                               );


/*!
 *  Send raw data to the lower computer and wait for response. The cmd's format is a string, such as "af80c5"
 * \param@in devName: the device's name to be operate
 * \param@in rawdata: a pointer to a byte array
 * \param@in cmdLen: byte array's size
 * \param@in/out resp: a pointer of a byte array and function will put the response in it.
 * \param@in/out respLen: resp byte array's size
 * \param@in maxWaitTime: max waiting for response's time
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int    SDev_SendCommandStrWaitResponse(const c_int8_t *devName,
                                                  const c_int8_t* cmd,
                                                  c_uint8_t* resp,
                                                  c_uint32_t* respLen,
                                                  c_uint32_t maxWaitTime
                                                  );
/*!
 *  Set the EmbeddedEmulation of a device.
 * \param@in devName: the device's name to be operate
 * \param@in enable: 1:enable,0:diable
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_EnableEmbeddedEmulation(const c_int8_t *devName,c_uint8_t enable);

/*!
 *  Get the EmbeddedEmulation of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out enable: 1:enable,0:diable
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetEmbeddedEmulationState(const c_int8_t *devName,c_uint8_t* enable);

/*!
 *  Get the sdcard CRC of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out crc: a pointer of a byte array and function will put the CRC in it.
 * \param@in/out leng: input the array size and output the real CRC size.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetSdCardCrc(const c_int8_t *devName,c_uint8_t* crc,c_uint8_t* len);

/*!
 *  Reboot the device.
 * \param@in devName: the device's name to be operate
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_RebootDevice(const c_int8_t *devName);

/*!
 *  Get the chn state of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out state: a pointer of a byte array and function will put the state in it.
 * \param@in/out len: input the array size and output the real state size.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetDevChnState(const c_int8_t *devName,c_uint8_t* state,c_uint8_t* len);

/*!
 *  enable/disable the trigger in in the device.
 * \param@in devName: the device's name to be operate
 * \param@in enable: 0:disable,1:enable
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetTrggerInEnable(const c_int8_t *devName,c_uint8_t ifenable);
/*!
 *  get the trigger in enable state in device.
 * \param@in devName: the device's name to be operate
 * \param@in state: 0:disable,1:enable
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetTrggerInEnable(const c_int8_t *devName,c_uint8_t* state);
/*!
 *  read the trigger in state of the device.
 * \param@in devName: the device's name to be operate
 * \param@in/out state: bit0: trigger in 0 state,bit1: trigger in 1 state,...
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_ReadTriggerInState(const c_int8_t *devName,c_uint32_t* state);

/**
 * @brief 注册/清除设备DI采集口状态改变时调用的回调函数
 * @param devName：设备名
 * @param cb：回调函数
 * @return
 */
SDEVICE_EXPORT int  SDev_SetTriggerInStateChangeCallback(const c_int8_t *devName,DIInputCallBack cb);
SDEVICE_EXPORT int  SDev_ClearTriggerInStateChangeCallback(const c_int8_t *devName);
/**
 * @brief 清除所有DI采集回调函数
 * @return
 */
SDEVICE_EXPORT int  SDev_ClearAllTriggerInStateChangeCallback();

/*!
 *  set the Mode of the trigger out port.
 * \param@in devName: the device's name to be operate
 * \param@in mode: 0: DO mode,1:PWM mode
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetTriggerOutMode(const c_int8_t *devName,c_uint8_t index,c_uint8_t mode);

/*!
 *  get the Mode of the trigger out port.
 * \param@in devName: the device's name to be operate
 * \param@in mode: 0: DO mode,1:PWM mode
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetTriggerOutMode(const c_int8_t *devName,c_uint8_t index,c_uint8_t* mode);

/*!
 *  set the frequency of the PWM,when in PWM mode.
 * \param@in devName: the device's name to be operate
 * \param@in frequency: must be 1-10Khz
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetPwmFrequency(const c_int8_t *devName,c_uint8_t index,c_uint16_t frequency);

/*!
 *  get the frequency of the PWM,when in PWM mode.
 * \param@in devName: the device's name to be operate
 * \param@in/out frequency: must be 1-10Khz
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetPwmFrequency(const c_int8_t *devName,c_uint8_t index,c_uint16_t* frequency);

/*!
 *  Set the duty radio of the PWM,when in PWM mode.
 * \param@in devName: the device's name to be operate
 * \param@in duty: must be 0-100
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetPwmDutyRadio(const c_int8_t *devName,c_uint8_t index,c_uint8_t duty);

/*!
 *  Get the duty radio of the PWM,when in PWM mode.
 * \param@in devName: the device's name to be operate
 * \param@in duty: must be 0-100
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetPwmDutyRadio(const c_int8_t *devName,c_uint8_t index,c_uint8_t* duty);

/*!
 *  set the can msg to send when PWM pulse up or down.
 * \param@in devName: the device's name to be operate
 * \param@in index: 0 or 1
 * \param@in option: 0:disable,1:pulse up,2:pulse down
 * \param@in delay: delay time(ms),inneeded when option is 0.
 * \param@in canMsg: canMsg to be send.inneeded when option is 0.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetPwmTrgCanMsg(const c_int8_t *devName,
                                              c_uint8_t index,
                                              c_uint8_t option,
                                              c_uint16_t delay=0,
                                              const TxDataMessage* canMsg=nullptr);
/*!
 *  get the can msg to send when PWM pulse up or down.
 * \param@in devName: the device's name to be operate
 * \param@in index: channel
 * \param@in option: 0:disable,1:pulse up,2:pulse down
 * \param@in delay: delay time(ms).
 * \param@in canMsg: canMsg to be send.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetPwmTrgCanMsg(const c_int8_t *devName,
                                        c_uint8_t index,
                                        c_uint8_t* option,
                                        c_uint16_t* delay,
                                        RxDataMessage* canMsg);

/*!
 *  Drv the Trigger Out port of a device.when in DO mode,output a DO Signal,when in PWM mode,out put a PWM signal
 * \param@in devName: the device's name to be operate
 * \param@in state: 1: output,0 : no output,2:tonggle
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_TriggerOut(const c_int8_t *devName,c_uint8_t index,c_uint8_t state);
SDEVICE_EXPORT int  SDev_GetTriggerOutState(const c_int8_t *devName,c_uint8_t index,c_uint8_t* state);
/*!
 *  Get MAC address of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out addr: a pointer of a byte array and function will put the addr in it.
 * \param@in/out len: input the array size and output the real addr size.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetMacAddr(const c_int8_t *devName,c_uint8_t* addr,c_uint8_t* len);

/*!
 *  Get Model name of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out modelName: a pointer of a byte array and function will put the modelName in it.
 * \param@in/out len: input the array size and output the real modelName size.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetModelName(const c_int8_t *devName, c_uint8_t* modelName, c_uint8_t* len);

/*!
 *  Get Custom name of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out modelName: a pointer of a byte array and function will put the customName in it.
 * \param@in/out len: input the array size and output the real customName size.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetCustomName(const c_int8_t *devName, c_uint8_t* customName, c_uint8_t* len);

/*!
 *  Get function list of a device from iEngine.
 * \param@in devName: the device's name to be operate
 * \param@in/out function: a pointer of c_uint32_t and function will put the result in it.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetDeviceFunction(const c_int8_t *devName, c_uint32_t* function);
/*!
 *  Get function list of a device from slave.
 * \param@in devName: the device's name to be operate
 * \param@in/out function: a pointer of c_uint32_t and function will put the result in it.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetDeviceFunctionFromDevice(const c_int8_t *devName, c_uint32_t* function);

/*!
 *  Tell the device to save config.
 * \param@in devName: the device's name to be operate
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SaveUserConfig(const c_int8_t *devName);

/*!
 *  Tell the device to restore to default.
 * \param@in devName: the device's name to be operate
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_RestoreToDefault(const c_int8_t *devName);

/*!
 *  Get the IPv4 address of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out ip: a pointer of a interger and function will put the ip in it.
 * \param@in/out mask: a pointer of a interger and function will put the mask in it.
 * \param@in/out gateway: a pointer of a interger and function will put the gateway in it.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetIpSettings(const c_int8_t *devName,
                                     c_uint32_t* ip,
                                     c_uint32_t* mask,
                                     c_uint32_t* gateway
                                     );

/*!
 * \brief SDev_GetVlanSettings :读取下位机VLAN
 * \param devName
 * \param vlanid
 * \return
 */
SDEVICE_EXPORT int  SDev_GetVlanSettings(const c_int8_t *devName,
                                     c_uint16_t* vlanid
                                     );

/*!
 *  Set the IPv4 address of a device.
 * \param@in devName: the device's name to be operate
 * \param@in ip: ip to be set.
 * \param@in mask: mask to be set.
 * \param@in gateway: gateway to be set.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetIpAddress(const c_int8_t *devName,
                                    c_uint32_t ip,
                                    c_uint32_t mask,
                                    c_uint32_t gateway
                                    );

/*!
 * \brief SDev_SetVlanSettings :设定下位机的VLAN,有些型号设备不支持VLAN设定
 * \param devName
 * \param vlanid
 * \return
 */
SDEVICE_EXPORT int  SDev_SetVlanSettings(const c_int8_t *devName,
                                     c_uint16_t vlanid
                                    );
/**
 * @brief set/get theIPV6 addr of a gateway,only used On Module Gateway
 * @param chnName
 * @param ip
 * @param mask
 * @return Function execution result，see ReturnCode defined.
 */
SDEVICE_EXPORT int SDev_SetIPV6Address(const c_int8_t *devName,
                                        c_int8_t* ip,
                                        c_int8_t mask
                                      );
SDEVICE_EXPORT int SDev_GetIPV6Address(const c_int8_t *devName,
                                        c_int8_t* ip,
                                        c_uint16_t len,
                                        c_int8_t* mask
                                      );
/*!
 *  Get the UDP port of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out port: a pointer of a interger and function will put the ip in it.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetUdpPort(const c_int8_t *devName,
                                  c_uint16_t* port
                                  );
/*!
 *  Set the UDP port of a device.
 * \param@in devName: the device's name to be operate
 * \param@in port: port to be set.
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetUdpPort(const c_int8_t *devName,
                                  c_uint16_t port
                                  );
/*!
 *  Get/Set Lower Computer Time,Return yyyy.MM.dd hh:mm:ss format string, accurate to seconds
 * \param@in devName: the device's name to be operate
 * \param@in/out time: a pointer of a byte array and function will put the time in it
 * \param@in len: the byte array's len
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_GetDeviceTime(const c_int8_t *devName,
                                     c_uint8_t* time,
                                     c_uint8_t  len
                                     );
/*!
 *  Set the current system time to the device, accurate to microseconds
 * \param@in devName: the device's name to be operate
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetLocalTimeToDevice(const c_int8_t *devName
                                            );

/*!
 *  Set user time to the device,the time format must be "yyyy.MM.dd hh:mm:ss"
 * \param@in devName: the device's name to be operate
 * \param@in time: input time string
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetUserTimeToDevice(const c_int8_t *devName,
                                           c_int8_t* time
                                           );

/*!
 *  Set iEngine high speed for this device
 * \param@in devName: the device's name to be operate
 * \param@in enable: open/close
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetiEngineHighSpeedEnable(const c_int8_t *devName,
                                           bool enable
                                           );

/*!
 *  Set/Get the eth device work mode
 * \param@in devName: the device's name to be operate
 * \param@in mode: defined in ENUM EthDevWorkMode
 * \return Function execution result，see ReturnCode defined.
 * */
SDEVICE_EXPORT int  SDev_SetEthDeviceWorkMode(const c_int8_t *devName,
                                             char mode
                                            );

SDEVICE_EXPORT int  SDev_GetEthDeviceWorkMode(const c_int8_t *devName,
                                            char* mode
                                            );


//设置以太网网关的电脑口是否统计数据
/*!
 * \brief SDev_SetEthCPortStatisticEnable:使能/禁用以太网的C口(与上位机连接的口)数据统计功能
 * \param devName
 * \param enable
 * \return
 */
SDEVICE_EXPORT int SDev_SetEthCPortStatisticEnable(const c_int8_t *devName,c_int8_t enable);
SDEVICE_EXPORT int SDev_GetEthCPortStatisticEnable(const c_int8_t *devName,c_int8_t *enable);
/*!
 * \brief SDev_ReadEthCPortStatistic:读取以太网的C口的统计数据
 * \param devName
 * \param staticticData
 * \param time:
 * \return
 */
SDEVICE_EXPORT int SDev_ReadEthCPortStatistic(const c_int8_t *devName,EthStaticsticData* staticticData,TIMESTAMP* time);
#ifdef __cplusplus
} // extern "C"
#endif
#endif // SDEV_DEVICESETTING_H
