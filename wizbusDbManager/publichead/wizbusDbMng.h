#ifndef WIZBUSFRFIBEX_H
#define WIZBUSFRFIBEX_H

#include "wizbus_FixbexType.h"
#include "memory"
#include <functional>
#include "wizbus_message.h"

#ifndef DECL_EXPORT
#if defined(__WIN32__)
#  define DECL_EXPORT     __declspec(dllexport)
#  define DECL_IMPORT     __declspec(dllimport)
#elif defined(__linux__)
#    define DECL_EXPORT     __attribute__((visibility("default")))
#    define DECL_IMPORT     __attribute__((visibility("default")))
#endif
#endif

#if defined(WIZBUS_DATABASE_MANAGER_LIBRARY)
#  define WB_WIZBUSDATABASE_EXPORT DECL_EXPORT
#else
#  define WB_WIZBUSDATABASE_EXPORT DECL_IMPORT
#endif

typedef void* PFibex;
typedef void* PDbc;
typedef void* PLdf;
using namespace wizbus;
/*!
 * 给一个flexray端口加载数据库文件
 * \param fibexPath fibex文件路径
 * \return 命令执行结果：-1：未找到文件，0：无错误
 * */
#ifdef __cplusplus
extern "C" {
#endif

//Flexray
    int  WB_WIZBUSDATABASE_EXPORT LoadFibexFile(const char* chnName,const char* fibexPath);
    int  WB_WIZBUSDATABASE_EXPORT SetFibexByChn(const char* chnName,PFibex pfibex);


    int  WB_WIZBUSDATABASE_EXPORT UnloadFibexFile(const char* chnName);
    int  WB_WIZBUSDATABASE_EXPORT GetFibexByChn(const char* chnName,PFibex* pfibex);


    int  WB_WIZBUSDATABASE_EXPORT GetFibexEcuList(const char* chnName,
                          char* ecuName,
                          wb_uint16_t length);
    int WB_WIZBUSDATABASE_EXPORT  ExportEcuParaToFile(const char* chnName,
                              const char* ecuName,
                              const char* filePath);
    int WB_WIZBUSDATABASE_EXPORT  ImportEcuParaFromFile(const char* chnName,
                                const char* filePath);
    int WB_WIZBUSDATABASE_EXPORT  mkSetFrProtocolParaCmd(  const char *chnName,
                                const char* ecuName,
                                wb_uint8_t toSlave, //0：设定主机参数，1：设定从机参数
                                std::vector<wbByteArray>& cmdlist
                            );
    int WB_WIZBUSDATABASE_EXPORT  ChangeFrSignalRawValue(const char* chnName,
                                 const char *frameName,
                                 const char *signalName,
                                 wb_int64_t rawValue);
    int WB_WIZBUSDATABASE_EXPORT  ChangeFrSignalPhyValue(const char* chnName,
                                 const char *frameName,
                                 const char *signalName,
                                 double phyNalue);
    int WB_WIZBUSDATABASE_EXPORT mkStartSendFrFrameCmd(const char* chnName,
                               const char *frameName,
                               int index,
                               wb_uint8_t option,
                              std::vector<wbByteArray>& cmdList);

    int WB_WIZBUSDATABASE_EXPORT mkStartSendFrameDataCmd(const char* chnName,
                                                    int slotid,
                                                    wb_uint8_t offset,
                                                    wb_uint8_t repetition,
                                                    int index,
                                                    wb_uint8_t option,
                                                    const wbByteArray& data,
                                                    std::vector<wbByteArray>& cmdList
                                                    );

    int WB_WIZBUSDATABASE_EXPORT GetFrSignalRawValue(const char* chnName,
                              const char *frameName,
                              const char *signalName,
                              wb_uint64_t* rawValue);

    int WB_WIZBUSDATABASE_EXPORT GetFrSignalPhyValue(const char* chnName,
                              const char *frameName,
                              const char *signalName,
                              double* phyValue);
    int  WB_WIZBUSDATABASE_EXPORT CalcFrSignalPhyValueFromRaw(const char* chnName,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              const uint8_t *rawData,
                                                              const uint16_t rawDataLen,
                                                              double* phyValue);

    int  WB_WIZBUSDATABASE_EXPORT  SetFrSignalPhyValueToFrameRaw(const char* chnName,
                                                                   uint8_t* rawData,
                                                                   wb_uint16_t dataLen,
                                                                   const char *frameName,
                                                                   const char *signalName,
                                                                   double phyValue);

    int  WB_WIZBUSDATABASE_EXPORT  SetFrSignalRawValueToFrameRaw(const char* chnName,
                                                                   uint8_t* rawData,
                                                                   wb_uint16_t dataLen,
                                                                   const char *frameName,
                                                                   const char *signalName,
                                                                   wb_uint64_t rawValue);

    int WB_WIZBUSDATABASE_EXPORT GetAllFrFrameNames(const char* chnName,
                             char msgsName[][120],
                             int *number);

    int WB_WIZBUSDATABASE_EXPORT GetAllFrFrameNamesInEcu(const char* chnName,
                                                 const char* ecuName,
                                                 char msgsName[][120],
                                                 int *number,
                                                 bool isOutput);
    int WB_WIZBUSDATABASE_EXPORT GetAllFrSignalNames(const char* chnName,
                              char signalNames[][120],
                              int *number);
    int WB_WIZBUSDATABASE_EXPORT GetFrSignalsInFrame(const char* chnName,
                              const char* frameName,
                              char signalNames[][120],
                              int *length);
    int WB_WIZBUSDATABASE_EXPORT GetFrFrameInfo(const char* chnName,
                         const char* frameName,
                         FibexFrameInfo *msgInfo);
    int WB_WIZBUSDATABASE_EXPORT GetFrSignalInfo(const char* chnName,
                          const char* signalName,
                          FibexSignalInfo *signalInfo);

    int WB_WIZBUSDATABASE_EXPORT getMsgIdByName(const char* chnName,const char* frameName,wizbus::MessageID& id);

    int WB_WIZBUSDATABASE_EXPORT getFrameRawData(const char* chnName,
                        const char *frameName,wbByteArray& data);

    int  WB_WIZBUSDATABASE_EXPORT getChnCalcIdFunc(const char* chnName, std::function<void (int, wizbus::MessageID &, std::string &)> &func);


    //CAN
    int  WB_WIZBUSDATABASE_EXPORT LoadDbcFile(const char* chnName,const char* dbcPath);
    int  WB_WIZBUSDATABASE_EXPORT SetDbcByChn(const char* chnName,PDbc pdbc);
    int  WB_WIZBUSDATABASE_EXPORT UnloadDbcFile(const char* chnName);
    int  WB_WIZBUSDATABASE_EXPORT GetDbcByChn(const char* chnName,PDbc* pdbc);
    int  WB_WIZBUSDATABASE_EXPORT GetDbcEcuList(const char* chnName,
                                                 char* ecuName,
                                                 wb_uint16_t length);
    int  WB_WIZBUSDATABASE_EXPORT ChangeCanSignalRawValue(const char* chnName,
                                                               const char *frameName,
                                                               const char *signalName,
                                                               wb_int64_t rawValue);
    int  WB_WIZBUSDATABASE_EXPORT ChangeCanSignalPhyValue(const char* chnName,
                                                           const char *frameName,
                                                           const char *signalName,
                                                           double phyNalue);
    int  WB_WIZBUSDATABASE_EXPORT MakeCanMsgByName(const char* chnName,
                                                  const char *frameName,
                                                  wizbus::MessageID& id,
                                                  wbByteArray &data
                                                  );
    int  WB_WIZBUSDATABASE_EXPORT GetCanSignalRawValue(const char* chnName,
                                                        const char *frameName,
                                                        const char *signalName,
                                                        wb_uint64_t* rawValue);
    int  WB_WIZBUSDATABASE_EXPORT GetCanSignalPhyValue(const char* chnName,
                                                        const char *frameName,
                                                        const char *signalName,
                                                        double* phyValue);
    int  WB_WIZBUSDATABASE_EXPORT CalcCanSignalPhyValueFromRaw(const char* chnName,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              const uint8_t *rawData,
                                                              const uint16_t rawDataLen,
                                                              double* phyValue);
    int  WB_WIZBUSDATABASE_EXPORT GetAllCanFrameNames(const char* chnName,
                                                           char msgsName[][120],
                                                           int *number);
    int  WB_WIZBUSDATABASE_EXPORT GetAllCanFrameNamesInEcu(const char* chnName,
                                                            const char* ecuName,
                                                            char msgsName[][120],
                                                            int *number
                                                            );
    int  WB_WIZBUSDATABASE_EXPORT GetAllCanSignalNames(const char* chnName,
                                                        char signalNames[][120],
                                                        int *number);
    int  WB_WIZBUSDATABASE_EXPORT GetCanSignalsInFrame(const char* chnName,
                                                        const char* frameName,
                                                        char signalNames[][120],
                                                        int *length);

    int  WB_WIZBUSDATABASE_EXPORT getCanChnCalcIdFunc(const char* chnName, std::function<void (int,wizbus::MessageID &, std::string &)> &func);

    int  WB_WIZBUSDATABASE_EXPORT  SetCanSignalPhyValueToFrameRaw(const char* chnName,
                                                        uint8_t* rawData,
                                                        wb_uint16_t dataLen,
                                                        const char *frameName,
                                                        const char *signalName,
                                                        double phyValue);

    int  WB_WIZBUSDATABASE_EXPORT  SetCanSignalRawValueToFrameRaw(const char* chnName,
                                                                   uint8_t* rawData,
                                                                   wb_uint16_t dataLen,
                                                                   const char *frameName,
                                                                   const char *signalName,
                                                                   wb_uint64_t phyValue);


     //LIN
     int  WB_WIZBUSDATABASE_EXPORT LoadLdfFile(const char* chnName,const char* ldfPath);
     int  WB_WIZBUSDATABASE_EXPORT UnloadLdfFile(const char* chnName);
     int  WB_WIZBUSDATABASE_EXPORT GetLdfEcuList(const char* chnName,
                                          char* ecuName,
                                          wb_uint16_t length);
     int  WB_WIZBUSDATABASE_EXPORT SetLdfHandle(const char* chnName,PLdf handle);
     int  WB_WIZBUSDATABASE_EXPORT GetLdfHandle(const char* chnName,PLdf* handle);

     int  WB_WIZBUSDATABASE_EXPORT ChangeLinSignalRawValue(const char* chnName,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    wb_int64_t rawValue);

     /*!
 * Modify the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the LDF
 * \param@in signal_name: signal name in the frame.
 * \param@in phyNalue: the dest value to be set.
 * \return Function execution result，see wizbus_error.h defined.
 * */
     int  WB_WIZBUSDATABASE_EXPORT   ChangeLinSignalPhyValue(const char* chnName,
                                                    const char *frameName,
                                                    const char *signalName,
                                                    double phyNalue);


     int  WB_WIZBUSDATABASE_EXPORT  GetLinSignalRawValue(const char* chnName,
                                                 const char *frameName,
                                                 const char *signalName,
                                                 wb_uint64_t* rawValue);
     /*!
 * Get the phy value of a signal.
 * \param@in chnName: the chn's name to operate,which is a string end with '\0'
 * \param@in frame_name: frame name in the fibex
 * \param@in signal_name: signal name in the frame.
 * \param@in/out rawValue: a pionter to a double for putting phy value in it.
 * \return Function execution result，see wizbus_error.h defined.
 * */
     int  WB_WIZBUSDATABASE_EXPORT  GetLinSignalPhyValue(const char* chnName,
                                                 const char *frameName,
                                                 const char *signalName,
                                                 double* phyValue);

     int  WB_WIZBUSDATABASE_EXPORT  GetLinSignalPhyValueFromRaw(const char* chnName,
                                                              const char *frameName,
                                                              const char *signalName,
                                                              const uint8_t *rawData,
                                                              uint16_t rawDataLen,
                                                              double* phyValue);
     int  WB_WIZBUSDATABASE_EXPORT  SetLinSignalPhyValueToFrameRaw(const char* chnName,
                                                                uint8_t* rawData,
                                                                wb_uint16_t dataLen,
                                                                const char *frameName,
                                                                const char *signalName,
                                                                double phyValue);

     int  WB_WIZBUSDATABASE_EXPORT  SetLinSignalRawValueToFrameRaw(const char* chnName,
                                                                uint8_t* rawData,
                                                                wb_uint16_t dataLen,
                                                                const char *frameName,
                                                                const char *signalName,
                                                                wb_uint64_t rawValue);
     int  WB_WIZBUSDATABASE_EXPORT GetAllLinFrameNames(const char* chnName,
                                                char msgsName[][120],
                                                int *number);

     int  WB_WIZBUSDATABASE_EXPORT GetAllLinFrameNamesInEcu(const char* chnName,
                                                     const char* ecuName,
                                                     char msgsName[][120],
                                                     int *number
                                                     );
     int  WB_WIZBUSDATABASE_EXPORT GetAllLinSignalNames(const char* chnName,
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
     int  WB_WIZBUSDATABASE_EXPORT GetLinSignalsInFrame(const char* chnName,
                                                 const char* frameName,
                                                 char signalNames[][120],
                                                 int *length);

    int  WB_WIZBUSDATABASE_EXPORT getLinChnCalcIdFunc(const char* chnName, std::function<void (int,wizbus::MessageID &, std::string &)> &func);

    int  WB_WIZBUSDATABASE_EXPORT MakeLinMsgByName(const char* chnName,
                                                   const char *frameName,
                                                   wizbus::MessageID& id,
                                                   wbByteArray &data
                                                   );


    //E2E相关函数
    int WB_WIZBUSDATABASE_EXPORT setCalcE2eOption(const char* chnName,
                                                         const char *frameName,
                                                         const CanE2EOption* option);

    int WB_WIZBUSDATABASE_EXPORT calCanE2eData(const char* chnName,
                                               const char *frameName,
                                               wb_uint8_t* data,
                                               wb_uint32_t dataLen,
                                               int rollingCounter);

#ifdef __cplusplus
    } // extern "C"
#endif



#endif // WIZBUSFRFIBEX_H
