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

//Flexray
    int  DEBUS_DATABASE_EXPORT dbLoadFibexFile(const char* chnName,const char* fibexPath);
    int  DEBUS_DATABASE_EXPORT dbSetFibexByChn(const char* chnName,PFibex pfibex);


    int  DEBUS_DATABASE_EXPORT dbUnloadFibexFile(const char* chnName);
    int  DEBUS_DATABASE_EXPORT dbGetFibexByChn(const char* chnName,PFibex* pfibex);


    int  DEBUS_DATABASE_EXPORT dbGetFibexEcuList(const char* chnName,
                          char* ecuName,
                          c_uint16_t length);
    int DEBUS_DATABASE_EXPORT  dbSaveEcuParaToFile(const char* chnName,
                              const char* ecuName,
                              const char* filePath);
    int DEBUS_DATABASE_EXPORT  dbReadEcuParaFromFile(const char* chnName,
                                const char* filePath);
    int DEBUS_DATABASE_EXPORT  dbMkSetFrProtocolParaCmd(  const char *chnName,
                                const char* ecuName,
                                c_uint8_t toSlave, //0：设定主机参数，1：设定从机参数
                                std::vector<uByteArray>& cmdlist
                            );
    int DEBUS_DATABASE_EXPORT  dbSetFrSignalRawValue(const char* chnName,
                                 const char *frameName,
                                 const char *signalName,
                                 c_int64_t rawValue);
    int DEBUS_DATABASE_EXPORT  dbSetFrSignalPhyValue(const char* chnName,
                                 const char *frameName,
                                 const char *signalName,
                                 double phyNalue);

    /// @date: 2026.03.25 change by mahg
    /// @brief:根据协议，添加操作编码参数
    int DEBUS_DATABASE_EXPORT dbMkStartSendFrFrameCmd(const char* chnName,
                               const char *frameName,
                               int index,
                               c_uint8_t option,                              
                              std::vector<uByteArray>& cmdList,
                                c_uint8_t operateCode=0x00,
                                c_uint8_t canBeSaved=0x0);

    int DEBUS_DATABASE_EXPORT dbMkStartSendFrameDataCmd(const char* chnName,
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

    int DEBUS_DATABASE_EXPORT dbGetFrSignalRawValue(const char* chnName,
                              const char *frameName,
                              const char *signalName,
                              c_uint64_t* rawValue);

    int DEBUS_DATABASE_EXPORT dbGetFrSignalPhyValue(const char* chnName,
                              const char *frameName,
                              const char *signalName,
                              double* phyValue);
    int  DEBUS_DATABASE_EXPORT dbCalcFrSignalPhyValueFromRaw(const char* chnName,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              const uint8_t *rawData,
                                                              const uint16_t rawDataLen,
                                                              double* phyValue);
    int  DEBUS_DATABASE_EXPORT dbCalcFrSignalRawValueFromRaw(const char* chnName,
                                                         const char *frameName,
                                                         const char *signalName,
                                                         const uint8_t *rawData,
                                                         const uint16_t rawDataLen,
                                                         c_uint64_t* rawValue);

    int  DEBUS_DATABASE_EXPORT  dbSetFrSignalPhyValueToFrameRaw(const char* chnName,
                                                                   uint8_t* rawData,
                                                                   c_uint16_t dataLen,
                                                                   const char *frameName,
                                                                   const char *signalName,
                                                                   double phyValue);

    int  DEBUS_DATABASE_EXPORT  dbSetFrSignalRawValueToFrameRaw(const char* chnName,
                                                                   uint8_t* rawData,
                                                                   c_uint16_t dataLen,
                                                                   const char *frameName,
                                                                   const char *signalName,
                                                                   c_uint64_t rawValue);

    int DEBUS_DATABASE_EXPORT dbGetAllFrFrameNames(const char* chnName,
                             char msgsName[][120],
                             int *number);

    int DEBUS_DATABASE_EXPORT dbGetAllFrFrameNamesInEcu(const char* chnName,
                                                 const char* ecuName,
                                                 char msgsName[][120],
                                                 int *number,
                                                 bool isOutput);
    int DEBUS_DATABASE_EXPORT dbGetAllFrSignalNames(const char* chnName,
                              char signalNames[][120],
                              int *number);
    int DEBUS_DATABASE_EXPORT dbGetFrSignalsInFrame(const char* chnName,
                              const char* frameName,
                              char signalNames[][120],
                              int *length);
    int DEBUS_DATABASE_EXPORT dbGetFrFrameInfo(const char* chnName,
                         const char* frameName,
                         FibexFrameInfo *msgInfo);
    int DEBUS_DATABASE_EXPORT dbGetFrSignalInfo(const char* chnName,
                          const char* signalName,
                          FibexSignalInfo *signalInfo);

    int DEBUS_DATABASE_EXPORT dbGetMsgIdByName(const char* chnName,const char* frameName,MessageID& id);

    int DEBUS_DATABASE_EXPORT dbGetFrameRawData(const char* chnName,
                        const char *frameName,uByteArray& data);

    int  DEBUS_DATABASE_EXPORT dbGetChnCalcIdFunc(const char* chnName, std::function<void (int, MessageID &, std::string &)> &func);


    //CAN
    int  DEBUS_DATABASE_EXPORT dbLoadDbcFile(const char* chnName,const char* dbcPath);
    int  DEBUS_DATABASE_EXPORT dbSetDbcByChn(const char* chnName,PDbc pdbc);
    int  DEBUS_DATABASE_EXPORT dbUnloadDbcFile(const char* chnName);
    int  DEBUS_DATABASE_EXPORT dbGetDbcByChn(const char* chnName,PDbc* pdbc);
    int  DEBUS_DATABASE_EXPORT dbGetDbcEcuList(const char* chnName,
                                                 char* ecuName,
                                                 c_uint16_t length);
    int  DEBUS_DATABASE_EXPORT dbChangeCanSignalRawValue(const char* chnName,
                                                               const char *frameName,
                                                               const char *signalName,
                                                               c_int64_t rawValue);
    int  DEBUS_DATABASE_EXPORT dbChangeCanSignalPhyValue(const char* chnName,
                                                           const char *frameName,
                                                           const char *signalName,
                                                           double phyNalue);
    int  DEBUS_DATABASE_EXPORT dbMakeCanMsgByName(const char* chnName,
                                                  const char *frameName,
                                                  MessageID& id,
                                                  uByteArray &data
                                                  );
    int  DEBUS_DATABASE_EXPORT dbGetCanSignalRawValue(const char* chnName,
                                                        const char *frameName,
                                                        const char *signalName,
                                                        c_uint64_t* rawValue);
    int  DEBUS_DATABASE_EXPORT dbGetCanSignalPhyValue(const char* chnName,
                                                        const char *frameName,
                                                        const char *signalName,
                                                        double* phyValue);
    int  DEBUS_DATABASE_EXPORT dbCalcCanSignalPhyValueFromRaw(const char* chnName,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              const uint8_t *rawData,
                                                              const uint16_t rawDataLen,
                                                              double* phyValue);
    int  DEBUS_DATABASE_EXPORT dbCalcCanSignalRawValueFromRaw(const char* chnName,
                                                          const char *frameName,
                                                          const char *signalName,
                                                          const uint8_t *rawData,
                                                          const uint16_t rawDataLen,
                                                          c_uint64_t* rawValue);
    int  DEBUS_DATABASE_EXPORT dbGetAllCanFrameNames(const char* chnName,
                                                           char msgsName[][120],
                                                           int *number);
    int  DEBUS_DATABASE_EXPORT dbGetAllCanFrameNamesInEcu(const char* chnName,
                                                            const char* ecuName,
                                                            char msgsName[][120],
                                                            int *number
                                                            );
    int  DEBUS_DATABASE_EXPORT dbGetAllCanSignalNames(const char* chnName,
                                                        char signalNames[][120],
                                                        int *number);
    int  DEBUS_DATABASE_EXPORT dbGetCanSignalsInFrame(const char* chnName,
                                                        const char* frameName,
                                                        char signalNames[][120],
                                                        int *length);

    int  DEBUS_DATABASE_EXPORT dbGetCanChnCalcIdFunc(const char* chnName, std::function<void (int,MessageID &, std::string &)> &func);

    int  DEBUS_DATABASE_EXPORT  dbSetCanSignalPhyValueToFrameRaw(const char* chnName,
                                                        uint8_t* rawData,
                                                        c_uint16_t dataLen,
                                                        const char *frameName,
                                                        const char *signalName,
                                                        double phyValue);

    int  DEBUS_DATABASE_EXPORT  dbSetCanSignalRawValueToFrameRaw(const char* chnName,
                                                                   uint8_t* rawData,
                                                                   c_uint16_t dataLen,
                                                                   const char *frameName,
                                                                   const char *signalName,
                                                                   c_uint64_t phyValue);


     //LIN
     int  DEBUS_DATABASE_EXPORT dbLoadLdfFile(const char* chnName,const char* ldfPath);
     int  DEBUS_DATABASE_EXPORT dbUnloadLdfFile(const char* chnName);
     int  DEBUS_DATABASE_EXPORT dbGetLdfEcuList(const char* chnName,
                                          char* ecuName,
                                          c_uint16_t length);
     int  DEBUS_DATABASE_EXPORT dbSetLdfHandle(const char* chnName,PLdf handle);
     int  DEBUS_DATABASE_EXPORT dbGetLdfHandle(const char* chnName,PLdf* handle);

     int  DEBUS_DATABASE_EXPORT dbChangeLinSignalRawValue(const char* chnName,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    c_int64_t rawValue);

     /*!
 * Modify the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the LDF
 * \param@in signal_name: signal name in the frame.
 * \param@in phyNalue: the dest value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
     int  DEBUS_DATABASE_EXPORT   dbChangeLinSignalPhyValue(const char* chnName,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    double phyNalue);


     int  DEBUS_DATABASE_EXPORT  dbGetLinSignalRawValue(const char* chnName,
                                                 const char *frameName,
                                                 const char *signalName,
                                                 c_uint64_t* rawValue);
     /*!
 * Get the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in/out rawValue: a pionter to a double for putting phy value in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
     int  DEBUS_DATABASE_EXPORT  dbGetLinSignalPhyValue(const char* chnName,
                                                 const char *frameName,
                                                 const char *signalName,
                                                 double* phyValue);

     int  DEBUS_DATABASE_EXPORT  dbGetLinSignalPhyValueFromRaw(const char* chnName,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              const uint8_t *rawData,
                                                              uint16_t rawDataLen,
                                                              double* phyValue);
     int  DEBUS_DATABASE_EXPORT  dbGetLinSignalRawValueFromRaw(const char* chnName,
                                                          const char *frameName,
                                                          const char *signalName,
                                                          const uint8_t *rawData,
                                                          uint16_t rawDataLen,
                                                          c_uint64_t* rawValue);
     int  DEBUS_DATABASE_EXPORT  dbSetLinSignalPhyValueToFrameRaw(const char* chnName,
                                                                uint8_t* rawData,
                                                                c_uint16_t dataLen,
                                                                const char *frameName,
                                                                const char *signalName,
                                                                double phyValue);

     int  DEBUS_DATABASE_EXPORT  dbSetLinSignalRawValueToFrameRaw(const char* chnName,
                                                                uint8_t* rawData,
                                                                c_uint16_t dataLen,
                                                                const char *frameName,
                                                                const char *signalName,
                                                                c_uint64_t rawValue);
     int  DEBUS_DATABASE_EXPORT dbGetAllLinFrameNames(const char* chnName,
                                                char msgsName[][120],
                                                int *number);

     int  DEBUS_DATABASE_EXPORT dbGetAllLinFrameNamesInEcu(const char* chnName,
                                                     const char* ecuName,
                                                     char msgsName[][120],
                                                     int *number
                                                     );
     int  DEBUS_DATABASE_EXPORT dbGetAllLinSignalNames(const char* chnName,
                                                 char signalNames[][120],
                                                 int *number);

     /*!
 * Get the all signals in a frame in the fibex.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frameName: the frame name to be check.
 * \param@in/out signalNames: a Two-dimensional array's pionter,funciton will put msges' names in it.
 * \param@in/out number: input the row number of the two-dimensional array,output the real signals's number.
 * \return Function execution result，see wizbus_error.h defined.
 * */
     int  DEBUS_DATABASE_EXPORT dbGetLinSignalsInFrame(const char* chnName,
                                                 const char* frameName,
                                                 char signalNames[][120],
                                                 int *length);

    int  DEBUS_DATABASE_EXPORT dbGetLinChnCalcIdFunc(const char* chnName, std::function<void (int,MessageID &, std::string &)> &func);

    int  DEBUS_DATABASE_EXPORT dbMakeLinMsgByName(const char* chnName,
                                                   const char *frameName,
                                                    MessageID& id,
                                                   uByteArray &data
                                                   );


    //E2E相关函数
    int DEBUS_DATABASE_EXPORT dbSetCalcE2eOption(const char* chnName,
                                                         const char *frameName,
                                                         const CanE2EOption* option);

    int DEBUS_DATABASE_EXPORT dbCalCanE2eData(const char* chnName,
                                               const char *frameName,
                                               c_uint8_t* data,
                                               c_uint32_t dataLen,
                                               int rollingCounter);

#ifdef __cplusplus
    } // extern "C"
#endif



#endif // WIZBUSFRFIBEX_H
