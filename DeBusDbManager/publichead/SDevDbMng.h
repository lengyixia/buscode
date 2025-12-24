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

#if defined(SDEV_DATABASE_MANAGER_LIBRARY)
#  define SDEV_DATABASE_EXPORT DECL_EXPORT
#else
#  define SDEV_DATABASE_EXPORT DECL_IMPORT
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
    int  SDEV_DATABASE_EXPORT LoadFibexFile(const char* chnName,const char* fibexPath);
    int  SDEV_DATABASE_EXPORT SetFibexByChn(const char* chnName,PFibex pfibex);


    int  SDEV_DATABASE_EXPORT UnloadFibexFile(const char* chnName);
    int  SDEV_DATABASE_EXPORT GetFibexByChn(const char* chnName,PFibex* pfibex);


    int  SDEV_DATABASE_EXPORT GetFibexEcuList(const char* chnName,
                          char* ecuName,
                          c_uint16_t length);
    int SDEV_DATABASE_EXPORT  ExportEcuParaToFile(const char* chnName,
                              const char* ecuName,
                              const char* filePath);
    int SDEV_DATABASE_EXPORT  ImportEcuParaFromFile(const char* chnName,
                                const char* filePath);
    int SDEV_DATABASE_EXPORT  mkSetFrProtocolParaCmd(  const char *chnName,
                                const char* ecuName,
                                c_uint8_t toSlave, //0：设定主机参数，1：设定从机参数
                                std::vector<uByteArray>& cmdlist
                            );
    int SDEV_DATABASE_EXPORT  ChangeFrSignalRawValue(const char* chnName,
                                 const char *frameName,
                                 const char *signalName,
                                 c_int64_t rawValue);
    int SDEV_DATABASE_EXPORT  ChangeFrSignalPhyValue(const char* chnName,
                                 const char *frameName,
                                 const char *signalName,
                                 double phyNalue);
    int SDEV_DATABASE_EXPORT mkStartSendFrFrameCmd(const char* chnName,
                               const char *frameName,
                               int index,
                               c_uint8_t option,
                              std::vector<uByteArray>& cmdList);

    int SDEV_DATABASE_EXPORT mkStartSendFrameDataCmd(const char* chnName,
                                                    int slotid,
                                                    c_uint8_t offset,
                                                    c_uint8_t repetition,
                                                    int index,
                                                    c_uint8_t option,
                                                    const uByteArray& data,
                                                    std::vector<uByteArray>& cmdList
                                                    );

    int SDEV_DATABASE_EXPORT GetFrSignalRawValue(const char* chnName,
                              const char *frameName,
                              const char *signalName,
                              c_uint64_t* rawValue);

    int SDEV_DATABASE_EXPORT GetFrSignalPhyValue(const char* chnName,
                              const char *frameName,
                              const char *signalName,
                              double* phyValue);
    int  SDEV_DATABASE_EXPORT CalcFrSignalPhyValueFromRaw(const char* chnName,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              const uint8_t *rawData,
                                                              const uint16_t rawDataLen,
                                                              double* phyValue);
    int  SDEV_DATABASE_EXPORT CalcFrSignalRawValueFromRaw(const char* chnName,
                                                         const char *frameName,
                                                         const char *signalName,
                                                         const uint8_t *rawData,
                                                         const uint16_t rawDataLen,
                                                         c_uint64_t* rawValue);

    int  SDEV_DATABASE_EXPORT  SetFrSignalPhyValueToFrameRaw(const char* chnName,
                                                                   uint8_t* rawData,
                                                                   c_uint16_t dataLen,
                                                                   const char *frameName,
                                                                   const char *signalName,
                                                                   double phyValue);

    int  SDEV_DATABASE_EXPORT  SetFrSignalRawValueToFrameRaw(const char* chnName,
                                                                   uint8_t* rawData,
                                                                   c_uint16_t dataLen,
                                                                   const char *frameName,
                                                                   const char *signalName,
                                                                   c_uint64_t rawValue);

    int SDEV_DATABASE_EXPORT GetAllFrFrameNames(const char* chnName,
                             char msgsName[][120],
                             int *number);

    int SDEV_DATABASE_EXPORT GetAllFrFrameNamesInEcu(const char* chnName,
                                                 const char* ecuName,
                                                 char msgsName[][120],
                                                 int *number,
                                                 bool isOutput);
    int SDEV_DATABASE_EXPORT GetAllFrSignalNames(const char* chnName,
                              char signalNames[][120],
                              int *number);
    int SDEV_DATABASE_EXPORT GetFrSignalsInFrame(const char* chnName,
                              const char* frameName,
                              char signalNames[][120],
                              int *length);
    int SDEV_DATABASE_EXPORT GetFrFrameInfo(const char* chnName,
                         const char* frameName,
                         FibexFrameInfo *msgInfo);
    int SDEV_DATABASE_EXPORT GetFrSignalInfo(const char* chnName,
                          const char* signalName,
                          FibexSignalInfo *signalInfo);

    int SDEV_DATABASE_EXPORT getMsgIdByName(const char* chnName,const char* frameName,MessageID& id);

    int SDEV_DATABASE_EXPORT getFrameRawData(const char* chnName,
                        const char *frameName,uByteArray& data);

    int  SDEV_DATABASE_EXPORT getChnCalcIdFunc(const char* chnName, std::function<void (int, MessageID &, std::string &)> &func);


    //CAN
    int  SDEV_DATABASE_EXPORT LoadDbcFile(const char* chnName,const char* dbcPath);
    int  SDEV_DATABASE_EXPORT SetDbcByChn(const char* chnName,PDbc pdbc);
    int  SDEV_DATABASE_EXPORT UnloadDbcFile(const char* chnName);
    int  SDEV_DATABASE_EXPORT GetDbcByChn(const char* chnName,PDbc* pdbc);
    int  SDEV_DATABASE_EXPORT GetDbcEcuList(const char* chnName,
                                                 char* ecuName,
                                                 c_uint16_t length);
    int  SDEV_DATABASE_EXPORT ChangeCanSignalRawValue(const char* chnName,
                                                               const char *frameName,
                                                               const char *signalName,
                                                               c_int64_t rawValue);
    int  SDEV_DATABASE_EXPORT ChangeCanSignalPhyValue(const char* chnName,
                                                           const char *frameName,
                                                           const char *signalName,
                                                           double phyNalue);
    int  SDEV_DATABASE_EXPORT MakeCanMsgByName(const char* chnName,
                                                  const char *frameName,
                                                  MessageID& id,
                                                  uByteArray &data
                                                  );
    int  SDEV_DATABASE_EXPORT GetCanSignalRawValue(const char* chnName,
                                                        const char *frameName,
                                                        const char *signalName,
                                                        c_uint64_t* rawValue);
    int  SDEV_DATABASE_EXPORT GetCanSignalPhyValue(const char* chnName,
                                                        const char *frameName,
                                                        const char *signalName,
                                                        double* phyValue);
    int  SDEV_DATABASE_EXPORT CalcCanSignalPhyValueFromRaw(const char* chnName,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              const uint8_t *rawData,
                                                              const uint16_t rawDataLen,
                                                              double* phyValue);
    int  SDEV_DATABASE_EXPORT CalcCanSignalRawValueFromRaw(const char* chnName,
                                                          const char *frameName,
                                                          const char *signalName,
                                                          const uint8_t *rawData,
                                                          const uint16_t rawDataLen,
                                                          c_uint64_t* rawValue);
    int  SDEV_DATABASE_EXPORT GetAllCanFrameNames(const char* chnName,
                                                           char msgsName[][120],
                                                           int *number);
    int  SDEV_DATABASE_EXPORT GetAllCanFrameNamesInEcu(const char* chnName,
                                                            const char* ecuName,
                                                            char msgsName[][120],
                                                            int *number
                                                            );
    int  SDEV_DATABASE_EXPORT GetAllCanSignalNames(const char* chnName,
                                                        char signalNames[][120],
                                                        int *number);
    int  SDEV_DATABASE_EXPORT GetCanSignalsInFrame(const char* chnName,
                                                        const char* frameName,
                                                        char signalNames[][120],
                                                        int *length);

    int  SDEV_DATABASE_EXPORT getCanChnCalcIdFunc(const char* chnName, std::function<void (int,MessageID &, std::string &)> &func);

    int  SDEV_DATABASE_EXPORT  SetCanSignalPhyValueToFrameRaw(const char* chnName,
                                                        uint8_t* rawData,
                                                        c_uint16_t dataLen,
                                                        const char *frameName,
                                                        const char *signalName,
                                                        double phyValue);

    int  SDEV_DATABASE_EXPORT  SetCanSignalRawValueToFrameRaw(const char* chnName,
                                                                   uint8_t* rawData,
                                                                   c_uint16_t dataLen,
                                                                   const char *frameName,
                                                                   const char *signalName,
                                                                   c_uint64_t phyValue);


     //LIN
     int  SDEV_DATABASE_EXPORT LoadLdfFile(const char* chnName,const char* ldfPath);
     int  SDEV_DATABASE_EXPORT UnloadLdfFile(const char* chnName);
     int  SDEV_DATABASE_EXPORT GetLdfEcuList(const char* chnName,
                                          char* ecuName,
                                          c_uint16_t length);
     int  SDEV_DATABASE_EXPORT SetLdfHandle(const char* chnName,PLdf handle);
     int  SDEV_DATABASE_EXPORT GetLdfHandle(const char* chnName,PLdf* handle);

     int  SDEV_DATABASE_EXPORT ChangeLinSignalRawValue(const char* chnName,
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
     int  SDEV_DATABASE_EXPORT   ChangeLinSignalPhyValue(const char* chnName,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    double phyNalue);


     int  SDEV_DATABASE_EXPORT  GetLinSignalRawValue(const char* chnName,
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
     int  SDEV_DATABASE_EXPORT  GetLinSignalPhyValue(const char* chnName,
                                                 const char *frameName,
                                                 const char *signalName,
                                                 double* phyValue);

     int  SDEV_DATABASE_EXPORT  GetLinSignalPhyValueFromRaw(const char* chnName,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              const uint8_t *rawData,
                                                              uint16_t rawDataLen,
                                                              double* phyValue);
     int  SDEV_DATABASE_EXPORT  GetLinSignalRawValueFromRaw(const char* chnName,
                                                          const char *frameName,
                                                          const char *signalName,
                                                          const uint8_t *rawData,
                                                          uint16_t rawDataLen,
                                                          c_uint64_t* rawValue);
     int  SDEV_DATABASE_EXPORT  SetLinSignalPhyValueToFrameRaw(const char* chnName,
                                                                uint8_t* rawData,
                                                                c_uint16_t dataLen,
                                                                const char *frameName,
                                                                const char *signalName,
                                                                double phyValue);

     int  SDEV_DATABASE_EXPORT  SetLinSignalRawValueToFrameRaw(const char* chnName,
                                                                uint8_t* rawData,
                                                                c_uint16_t dataLen,
                                                                const char *frameName,
                                                                const char *signalName,
                                                                c_uint64_t rawValue);
     int  SDEV_DATABASE_EXPORT GetAllLinFrameNames(const char* chnName,
                                                char msgsName[][120],
                                                int *number);

     int  SDEV_DATABASE_EXPORT GetAllLinFrameNamesInEcu(const char* chnName,
                                                     const char* ecuName,
                                                     char msgsName[][120],
                                                     int *number
                                                     );
     int  SDEV_DATABASE_EXPORT GetAllLinSignalNames(const char* chnName,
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
     int  SDEV_DATABASE_EXPORT GetLinSignalsInFrame(const char* chnName,
                                                 const char* frameName,
                                                 char signalNames[][120],
                                                 int *length);

    int  SDEV_DATABASE_EXPORT getLinChnCalcIdFunc(const char* chnName, std::function<void (int,MessageID &, std::string &)> &func);

    int  SDEV_DATABASE_EXPORT MakeLinMsgByName(const char* chnName,
                                                   const char *frameName,
                                                    MessageID& id,
                                                   uByteArray &data
                                                   );


    //E2E相关函数
    int SDEV_DATABASE_EXPORT setCalcE2eOption(const char* chnName,
                                                         const char *frameName,
                                                         const CanE2EOption* option);

    int SDEV_DATABASE_EXPORT calCanE2eData(const char* chnName,
                                               const char *frameName,
                                               c_uint8_t* data,
                                               c_uint32_t dataLen,
                                               int rollingCounter);

#ifdef __cplusplus
    } // extern "C"
#endif



#endif // WIZBUSFRFIBEX_H
