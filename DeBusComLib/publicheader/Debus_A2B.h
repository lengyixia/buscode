#ifndef DEBUS_A2B_H
#define DEBUS_A2B_H

#include "Debus_Types.h"

/*@author:
 *This file contains interfaces for CAN data transmission and CAN bus settings.
 *The interfaces in this file have undergone certain protocol checks.
 *If you use the interfaces in this file to operate the LIN interface, the function will return an error.
 *If you only need to develop a programme of the CAN bus,
 *using the interfaces in this file can basically meet your development needs.
 *Of course, you can also use interfaces in  Common.h.
 */

using namespace DeBusDevice;
#ifdef __cplusplus
extern "C" {
#endif
DEBUS_EXPORT int     GetA2BChns( c_int8_t *chns,
                            c_uint16_t len);
DEBUS_EXPORT int     OpenA2BChn(const c_int8_t *chnName,
                            c_uint16_t rxQueueSize);
DEBUS_EXPORT int     CloseA2BChn(const c_int8_t *chnName);
DEBUS_EXPORT int     setA2BWorkMode(const c_int8_t *chnName,c_uint8_t asMaster);
DEBUS_EXPORT int     getA2BWorkMode(const c_int8_t *chnName,c_uint8_t* asMaster);
DEBUS_EXPORT int     setAudioOutputSlots(const c_int8_t *chnName,c_uint8_t leftChanSlot,c_uint8_t rightChanSlot);
DEBUS_EXPORT int     getAudioOutputSlots(const c_int8_t *chnName,c_uint8_t* leftChanSlot,c_uint8_t* rightChanSlot);
//volume:db
DEBUS_EXPORT int     setAudioOutputVolume(const c_int8_t *chnName,c_uint8_t isSilent,c_int16_t Volume);
DEBUS_EXPORT int     getAudioOutputVolume(const c_int8_t *chnName,c_uint8_t* isSilent,c_int16_t* Volume);

//source:0:内部，1：aux输入
DEBUS_EXPORT int     setAudioInputSource(const c_int8_t *chnName,c_uint8_t source);
DEBUS_EXPORT int     getAudioInputSource(const c_int8_t *chnName,c_uint8_t* source);

//设置声音注入左右声道映射的slots
DEBUS_EXPORT int     setAudioInputSlotsMapping(const c_int8_t *chnName,
                                               c_uint8_t* leftChanSlot,
                                               c_uint8_t leftChanNumber,
                                               c_uint8_t* rightChanSlot,
                                               c_uint8_t rightChanNumber
                                              );
DEBUS_EXPORT int     getAudioInputSlotsMapping(const c_int8_t *chnName,
                                           c_uint8_t* leftChanSlot,
                                           c_uint8_t* leftChanNumber,
                                           c_uint8_t* rightChanSlot,
                                           c_uint8_t* rightChanNumber
                                           );
//设置声音注入的音量
DEBUS_EXPORT int     setAudioInputVolume(const c_int8_t *chnName,c_uint8_t isSilent,c_int16_t Volume);
DEBUS_EXPORT int     getAudioInputVolume(const c_int8_t *chnName,c_uint8_t* isSilent,c_int16_t* Volume);
//设置内置音源的频率
DEBUS_EXPORT int     setInsideAudioSourceFrequency(const c_int8_t *chnName,c_int16_t Frequency);
DEBUS_EXPORT int     getInsideAudioSourceFrequency(const c_int8_t *chnName,c_int16_t* Frequency);
//设置一个槽(下行/上行)使用多少bit
DEBUS_EXPORT int     setSlotBitSize(const c_int8_t *chnName,c_uint8_t downBitNumber,c_uint8_t upperBitNumber);
DEBUS_EXPORT int     getSlotBitSize(const c_int8_t *chnName,c_uint8_t* downBitNumber,c_uint8_t* upperBitNumber);
//设置上行/下行使用多少个槽
DEBUS_EXPORT int     setSlotsNumber(const c_int8_t *chnName,c_uint8_t downSlotsNumber,c_uint8_t upperSlotsNumber);
DEBUS_EXPORT int     getSlotsNumber(const c_int8_t *chnName,c_uint8_t* downSlotsNumber,c_uint8_t* upperSlotsNumber);

//配置TDM Type
DEBUS_EXPORT int     setTDMPara(const c_int8_t *chnName,c_uint8_t dest,c_uint8_t tdmMode,c_uint8_t tdmSize);
DEBUS_EXPORT int     getTDMPara(const c_int8_t *chnName,c_uint8_t dest,c_uint8_t* tdmMode,c_uint8_t* tdmSize);

//作为主机时，设置某个从节点的线长
DEBUS_EXPORT int     setSlaveNodeWireLength(const c_int8_t *chnName,c_uint8_t slaveIndex,c_uint8_t wireLength);
DEBUS_EXPORT int     getSlaveNodeWireLength(const c_int8_t *chnName,c_uint8_t* wireLength,c_uint8_t* slaveNumber);

//作为主机时，发现从节点,返回从节点的个数
DEBUS_EXPORT int     findSlaveNodes(const c_int8_t *chnName,c_uint8_t* slaveNumber);

//设置将要配置的从节点参数
DEBUS_EXPORT int     setSlavePara(const c_int8_t *chnName,const A2BSlaveNodePara* para,c_uint8_t paraNumber);
DEBUS_EXPORT int     getSlavePara(const c_int8_t *chnName, c_uint8_t slaveIndex, A2BSlaveNodePara* para);

DEBUS_EXPORT int     setLocalNodePara(const c_int8_t *chnName, const A2BLocalNodePara* para);
DEBUS_EXPORT int     setTx1Rx1Enable(const c_int8_t *chnName, c_uint8_t enable);
DEBUS_EXPORT int     getTx1Rx1Enable(const c_int8_t *chnName, c_uint8_t *enable);

DEBUS_EXPORT int     setRespCycle(const c_int8_t *chnName, c_uint8_t respcycle);
//把设置好的从节点参数配置到从节点
DEBUS_EXPORT int     configSlaveParaToNodes(const c_int8_t *chnName);

#ifdef __cplusplus
}
#endif

#endif // DEBUS_A2B_H
