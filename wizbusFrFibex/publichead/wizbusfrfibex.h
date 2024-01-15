#ifndef WIZBUSFRFIBEX_H
#define WIZBUSFRFIBEX_H

#include "wizbus_FixbexType.h"
#include "memory"
#include <functional>
#include "wizbus_message.h"

#ifndef DECL_EXPORT
#  define DECL_EXPORT     __declspec(dllexport)
#  define DECL_IMPORT     __declspec(dllimport)
#endif

#if defined(WIZBUS_FRFIBEX_LIBRARY)
#  define WB_WIZBUSFIBEX_EXPORT DECL_EXPORT
#else
#  define WB_WIZBUSFIBEX_EXPORT DECL_IMPORT
#endif

typedef void* PFibex;
/*!
 * 给一个flexray端口加载数据库文件
 * \param fibexPath fibex文件路径
 * \return 命令执行结果：-1：未找到文件，0：无错误
 * */
#ifdef __cplusplus
extern "C" {
#endif

    int   LoadFibexFile(const char* chnName,const char* fibexPath);
    int   getChnCalcIdFunc(const char* chnName,std::function<void (wizbus::MessageID &id, std::string &framename)>& func);
    int   UnloadFibexFile(const char* chnName);
    int   GetFibexByChn(const char* chnName,PFibex* pfibex);
    int   GetFibexEcuList(const char* chnName,
                          char* ecuName,
                          wb_uint16_t length);
    int   ExportEcuParaToFile(const char* chnName,
                              const char* ecuName,
                              const char* filePath);
    int   ImportEcuParaFromFile(const char* chnName,
                                const char* filePath);
    int   mkSetFrProtocolParaCmd(  const char *chnName,
                                const char* ecuName,
                                wb_uint8_t toSlave, //0：设定主机参数，1：设定从机参数
                                std::vector<wbByteArray>& cmdlist
                            );
    int   ChangeFrSignalRawValue(const char* chnName,
                                 const char *frameName,
                                 const char *signalName,
                                 wb_int64_t rawValue);
    int   ChangeFrSignalPhyValue(const char* chnName,
                                 const char *frameName,
                                 const char *signalName,
                                 double phyNalue);
    int  mkStartSendFrFrameCmd(const char* chnName,
                               const char *frameName,
                               int index,
                              std::vector<wbByteArray>& cmdList);

    int  GetFrSignalRawValue(const char* chnName,
                              const char *frameName,
                              const char *signalName,
                              wb_uint64_t* rawValue);

    int  GetFrSignalPhyValue(const char* chnName,
                              const char *frameName,
                              const char *signalName,
                              double* phyValue);
    int GetAllFrFrameNames(const char* chnName,
                             char msgsName[][120],
                             int *number);
    int GetAllFrSignalNames(const char* chnName,
                              char signalNames[][120],
                              int *number);
    int GetFrSignalsInFrame(const char* chnName,
                              const char* frameName,
                              char signalNames[][120],
                              int *length);
    int GetFrFrameInfo(const char* chnName,
                         const char* frameName,
                         FibexFrameInfo *msgInfo);
    int GetFrSignalInfo(const char* chnName,
                          const char* signalName,
                          FibexSignalInfo *signalInfo);

    int getMsgIdByName(const char* chnName,const char* frameName,wizbus::MessageID& id);

    int getFrameRawData(const char* chnName,
                        const char *frameName,wbByteArray& data);

#ifdef __cplusplus
    } // extern "C"
#endif



#endif // WIZBUSFRFIBEX_H
