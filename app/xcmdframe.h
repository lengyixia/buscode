#ifndef XCMDFRAME_H
#define XCMDFRAME_H

#include "xbusframe.h"
#include "canbittiming.h"
/// @date: 2023.08.30 change by name
/// @brief:
class XCmdFrame : public XBusFrame
{
public:
    enum CommandType {
        CMD_UNKNOW              = 0,
        CMD_CFG_REQSDFCRC       = 1,
        CMD_CFG_TMOFF           = 2,
        CMD_CFG_TMON            = 3,
        CMD_CFG_REQSWVER        = 4,
        CMD_CFG_REQOWCODE       = 5,
        CMD_CFG_PMSG            = 6,
        CMD_CFG_RESET           = 7,
        CMD_CFG_REQSN           = 8,
        CMD_CFG_REQSSBUS        = 9,
        CMD_CFG_PMSG_DELAY      = 10,
        CMD_CFG_SSCREEN         = 11,
        CMD_CFG_FILTER          = 12,
        
        CMD_CAN_START           = 16,
        CMD_CAN_SETFREQ         = CMD_CAN_START+1,
        CMD_CAN_SETTRMODE       = CMD_CAN_START+2,
        CMD_CAN_SETFDOPT        = CMD_CAN_START+3,
        CMD_CAN_SETFDEN         = CMD_CAN_START+4, /* FD Enable */
        CMD_CAN_SETSTDBT        = CMD_CAN_START+5, /* BitTiming */
        CMD_CAN_SETFDBT         = CMD_CAN_START+6, /* FD Data Phase BitTiming */
        CMD_CAN_SETTRAFFICMODE   = CMD_CAN_START+7, /* CAN TRAFFIC MODE */

        CMD_LIN_START           = 32,
        CMD_LIN_SETVERSION      = CMD_LIN_START+1,
        CMD_LIN_SETBAUDRATE     = CMD_LIN_START+2,
        CMD_LIN_SETAUTOCKSUM    = CMD_LIN_START+3,
        CMD_LIN_SSTREPORTCFG    = CMD_LIN_START+4,

        CMD_ETHERNET_START      = 40,
        CMD_ETHERNET_IP         = CMD_ETHERNET_START+1,
        CMD_ETHERNET_PORT       = CMD_ETHERNET_START+2,
        
        CMD_FLEXRAY_START       = 48,
        CMD_FLEXRAY_SETPARAM    = CMD_FLEXRAY_START+1,

        CMD_ISOTP_START         = 64,
        CMD_ISOTP_SETTX,
        CMD_ISOTP_SETRX,
        CMD_ISOTP_SETFLWCTRL,
        
        CMD_IGNORE              = 255
    };

    enum TRAFFIC_MODE{
        FIFOMode = 1,
        TurboMode = 4,
    };
	
    enum FlexRayParamCategory {
        eFrPcCluster    = 0,
        eFrPcNode
    };

    enum FlexRayClusterParamIndex {
        eFrCp_gColdstartAttempts                = 0x00,
        eFrCp_gdActionPointOffset               = 0x01,
        eFrCp_gdCASRxLowMax                     = 0x02,
        eFrCp_gdDynamicSlotIdlePhase            = 0x03,
        eFrCp_gdMinislot                        = 0x04,
        eFrCp_gdMinislotActionPointOffset       = 0x05,
        eFrCp_gdStaticSlot                      = 0x06,
        eFrCp_gdSymbolWindow                    = 0x07,
        eFrCp_gdTSSTransmitter                  = 0x08,
        eFrCp_gdWakeupSymbolRxIdle              = 0x09,
        eFrCp_gdWakeupSymbolRxLow               = 0x10,
        eFrCp_gdWakeupSymbolRxWindow            = 0x11,
        eFrCp_gdWakeupSymbolTxIdle              = 0x12,
        eFrCp_gdWakeupSymbolTxLow               = 0x13,
        eFrCp_gListenNoise                      = 0x14,
        eFrCp_gMacroPerCycle                    = 0x15,
        eFrCp_gMaxWithoutClockCorrectionFatal   = 0x16,
        eFrCp_gMaxWithoutClockCorrectionPassive = 0x17,
        eFrCp_gNumberOfMinislots                = 0x18,
        eFrCp_gNumberOfStaticSlots              = 0x19,
        eFrCp_gOffsetCorrectionStart            = 0x20,
        eFrCp_gPayloadLengthStatic              = 0x21,
        eFrCp_gSyncNodeMax                      = 0x22,
        eFrCp_gNetworkManagementVectorLength    = 0x23,
    };

    enum FlexRayNodeParamIndex {
        eFrNp_pAllowHaltDueToClock              = 0x00,
        eFrNp_pAllowPassiveToActive             = 0x01,
        eFrNp_pdAcceptedStartupRange            = 0x02,
        eFrNp_pClusterDriftDamping              = 0x03,
        eFrNp_pDecodingCorrection               = 0x04,
        eFrNp_pDelayCompensation_A              = 0x05,
        eFrNp_pDelayCompensation_B              = 0x06,
        eFrNp_pdListenTimeout                   = 0x07,
        eFrNp_pdMaxDrift                        = 0x08,
        eFrNp_pExternOffsetCorrection           = 0x09,
        eFrNp_pExternRateCorrection             = 0x10,
        eFrNp_pKeySlotId                        = 0x11,
        eFrNp_pKeySlotUsedForStartup            = 0x12,
        eFrNp_pKeySlotUsedForSync               = 0x13,
        eFrNp_pLatestTx                         = 0x14,
        eFrNp_pMacroInitialOffset_A             = 0x15,
        eFrNp_pMacroInitialOffset_B             = 0x16,
        eFrNp_pMicroInitialOffset_A             = 0x17,
        eFrNp_pMicroInitialOffset_B             = 0x18,
        eFrNp_pMicroPerCycle                    = 0x19,
        eFrNp_pOffsetCorrectionOut              = 0x20,
        eFrNp_pRateCorrectionOut                = 0x21,
        eFrNp_pSingleSlotEnabled                = 0x22,
        eFrNp_pWakeupChannel                    = 0x23,
        eFrNp_pWakeupPattern                    = 0x24,
        eFrNp_pPayloadLengthDynMax              = 0x26,
    };

    XCmdFrame(const QByteArray &data = QByteArray());
	QString handleCmdResponse(CommandType cmdType = CommandType::CMD_IGNORE);
	int parseCmdResponseSSBusProtocol(quint8 *protocols, int maxNumber);
    int parseCmdResponsePeriodicMessageDelay(int *index, quint16 *delay);
    int parseCmdResponsePeriodicMessage(int *index, quint8 *enable, quint16 *period, 
        quint16 *delay, quint8 *header, QByteArray *data);
	int parseCmdResponseSScreenType();
    int parseCmdResponseSScreenMsg(int *index, quint16 *period,
        quint16 *delay, quint8 *header, QByteArray *data);
    int parseCmdResponseSScreenSignal(
            int *index, quint8 *startBit, quint8 *bitSize, quint8 *byteOrder,
            quint8 *valueType, double *factor, double *offset,
            quint64 *minRawValue, quint64 *maxRawValue
            );
    int parseCmdResponseSScreenHotkey(
            int *index, quint8 *setDefault, quint8 *msgIndex, quint8 *sigIndex,
            quint8 *aliasLen, QByteArray *alias, quint64 *rawValue
            );
    int parseCmdResponseSScreenCheckbox(
            int *index, quint8 *setDefault, quint8 *msgIndex, quint8 *sigIndex,
            quint8 *aliasLen, QByteArray *alias,
            quint64 *rawValueOn, quint64 *rawValueOff
            );
    int parseCmdResponseSScreenSlider(
            int *index, quint8 *setDefault, quint8 *msgIndex, quint8 *sigIndex,
            quint8 *aliasLen, QByteArray *alias, quint8 *scale,
            quint64 *rawValue
            );
    int parseCmdResponseSScreenMonitor(
            int *index, quint8 *enable, quint8 *startBit, quint8 *bitSize, quint8 *byteOrder, quint8 *valueType,
            double *factor, double *offset,
            quint32 *msgId, quint8 *bus, quint8 *aliasLen, QByteArray *alias
            );
    int parseCmdResponseGetFrequency(quint8 *busType, quint8 *busIndex, quint16 *data);
    int parseCmdResponseGetCanTransCtrl(quint8 *busIndex, quint8 *type, quint8 *mode);
    int parseCmdResponseGetCanFdOptions(quint8 *busType, quint8 *busIndex, quint8 *enable, quint8 *brs, quint8 *arbiRate, quint8 *dataRate);
    int parseCmdResponseGetCanFdEnable(quint8 *busType, quint8 *busIndex, quint8 *enable, quint8 *brs);
    int parseCmdResponseGetCanBitTiming(quint8 *busType, quint8 *busIndex, quint8 *isRateSetByManual, quint8 *propseg, quint8 *pseg1, quint8 *pseg2, quint16 *brp, quint8 *sjw, quint32 *bitrate, quint16 *sptInt, quint8 *reserve1, quint8 *reserve2);
    int parseCmdResponseGetLinVersion(quint8 *busIndex, quint8 *version);
    int parseCmdResponseGetBaudrate(quint8 *busIndex, quint32 *baudrate);
    int parseCmdResponseGetAutoChecksum(quint8 *busIndex, quint8 *enable);
    int parseCmdResponseGetSSTConfig(quint8 *busIndex, quint8 *number, quint8 *enable, quint8 *id,
        QByteArray *data, quint8 *chksum);

    int parseCmdResponseGetFrParam(quint8 *index, quint64 *value);

    void parseCmdResponseGetIpSetting(quint32 &ip, quint32 &subMask, quint32 &gateWay, quint8 &dhcp);
    void parseCmdResponseGetIpPortSetting(quint16 &port);
    int parseCmdResponseGetCanTrafficMode(quint8 &busIndex, quint8 &trafficMode);
    int parseCmdResponseGetISOTPConfData(quint8 &busIndex, QByteArray &mode);	
    int parseCmdResponseFilterMessage(quint8 &index, QByteArray &data);
    int parseCmdResponseFilterMode();
    bool isCmdType(CommandType cmdType);
    
    static bool isCmdType(quint8 cmdId, CommandType cmdType);
    XCmdFrame::CommandType getCmdType();

    static QString linVersion2String(quint8 version);
    static int getBaudRateValueByData(quint16 data);
    static int getBaudRateIndexByData(quint16 data);
    static QByteArray getBaudRateDataByValue(int baudrate);
    static bool getStdBitTimingByIndex(int index, bitTimingParameter_t *btp);
    static bool getStdBaudrateByIndex(int index, int *baudrate);
    static bool getStdBaudrateDataByIndex(int index, quint16 *data);
    static QString getLinVersionDescription(quint8 version);
	static quint8 getLinVersionByDescription(QString s);
    static QStringList getStdArbiRateStrList();
    static QStringList getFdArbiRateStrList();
    static QStringList getFdDataRateStrList();
    static bool getFdArbiRateGetRateByIndex(int index, int *baudrate);
    static bool getFdArbiRateBitTimingByIndex(int index, bitTimingParameter_t *btp);
    static bool getFdArbiRateBitTimingByRate(int baudrate, bitTimingParameter_t *bt);
    static bool getFdDataRateGetRateByIndex(int index, int *baudrate);
    static bool getFdDataRateBitTimingByIndex(int index, bitTimingParameter_t *btp);
    static bool getFdDataRateBitTimingByRate(int baudrate, bitTimingParameter_t *bt);
    static QVector<QPair<QString, int>> getStdBaudrateList();
    static QVector<QPair<QString, int>> getFdArbiBaudrateList();
    static QVector<QPair<QString, int>> getFdDataBaudrateList();
	
    static QByteArray buildCfgCmdGetISOTPTransmitSetting(quint8 channel);
    static QByteArray buildCfgCmdGetISOTPReceiveSetting(quint8 channel);
    static QByteArray buildCfgCmdGetISOTPReceiveFlwCtrlInfo(int channel);

    static QByteArray buildCfgCmdSaveConfig();
    static QByteArray buildCfgCmdEnableInterfaces();
    static QByteArray buildCfgCmdGetSSBusProtocols();
	static QByteArray buildCfgCmdGetVersion();
	static QByteArray buildCfgCmdGetVerify(unsigned int *);
	static QByteArray buildCfgCmdGetSerialNumber();
    static QByteArray buildCfgCmdEnableProtocol(QSet<quint8> &ss, const QSet<quint8> &protocol);
	static QByteArray buildCfgCmdSetPeriodicMessage(int index, quint8 enable, 
        quint16 period, quint16 delay, quint8 header, const QByteArray &data, bool isFD);
	static QByteArray buildCfgCmdPeriodicMessageEnable(int index, quint8 enable);
	static QByteArray buildCfgCmdPeriodicMessageDelete(int index);
    static QByteArray buildCfgCmdPeriodicMessageGetAll();
	static QByteArray buildCfgCmdPeriodicMessageDelayGetAll();
    static QByteArray buildCfgCmdSetPeriodicMessageDelay(int index, quint16 delay);

    static QByteArray buildCfgCmdSetFilterMessage(int index, bool enable, quint8 bus, QByteArray &raw);
    static QByteArray buildCfgCmdFilterMessageDelete(int index);
    static QByteArray buildCfgCmdFilterMessageDeleteAll();
    static QByteArray buildCfgCmdFilterMessageGetIndex(int index);
    static QByteArray buildCanCmdSetFilterDeleteAll();
    static QByteArray buildCanCmdSetFilterMode(int mode);

    static QByteArray buildCfgCmdReset();
    static QByteArray buildCfgCmdRestoreConfig();
    static QByteArray buildCfgCmdSetSSBusProtocols(QByteArray &ba);
    static QByteArray buildCanCmdGetFrequency(int bus);
	static QByteArray buildCanCmdSetFrequency(int bus, int frequencey);
	static QByteArray buildCanCmdSetFrequency(int bus, const QByteArray &data);
	static QByteArray buildCanCmdSetSWMode(int bus, char mode);
    static QByteArray buildCanCmdGetCanTransceiverCtl(int bus);
	static QByteArray buildCanCmdSetCanTransceiverCtl(int bus, char txvr, char mode);
    static QByteArray buildCanCmdGetFdOptions(int bus);
    static QByteArray buildCanCmdSetFdOptions(int bus, quint8 enable, quint8 brs, quint8 arbiRate, quint8 dataRate);
    static QByteArray buildCanCmdGetFdEnable(int bus);
    static QByteArray buildCanCmdSetFdEnable(int bus, quint8 enable, quint8 brs);
    static QByteArray buildCanCmdGetBitTimingStd(int bus);
    static QByteArray buildCanCmdSetBitTimingStd(int bus, quint8 isRateSetByManual, quint8 propseg, quint8 pseg1, quint8 pseg2, quint16 brp, quint8 sjw, quint32 bitrate, quint16 sptInt, quint8 reserve1, quint8 reserve2);
    static QByteArray buildCanCmdGetBitTimingFD(int bus);
    static QByteArray buildCanCmdSetBitTimingFD(int bus, quint8 isRateSetByManual, quint8 propseg, quint8 pseg1, quint8 pseg2, quint16 brp, quint8 sjw, quint32 bitrate, quint16 sptInt, quint8 reserve1, quint8 reserve2);
	static QByteArray buildLinCmdGetVersion(int bus = BUS_LIN1);
	static QByteArray buildLinCmdSetVersion(int bus, quint8 version);
	static QByteArray buildLinCmdGetBaudrate(int bus = BUS_LIN1);
	static QByteArray buildLinCmdSetBaudrate(int bus, quint32 baudrate);
	static QByteArray buildLinCmdGetAutoChecksum(int bus = BUS_LIN1);
	static QByteArray buildLinCmdSetAutoChecksum(int bus, quint8 enable);
	static QByteArray buildLinCmdGetSSTAll(int bus = BUS_LIN1);
    static QByteArray buildLinCmdSSTAddModify(int bus, quint8 id, const QByteArray &data);
    static QByteArray buildLinCmdSSTEnable(int bus, quint8 id, quint8 enable);
    static QByteArray buildLinCmdSSTDelete(int bus, quint8 id);
    static QByteArray buildLinCmdSSTEnableAll(int bus, bool enable);
    static QByteArray buildLinCmdSSTDeleteAll(int bus);
	static QByteArray buildFlexRayCmdGetParamAll(quint8 category);
    static QByteArray buildFlexRayCmdSetParam(quint8 category, quint8 id, quint64 value);
    static QByteArray buildCfgCmdUpdateScSignal(quint8 index, quint8 startBit,
                                                quint8 bitSize, quint8 byteOrder, quint8 valueType,
                                                double factor, double offset,
                                                quint64 minRawValue, quint64 maxRawValue);
    static QByteArray buildCfgCmdDeleteScSignal(quint8 index);
    static QByteArray buildCfgCmdUpdateScMessage(quint8 index, quint16 cycleTime,
                                                 quint16 delayTime, QByteArray &data);
    static QByteArray buildCfgCmdDeleteScMessage(quint8 index);
    static QByteArray buildCfgCmdUpdateScHotkey(
            quint8 index, quint8 setDefault, quint8 msgIndex, quint8 sigIndex,
            QString alias, quint64 rawValue
            );
    static QByteArray buildCfgCmdUpdateScChkbox(
            quint8 index, quint8 setDefault, quint8 msgIndex, quint8 sigIndex,
            QString alias, quint64 rawValueOn, quint64 rawValueOff
            );
    static QByteArray buildCfgCmdUpdateScSlider(
            quint8 index, quint8 setDefault, quint8 msgIndex, quint8 sigIndex,
            QString alias, quint8 scale, quint64 rawValue
            );
    static QByteArray buildCfgCmdUpdateScMonitor(
            quint8 index, quint8 enable, quint8 startBit,
            quint8 bitSize, quint8 byteOrder, quint8 valueType,
            double factor, double offset,
            quint32 msgId, quint8 bus, QString alias
            );
    static QByteArray buildCfgCmdGetEthIpSettings();

    static QByteArray buildCfgCmdGetEthPortSettings();

    static QByteArray buildCfgCmdSetEthIpSettings(quint32 ip, quint32 submask, quint32 gateWay);

    static QByteArray buildCfgCmdSetEthPortSettings(quint16 port);

    static QByteArray buildISOTPGetTransmitSetting(int chn);

    static QByteArray buildISOTPGetReceiveSetting(int chn);

    static QByteArray buildISOTPGetFlwCtrlSetting(int chn);
    static QByteArray buildCfgCmdGetCANTrafficMode(int chn);
    static QByteArray buildCanCmdEnableTrafficMode(int bus, TRAFFIC_MODE mode);
private:
    QString handleConfigCmdResponse();
    QString handleCanCmdResponse();
    QString handleLinCmdResponse();
};

#endif // XCMDFRAME_H
