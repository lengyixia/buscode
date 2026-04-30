#ifndef SDEVDBMANAGER_H
#define SDEVDBMANAGER_H

#include "DeBus_FLEXRAY.h"
#include "memory"
#include <functional>

#ifndef DECL_EXPORT
#if defined(__WIN32__)
#  define DECL_EXPORT     __declspec(dllexport)
#  define DECL_IMPORT     __declspec(dllimport)
#elif defined(__linux__)
#    define DECL_EXPORT     __attribute__((visibility("default")))
#    define DECL_IMPORT     __attribute__((visibility("default")))
#endif
#endif

#if defined(DEBUS_DATABASE_MANAGER_LIBRARY)
#  define DEBUS_DATABASE_EXPORT DECL_EXPORT
#else
#  define DEBUS_DATABASE_EXPORT DECL_IMPORT
#endif

typedef void* PFibex;
typedef void* PDbc;
typedef void* PLdf;
using namespace DeBusDevice;
/*!
 * 给一个flexray端口加载数据库文件
 * \param fibexPath fibex文件路径
 * \return 命令执行结果：-1：未找到文件，0：无错误
 * */
#ifdef __cplusplus
extern "C" {
#endif
typedef void* FileHandle;

//通用
    int  DEBUS_DATABASE_EXPORT dbLoadDatabase(const char* path,c_uint8_t protocol,FileHandle* filehandle);
    int  DEBUS_DATABASE_EXPORT dbUnloadDatabase(FileHandle handle);
    int  DEBUS_DATABASE_EXPORT dbGetFilePtr(FileHandle handle,PFibex* pfibex,int* type);
    int  DEBUS_DATABASE_EXPORT dbGetDatabaseEcuList(FileHandle handle,
                          char* ecuName,
                          c_uint16_t length);
    /// @date: 2026.04.21 change by mahg
    /// @brief: 在程序退出的时候SDK调用清理空间，防止直接退出库出问题（labview）
    int  DEBUS_DATABASE_EXPORT closeAllOpenedDb();
    int DEBUS_DATABASE_EXPORT  dbSetSignalRawValueInDb(FileHandle handle,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    c_int64_t rawValue);

    int DEBUS_DATABASE_EXPORT  dbSetSignalPhyValueInDb(FileHandle handle,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    double phyNalue);

    int DEBUS_DATABASE_EXPORT dbGetSignalRawValueInDb(FileHandle handle,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    c_uint64_t* rawValue);

    int DEBUS_DATABASE_EXPORT dbGetSignalPhyValueInDb(FileHandle handle,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    double* phyValue);

    int  DEBUS_DATABASE_EXPORT dbCalcSignalPhyValueFromRaw(FileHandle handle,
                                                            const char *frameName,
                                                            const char *signalName,
                                                            const uint8_t *rawData,
                                                            const uint16_t rawDataLen,
                                                            double* phyValue);

    int  DEBUS_DATABASE_EXPORT dbCalcSignalRawValueFromRaw(FileHandle handle,
                                                            const char *frameName,
                                                            const char *signalName,
                                                            const uint8_t *rawData,
                                                            const uint16_t rawDataLen,
                                                            c_uint64_t* rawValue);

    int  DEBUS_DATABASE_EXPORT  dbSetSignalPhyValueToFrameRaw(FileHandle handle,
                                                              uint8_t* rawData,
                                                              c_uint16_t dataLen,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              double phyValue);

    int  DEBUS_DATABASE_EXPORT  dbSetSignalRawValueToFrameRaw(FileHandle handle,
                                                              uint8_t* rawData,
                                                              c_uint16_t dataLen,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              c_uint64_t rawValue);

    int DEBUS_DATABASE_EXPORT dbGetAllFrameNamesInDb(FileHandle handle,
                                                   char msgsName[][120],
                                                   int *number);


    int DEBUS_DATABASE_EXPORT dbGetAllFrameNamesInEcu(FileHandle handle,
                                                        const char* ecuName,
                                                        char msgsName[][120],
                                                        int *number,
                                                        bool isOutput);



    int DEBUS_DATABASE_EXPORT dbGetAllSignalNames(FileHandle handle,
                                                    char signalNames[][120],
                                                    int *number);
    int DEBUS_DATABASE_EXPORT dbGetSignalsInFrame(FileHandle handle,
                                                    const char* frameName,
                                                    char signalNames[][120],
                                                    int *length);

    int  DEBUS_DATABASE_EXPORT dbMakeMsgByName(FileHandle handle,
                                                 const char *frameName,
                                                 MessageID& id,
                                                 uByteArray &data
                                                 );
    //通过id 获取frame 名称
    int  DEBUS_DATABASE_EXPORT calcMsgNameById(FileHandle handle,
                                              int cycleCount, //fr使用
                                              MessageID &id,
                                              std::string& msgName
                                              );



    //FR专用
    int DEBUS_DATABASE_EXPORT  dbSaveEcuParaToFile(FileHandle handle,
                                                  const char* ecuName,
                                                  const char* filePath);

    int DEBUS_DATABASE_EXPORT  dbMkSetFrProtocolParaCmd(FileHandle handle,
                                                       const char* ecuName,
                                                       c_uint8_t toSlave, //0：设定主机参数，1：设定从机参数
                                                       std::vector<uByteArray>& cmdlist
                                                       );
    /// @date: 2026.03.25 change by mahg
    /// @brief:根据协议，添加操作编码参数
    int DEBUS_DATABASE_EXPORT dbMkStartSendFrFrameCmd(FileHandle handle,
                               const char *frameName,
                               int index,
                               c_uint8_t option,                              
                              std::vector<uByteArray>& cmdList,
                                c_uint8_t operateCode=0x00,
                                c_uint8_t canBeSaved=0x0);

    int DEBUS_DATABASE_EXPORT dbMkStartSendFrameDataCmd(FileHandle handle,
                                                    int slotid,
                                                    c_uint8_t offset,
                                                    c_uint8_t repetition,
                                                    int index,
                                                    c_uint8_t option, 
                                                    const uByteArray& data,
                                                    std::vector<uByteArray>& cmdList,
                                                    c_uint8_t operateCode=0x00,
                                                    c_uint8_t canBeSaved=0x00
                                                    );


    int DEBUS_DATABASE_EXPORT dbGetFrameInfo(FileHandle handle,
                         const char* frameName,
                         DbFrameInfo *msgInfo);
    int DEBUS_DATABASE_EXPORT dbGetSignalInfo(FileHandle handle,
                          const char* frameName,
                          const char* signalName,
                          DbSignalInfo *signalInfo);




    //E2E相关函数
    int DEBUS_DATABASE_EXPORT dbSetCalcE2eOption(FileHandle handle,
                                                         const char *frameName,
                                                         const CanE2EOption* option);

    int DEBUS_DATABASE_EXPORT dbCalCanE2eData(FileHandle handle,
                                               const char *frameName,
                                               c_uint8_t* data,
                                               c_uint32_t dataLen,
                                               int rollingCounter);



#ifdef __cplusplus
    } // extern "C"
#endif



#endif // WIZBUSFRFIBEX_H
