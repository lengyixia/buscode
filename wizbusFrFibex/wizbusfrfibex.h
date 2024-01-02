#ifndef WIZBUSFRFIBEX_H
#define WIZBUSFRFIBEX_H

#include "wizbus_flexray.h"
#include "fbframes.h"

typedef void* PFibex;
/*!
 * 给一个flexray端口加载数据库文件
 * \param fibexPath fibex文件路径
 * \return 命令执行结果：-1：未找到文件，0：无错误
 * */
#ifdef __cplusplus
extern "C" {
#endif
//wbOpenFibexFile->wbLoadFibexFile
WB_SHARED_EXPORT int   wbOpenFibexFile(const char* chnName,const char* fibexPath);

//wbCloseFibexFile->wbUnLoadFibexFile
WB_SHARED_EXPORT int   wbCloseFibexFile(const char* chnName);

/*!
 *  获取该端口已经打开的 febex 数据库的句柄
 * \param fibexPath fibex文件路径
 * \return 命令执行结果：-1：未找到文件，0：无错误
 * */
WB_SHARED_EXPORT int   wbGetFibexByChn(const char* chnName,PFibex* pfibex);
/*!
 * 获取fibex数据库中ecu节点的信息
 * \param ecuname 分配的存储名字的空间，返回一个C风格字符串，名字间以 ',' 分隔，如 "CEM,VGM,ASDM"
 * \param length 分配的接收数组的长度
 * \return 命令执行结果：-1：未载入数据库，-2：xml数据库错误，-3：ecu节点名错误（未找到）；0：无错误
 * */
WB_SHARED_EXPORT int   wbGetFibexEcuList(const char* chnName,
                                         char* ecuName,
                                         wb_uint16_t length);

/*!
 * 把数据库中节点配置信息导出到文件
 * \param ecuname 节点名
 * \param filePath 导出的文件路径
 * \return 命令执行结果：-1：未载入数据库，-2：xml数据库错误，-3：ecu节点名错误（未找到）；0：无错误
 * */
//wbExportControllerOptiontToFile->ControllerOptiont:EcuPara
WB_SHARED_EXPORT int   wbExportControllerOptiontToFile(const char* chnName,
                                                       const char* ecuName,
                                                       const char* filePath);
WB_SHARED_EXPORT int   wbImportControllerOptiontToFile(const char* chnName,
                                                     const char* filePath);

/*!
 * 配置wizbus flexray 通讯参数
 * \param portname 要配置的Fr端口
 * \param ecuname 数据库中节点的名字
 * \param toSlave 是否配置到从机，对于 5282，内部有2个felxray，从机只作为冷启动节点使用，无法对外通信；
 * 对于5252，内部只有1个 flexray，该参数设为false
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
//wbSetFrControllerOption->wbSetFrProtocolPara
WB_SHARED_EXPORT int   wbSetFrControllerOption(       const char *chnName,
                                                      const char* ecuName,
                                                      wb_uint8_t toSlave //0：设定主机参数，1：设定从机参数
                                                      );

/*!
 * 修改一个信号的raw 值，如果之前信号已经配置到下位机，会更新下位机中信号的值
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \param signal_name 数据库该帧中信号的的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
//保留1个
WB_SHARED_EXPORT int   wbChangeFrSignalRawValue(const char* chnName,
                                              const char *frameName,
                                              const char *signalName,
                                              wb_uint64_t rawValue);
WB_SHARED_EXPORT int   wbChangeFrSignalSignedRawValue(const char* chnName,
                                              const char *frameName,
                                              const char *signalName,
                                              wb_int64_t rawValue);

/*!
 * 修改一个信号的phy 值，如果之前信号已经配置到下位机，会更新下位机中信号的值
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \param signal_name 数据库该帧中信号的的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int   wbChangeFrSignalPhyValue(const char* chnName,
                                                const char *frameName,
                                                const char *signalName,
                                                double phyNalue);

/*!
 * 把一帧数据配置到下位机，下位机将开始发送此帧数据
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbStartSendFrFrame(const char* chnName,
                                      const char *frameName);
/*!
 * 从下位机中删除此帧，下位机将停止发送此帧数据
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbStopSendFrFrame(const char* chnName,
                                      const char *frameName);

/*!
 * 保存一帧数据到下位机，下位机会在上电时自动发送
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbSaveFrFrameToDevice(const char* chnName,
                                         const char *frameName);
/*!
 * 从下位机中删除已经保存的一帧数据
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbDelSavedFrFrameFromDevice(const char* chnName,
                                         const char *frameName);
/*!
 * 删除下位机中所有的已经保存的数据
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbDelAllSavedFrFrameFromDevice(const char* chnName
                                               );


/*!
 * 读取一个信号的raw值
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbGetFrSignalRawValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           wb_uint64_t* rawValue);
/*!
 * 读取一个信号的phy值
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int  wbGetFrSignalPhyValue(const char* chnName,
                                           const char *frameName,
                                           const char *signalName,
                                           double* phyValue);

/*!
 * 读取数据库中定义的所有消息列表
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int wbGetAllFrFrameNames(const char* chnName,
                                          char msgsName[][120],
                                          int *number);
/*!
 * 读取数据库中定义的所有消息列表
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int wbGetAllFrSignalNames(const char* chnName,
                                           char signalNames[][120],
                                           int *number);

/*!
 *  获取一帧消息中的所有信号
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int wbGetFrSignalsInFrame(const char* chnName,
                                           const char* frameName,
                                           char signalNames[][120],
                                           int *length);

/*!
 *  获取一帧消息的详细信息
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int wbGetFrFrameInfo(const char* chnName,
                                      const char* frameName,
                                      FibexFrameInfo *msgInfo);
/*!
 *  获取一个信号的详细信息
 * \param portname 要配置的Fr端口
 * \param frame_name 数据库中帧的名字
 * \return 命令执行结果：-1：未载入数据库，-2：分配的数组空间过短，0：无错误
 * */
WB_SHARED_EXPORT int wbGetFrSignalInfo(const char* chnName,
                                       const char* signalName,
                                       FibexSignalInfo *signalInfo);
#ifdef __cplusplus
} // extern "C"
#endif
#endif // WIZBUSFRFIBEX_H
