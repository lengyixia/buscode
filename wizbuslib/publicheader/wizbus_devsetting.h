#ifndef WIZBUS_DEVSETTING_H
#define WIZBUS_DEVSETTING_H
#include "wizbus_types.h"
#include "wizbus_message.h"

/*
 *The package includes interfaces for setting common parameters of Wizbus devices.
 *
 */

using namespace wizbus;
#ifdef __cplusplus
extern "C" {
#endif

/*!
 *  Retrieve all devices connectting,
 *  and the list of port names returned is a comma separated string, such as "dev1,dev2".
 *  The application layer parses each device name
 * \param@in/out Chns: user input a pointer of a wb_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetDevNames(wb_int8_t *nameList, wb_uint16_t len);

/*!
 *  Retrieve all avaliable chn of a device,
 *  and the list of port names returned is a comma separated string, such as "dev1,dev2".
 *  The application layer parses each device name
 * \param@in/out Chns: user input a pointer of a wb_int8_t array and function will put the result \Chns here.
 * \param@in len: the size of the array.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetChnsByDev(const wb_int8_t *devName, ChannelInfo* info, wb_uint16_t*len);
/*!
 * Obtain the firmware version of the wizbus
 * \param@in devname: the device's name to be operate
 * \param@in/out version: user input a pointer of a wb_int8_t array and function will put the result \version in it.
 * \param@in len: the size of the array.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbGetDevFirmware(const wb_int8_t *devname, wb_int8_t*version,wb_uint16_t len);

/**
 * @brief wbGetDevType
 * @param devname
 * @param type   which is defined in TagDeviceType
 * @return
 */
WB_SHARED_EXPORT int    wbGetDevType(const wb_int8_t *devname, wb_int8_t*type);

/*!
 *  Set/Clear the callback function for detection device change
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetDevChangeCallBack(DevInfoCallBack cb);
WB_SHARED_EXPORT int    wbClearDevChangeCallBack();

/*!
 *  Send raw data to the lower computer in cmd format as a byte array, such as 0xaf, 0x80, 0xc5
 * \param@in devName: the device's name to be operate
 * \param@in rawdata: a pointer to a byte array
 * \param@in len: byte array's size
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSendRawDataToDev(const wb_int8_t *devName,
                                        wb_uint8_t* rawdata,
                                        wb_uint32_t len
                                        );
/*!
 *  Send raw data to the lower computer in cmd format as a string, such as "af80c5"
 * \param@in devName: the device's name to be operate
 * \param@in rawdata: a pointer to a C string
 * \param@in len: byte array's size
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSendRawDataStrToDev(const wb_int8_t *devName,
                                                    wb_uint8_t* rawdata
                                           );
/*!
 *  Set/clear the callback function for reading device raw data
 * \param@in devname: the dest device to operate
 * \param@in obj: a callback obj
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSetRecvDevRawDataCallBack(const wb_int8_t *devName,
                                                          DevRawDataCallBack cb
                                                 );
WB_SHARED_EXPORT int    wbClearRecvDevRawDataCallBack(const wb_int8_t *devName
                                                   );


/*!
 *  Send raw data to the lower computer and wait for response. The cmd's format is a byte array, such as 0xaf, 0x80, 0xc5
 * \param@in devName: the device's name to be operate
 * \param@in rawdata: a pointer to a byte array
 * \param@in cmdLen: byte array's size
 * \param@in/out resp: a pointer of a byte array and function will put the response in it.
 * \param@in/out respLen: resp byte array's size
 * \param@in maxWaitTime: max waiting for response's time
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSendCommandWaitResponse(const wb_int8_t *devName,
                                               const wb_uint8_t* cmd,
                                               wb_uint32_t cmdLen,
                                               wb_uint8_t* resp,
                                               wb_uint32_t* respLen,
                                               wb_uint32_t maxWaitTime
                                               );


/*!
 *  Send raw data to the lower computer and wait for response. The cmd's format is a string, such as "af80c5"
 * \param@in devName: the device's name to be operate
 * \param@in rawdata: a pointer to a byte array
 * \param@in cmdLen: byte array's size
 * \param@in/out resp: a pointer of a byte array and function will put the response in it.
 * \param@in/out respLen: resp byte array's size
 * \param@in maxWaitTime: max waiting for response's time
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int    wbSendCommandStrWaitResponse(const wb_int8_t *devName,
                                                  const wb_int8_t* cmd,
                                                  wb_uint8_t* resp,
                                                  wb_uint32_t* respLen,
                                                  wb_uint32_t maxWaitTime
                                                  );
/*!
 *  Set the EmbeddedEmulation of a device.
 * \param@in devName: the device's name to be operate
 * \param@in enable: 1:enable,0:diable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbEnableEmbeddedEmulation(const wb_int8_t *devName,wb_uint8_t enable);

/*!
 *  Get the EmbeddedEmulation of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out enable: 1:enable,0:diable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetEmbeddedEmulationState(const wb_int8_t *devName,wb_uint8_t* enable);

/*!
 *  Get the sdcard CRC of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out crc: a pointer of a byte array and function will put the CRC in it.
 * \param@in/out leng: input the array size and output the real CRC size.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetSdCardCrc(const wb_int8_t *devName,wb_uint8_t* crc,wb_uint8_t* len);

/*!
 *  Reboot the device.
 * \param@in devName: the device's name to be operate
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbRebootDevice(const wb_int8_t *devName);

/*!
 *  Get the chn state of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out state: a pointer of a byte array and function will put the state in it.
 * \param@in/out len: input the array size and output the real state size.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetDevChnState(const wb_int8_t *devName,wb_uint8_t* state,wb_uint8_t* len);

/*!
 *  enable/disable the trigger in in the device.
 * \param@in devName: the device's name to be operate
 * \param@in enable: 0:disable,1:enable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetTrggerInEnable(const wb_int8_t *devName,wb_uint8_t ifenable);
/*!
 *  get the trigger in enable state in device.
 * \param@in devName: the device's name to be operate
 * \param@in state: 0:disable,1:enable
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetTrggerInEnable(const wb_int8_t *devName,wb_uint8_t* state);
/*!
 *  read the trigger in state of the device.
 * \param@in devName: the device's name to be operate
 * \param@in/out state: bit0: trigger in 0 state,bit1: trigger in 1 state,...
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbReadTriggerInState(const wb_int8_t *devName,wb_uint32_t* state);

/**
 * @brief wbSetTriggerInStateChangeCallback：注册/清除设备电平采集口状态改变时调用的回调函数
 * @param devName：设备名
 * @param cb：回调函数
 * @return
 */
WB_SHARED_EXPORT int  wbSetTriggerInStateChangeCallback(const wb_int8_t *devName,DIInputCallBack cb);
WB_SHARED_EXPORT int  wbClearTriggerInStateChangeCallback(const wb_int8_t *devName);
/**
 * @brief wbClearAllTriggerInStateChangeCallback：清除所有电平改变回调函数
 * @return
 */
WB_SHARED_EXPORT int  wbClearAllTriggerInStateChangeCallback();

/*!
 *  set the Mode of the trigger out port.
 * \param@in devName: the device's name to be operate
 * \param@in mode: 0: DO mode,1:PWM mode
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetTriggerOutMode(const wb_int8_t *devName,wb_uint8_t index,wb_uint8_t mode);

/*!
 *  get the Mode of the trigger out port.
 * \param@in devName: the device's name to be operate
 * \param@in mode: 0: DO mode,1:PWM mode
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetTriggerOutMode(const wb_int8_t *devName,wb_uint8_t index,wb_uint8_t* mode);

/*!
 *  set the frequency of the PWM,when in PWM mode.
 * \param@in devName: the device's name to be operate
 * \param@in frequency: must be 1-10Khz
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetPwmFrequency(const wb_int8_t *devName,wb_uint8_t index,wb_uint16_t frequency);

/*!
 *  get the frequency of the PWM,when in PWM mode.
 * \param@in devName: the device's name to be operate
 * \param@in/out frequency: must be 1-10Khz
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetPwmFrequency(const wb_int8_t *devName,wb_uint8_t index,wb_uint16_t* frequency);

/*!
 *  Set the duty radio of the PWM,when in PWM mode.
 * \param@in devName: the device's name to be operate
 * \param@in duty: must be 0-100
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetPwmDutyRadio(const wb_int8_t *devName,wb_uint8_t index,wb_uint8_t duty);

/*!
 *  Get the duty radio of the PWM,when in PWM mode.
 * \param@in devName: the device's name to be operate
 * \param@in duty: must be 0-100
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetPwmDutyRadio(const wb_int8_t *devName,wb_uint8_t index,wb_uint8_t* duty);

/*!
 *  set the can msg to send when PWM pulse up or down.
 * \param@in devName: the device's name to be operate
 * \param@in index: 0 or 1
 * \param@in option: 0:disable,1:pulse up,2:pulse down
 * \param@in delay: delay time(ms),inneeded when option is 0.
 * \param@in canMsg: canMsg to be send.inneeded when option is 0.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetPwmTrgCanMsg(const wb_int8_t *devName,
                                              wb_uint8_t index,
                                              wb_uint8_t option,
                                              wb_uint16_t delay=0,
                                              const TxDataMessage* canMsg=nullptr);
/*!
 *  get the can msg to send when PWM pulse up or down.
 * \param@in devName: the device's name to be operate
 * \param@in index: channel
 * \param@in option: 0:disable,1:pulse up,2:pulse down
 * \param@in delay: delay time(ms).
 * \param@in canMsg: canMsg to be send.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetPwmTrgCanMsg(const wb_int8_t *devName,
                                        wb_uint8_t index,
                                        wb_uint8_t* option,
                                        wb_uint16_t* delay,
                                        RxDataMessage* canMsg);

/*!
 *  Drv the Trigger Out port of a device.when in DO mode,output a DO Signal,when in PWM mode,out put a PWM signal
 * \param@in devName: the device's name to be operate
 * \param@in state: 1: output,0 : no output,2:tonggle
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbTriggerOut(const wb_int8_t *devName,wb_uint8_t index,wb_uint8_t state);
WB_SHARED_EXPORT int  wbGetTriggerOutState(const wb_int8_t *devName,wb_uint8_t index,wb_uint8_t* state);
/*!
 *  Get MAC address of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out addr: a pointer of a byte array and function will put the addr in it.
 * \param@in/out len: input the array size and output the real addr size.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetMacAddr(const wb_int8_t *devName,wb_uint8_t* addr,wb_uint8_t* len);

/*!
 *  Get Model name of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out modelName: a pointer of a byte array and function will put the modelName in it.
 * \param@in/out len: input the array size and output the real modelName size.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetModelName(const wb_int8_t *devName, wb_uint8_t* modelName, wb_uint8_t* len);

/*!
 *  Get Custom name of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out modelName: a pointer of a byte array and function will put the customName in it.
 * \param@in/out len: input the array size and output the real customName size.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetCustomName(const wb_int8_t *devName, wb_uint8_t* customName, wb_uint8_t* len);

/*!
 *  Get function list of a device from iEngine.
 * \param@in devName: the device's name to be operate
 * \param@in/out function: a pointer of wb_uint32_t and function will put the result in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetDeviceFunction(const wb_int8_t *devName, wb_uint32_t* function);
/*!
 *  Get function list of a device from slave.
 * \param@in devName: the device's name to be operate
 * \param@in/out function: a pointer of wb_uint32_t and function will put the result in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetDeviceFunctionFromDevice(const wb_int8_t *devName, wb_uint32_t* function);

/*!
 *  Tell the device to save config.
 * \param@in devName: the device's name to be operate
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSaveUserConfig(const wb_int8_t *devName);

/*!
 *  Tell the device to restore to default.
 * \param@in devName: the device's name to be operate
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbRestoreToDefault(const wb_int8_t *devName);

/*!
 *  Get the IPv4 address of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out ip: a pointer of a interger and function will put the ip in it.
 * \param@in/out mask: a pointer of a interger and function will put the mask in it.
 * \param@in/out gateway: a pointer of a interger and function will put the gateway in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetIpSettings(const wb_int8_t *devName,
                                     wb_uint32_t* ip,
                                     wb_uint32_t* mask,
                                     wb_uint32_t* gateway
                                     );

WB_SHARED_EXPORT int  wbGetVlanSettings(const wb_int8_t *devName,
                                     wb_uint16_t* vlanid
                                     );

/*!
 *  Set the IPv4 address of a device.
 * \param@in devName: the device's name to be operate
 * \param@in ip: ip to be set.
 * \param@in mask: mask to be set.
 * \param@in gateway: gateway to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetIpAddress(const wb_int8_t *devName,
                                    wb_uint32_t ip,
                                    wb_uint32_t mask,
                                    wb_uint32_t gateway
                                    );

WB_SHARED_EXPORT int  wbSetVlanSettings(const wb_int8_t *devName,
                                     wb_uint16_t vlanid
                                    );
/**
 * @brief wbSetIPV6Address set theIPV6 addr of a gateway,only used On Module Gateway
 * @param chnName
 * @param ip
 * @param mask
 * @return Function execution result，see wizbus_error.h defined.
 */
WB_SHARED_EXPORT int wbSetIPV6Address(const wb_int8_t *devName,
                                        wb_int8_t* ip,
                                        wb_int8_t mask
                                      );
WB_SHARED_EXPORT int wbGetIPV6Address(const wb_int8_t *devName,
                                        wb_int8_t* ip,
                                        wb_uint16_t len,
                                        wb_int8_t* mask
                                      );
/*!
 *  Get the UDP port of a device.
 * \param@in devName: the device's name to be operate
 * \param@in/out port: a pointer of a interger and function will put the ip in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetUdpPort(const wb_int8_t *devName,
                                  wb_uint16_t* port
                                  );
/*!
 *  Set the UDP port of a device.
 * \param@in devName: the device's name to be operate
 * \param@in port: port to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetUdpPort(const wb_int8_t *devName,
                                  wb_uint16_t port
                                  );
/*!
 *  Get/Set Lower Computer Time,Return yyyy.MM.dd hh:mm:ss format string, accurate to seconds
 * \param@in devName: the device's name to be operate
 * \param@in/out time: a pointer of a byte array and function will put the time in it
 * \param@in len: the byte array's len
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbGetDeviceTime(const wb_int8_t *devName,
                                     wb_uint8_t* time,
                                     wb_uint8_t  len
                                     );
/*!
 *  Set the current system time to the device, accurate to microseconds
 * \param@in devName: the device's name to be operate
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetLocalTimeToDevice(const wb_int8_t *devName
                                            );

/*!
 *  Set user time to the device,the time format must be "yyyy.MM.dd hh:mm:ss"
 * \param@in devName: the device's name to be operate
 * \param@in time: input time string
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetUserTimeToDevice(const wb_int8_t *devName,
                                           wb_int8_t* time
                                           );

/*!
 *  Set iEngine high speed for this device
 * \param@in devName: the device's name to be operate
 * \param@in enable: open/close
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetiEngineHighSpeedEnable(const wb_int8_t *devName,
                                           bool enable
                                           );

/*!
 *  Set/Get the eth device work mode
 * \param@in devName: the device's name to be operate
 * \param@in mode: defined in ENUM EthDevWorkMode
 * \return Function execution result，see wizbus_error.h defined.
 * */
WB_SHARED_EXPORT int  wbSetEthDeviceWorkMode(const wb_int8_t *devName,
                                             char mode
                                            );

WB_SHARED_EXPORT int  wbGetEthDeviceWorkMode(const wb_int8_t *devName,
                                            char* mode
                                            );


//设置以太网网关的电脑口是否统计数据
WB_SHARED_EXPORT int wbSetEthCPortStatisticEnable(const wb_int8_t *devName,wb_int8_t enable);
WB_SHARED_EXPORT int wbGetEthCPortStatisticEnable(const wb_int8_t *devName,wb_int8_t *enable);
WB_SHARED_EXPORT int wbReadEthCPortStatistic(const wb_int8_t *devName,EthStaticsticData* staticticData,TIMESTAMP* time);
#ifdef __cplusplus
} // extern "C"
#endif
#endif // WIZBUS_DEVSETTING_H
