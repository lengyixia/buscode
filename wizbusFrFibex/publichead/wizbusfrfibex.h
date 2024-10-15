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

    int  WB_WIZBUSFIBEX_EXPORT LoadFibexFile(const char* chnName,const char* fibexPath);
    int  WB_WIZBUSFIBEX_EXPORT SetFibexByChn(const char* chnName,PFibex pfibex);

    int  WB_WIZBUSFIBEX_EXPORT getChnCalcIdFunc(const char* chnName, std::function<void (int, wizbus::MessageID &, std::string &)> &func);
    int  WB_WIZBUSFIBEX_EXPORT UnloadFibexFile(const char* chnName);
    int  WB_WIZBUSFIBEX_EXPORT GetFibexByChn(const char* chnName,PFibex* pfibex);

    int  WB_WIZBUSFIBEX_EXPORT GetFibexEcuList(const char* chnName,
                          char* ecuName,
                          wb_uint16_t length);
    int WB_WIZBUSFIBEX_EXPORT  ExportEcuParaToFile(const char* chnName,
                              const char* ecuName,
                              const char* filePath);
    int WB_WIZBUSFIBEX_EXPORT  ImportEcuParaFromFile(const char* chnName,
                                const char* filePath);
    int WB_WIZBUSFIBEX_EXPORT  mkSetFrProtocolParaCmd(  const char *chnName,
                                const char* ecuName,
                                wb_uint8_t toSlave, //0：设定主机参数，1：设定从机参数
                                std::vector<wbByteArray>& cmdlist
                            );
    int WB_WIZBUSFIBEX_EXPORT  ChangeFrSignalRawValue(const char* chnName,
                                 const char *frameName,
                                 const char *signalName,
                                 wb_int64_t rawValue);
    int WB_WIZBUSFIBEX_EXPORT  ChangeFrSignalPhyValue(const char* chnName,
                                 const char *frameName,
                                 const char *signalName,
                                 double phyNalue);
    int WB_WIZBUSFIBEX_EXPORT mkStartSendFrFrameCmd(const char* chnName,
                               const char *frameName,
                               int index,
                               wb_uint8_t option,
                              std::vector<wbByteArray>& cmdList);

    int WB_WIZBUSFIBEX_EXPORT mkStartSendFrameDataCmd(const char* chnName,
                                                    int slotid,
                                                    wb_uint8_t offset,
                                                    wb_uint8_t repetition,
                                                    int index,
                                                    wb_uint8_t option,
                                                    const wbByteArray& data,
                                                    std::vector<wbByteArray>& cmdList
                                                    );

    int WB_WIZBUSFIBEX_EXPORT GetFrSignalRawValue(const char* chnName,
                              const char *frameName,
                              const char *signalName,
                              wb_uint64_t* rawValue);

    int WB_WIZBUSFIBEX_EXPORT GetFrSignalPhyValue(const char* chnName,
                              const char *frameName,
                              const char *signalName,
                              double* phyValue);
    int WB_WIZBUSFIBEX_EXPORT GetAllFrFrameNames(const char* chnName,
                             char msgsName[][120],
                             int *number);
    int WB_WIZBUSFIBEX_EXPORT GetAllFrFrameNamesInEcu(const char* chnName,
                                                 const char* ecuName,
                                                 char msgsName[][120],
                                                 int *number,
                                                 bool isOutput);
    int WB_WIZBUSFIBEX_EXPORT GetAllFrSignalNames(const char* chnName,
                              char signalNames[][120],
                              int *number);
    int WB_WIZBUSFIBEX_EXPORT GetFrSignalsInFrame(const char* chnName,
                              const char* frameName,
                              char signalNames[][120],
                              int *length);
    int WB_WIZBUSFIBEX_EXPORT GetFrFrameInfo(const char* chnName,
                         const char* frameName,
                         FibexFrameInfo *msgInfo);
    int WB_WIZBUSFIBEX_EXPORT GetFrSignalInfo(const char* chnName,
                          const char* signalName,
                          FibexSignalInfo *signalInfo);

    int WB_WIZBUSFIBEX_EXPORT getMsgIdByName(const char* chnName,const char* frameName,wizbus::MessageID& id);

    int WB_WIZBUSFIBEX_EXPORT getFrameRawData(const char* chnName,
                        const char *frameName,wbByteArray& data);

#ifdef __cplusplus
    } // extern "C"
#endif



#endif // WIZBUSFRFIBEX_H
