#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <memory>
#include <string>
#include <vector>
#include <set>

#include "data_enums.h"

namespace Autosar
{
// 类型前置声明
struct SwBaseType;
struct CompuMethod;
struct CompuScale;
struct SystemSignal;
struct ISignal;
struct SignalToPduMapping;
struct ISignalIPdu;
struct Frame;
struct PDU;
struct PduToFrameMapping;
struct Channel;
struct FramePort;
struct EcuInstance;
struct CommunicationConnector;
struct FlexrayFrameTriggering;
struct LinFrameTriggering;
struct CanFrameTriggering;
struct FlexrayChannel;
struct CanChannel;
struct LinChannel;
struct LinCluster;
struct CanCluster;
struct FlexrayCluster;
struct Unit;
struct ISignalGroup;
struct FlexrayController;
struct FlexrayClusterParaInfo;
struct DataConstrs;
struct E2E;

// 类型重命名
typedef std::shared_ptr<SwBaseType> SwBaseTypePtr;
typedef std::shared_ptr<CompuMethod> CompuMethodPtr;
typedef std::shared_ptr<CompuScale> CompuScalePtr;
typedef std::vector<std::shared_ptr<CompuScale>> CompuScalePtrVec;
typedef std::shared_ptr<SystemSignal> SystemSignalPtr;
typedef std::shared_ptr<ISignal> ISignalPtr;
typedef std::shared_ptr<SignalToPduMapping> SignalToPduMappingPtr;
typedef std::shared_ptr<ISignalIPdu> ISignalIPduPtr;
typedef std::shared_ptr<Frame> FramePtr;
typedef std::shared_ptr<PDU> PDUPtr;
typedef std::shared_ptr<PduToFrameMapping> PduToFrameMappingPtr;
typedef std::shared_ptr<Channel> ChannelPtr;
typedef std::shared_ptr<FramePort> FramePortPtr;
typedef std::shared_ptr<EcuInstance> EcuInstancePtr;
typedef std::shared_ptr<CommunicationConnector> CommunicationConnectorPtr;
typedef std::shared_ptr<FlexrayFrameTriggering> FlexrayFrameTriggeringPtr;
typedef std::shared_ptr<LinFrameTriggering> LinFrameTriggeringPtr;
typedef std::shared_ptr<CanFrameTriggering> CanFrameTriggeringPtr;
typedef std::shared_ptr<FlexrayChannel> FlexrayChannelPtr;
typedef std::shared_ptr<CanChannel> CanChannelPtr;
typedef std::shared_ptr<LinChannel> LinChannelPtr;
typedef std::shared_ptr<LinCluster> LinClusterPtr;
typedef std::shared_ptr<CanCluster> CanClusterPtr;
typedef std::shared_ptr<FlexrayCluster> FlexrayClusterPtr;
typedef std::shared_ptr<Unit> UnitPtr;
typedef std::shared_ptr<ISignalGroup> ISignalGroupPtr;
typedef std::shared_ptr<FlexrayController> FlexrayControllerPtr;
typedef std::shared_ptr<FlexrayClusterParaInfo> FlexrayClusterParaInfoPtr;
typedef std::shared_ptr<DataConstrs> DataConstrsPtr;
typedef std::shared_ptr<E2E> E2EPtr;

// 类型定义
struct SwBaseType
{
    std::string shortName;
    Autosar::EnodingType encodingType;
    uint64_t absoluteSize;
};

struct CompuMethod
{
    std::string shortName;
    Autosar::CompuMethodCategory category;
    std::string unit;
    CompuScalePtrVec compuscales;

};

struct Unit
{
    std::string shortName;
    std::string longName;
    std::string displayName;
};

struct CompuScale
{
    double minimum;
    double maximum;
    std::string shortLabel;
    // LINEAR类型使用
    double factor;
    double offset;
    double denominator;
    // TEXTABLE类型使用
    std::string compuConst;
    // 后续对这两个参数处理
    double minimumPhyValue;
    double maximumPhyvalue;
    uint32_t mask;
};

struct SystemSignal
{
    // 目前只知道里边会定义CompuMethod信息，后期如果还有别的信息再进行补充
    CompuMethodPtr compuMethod;
    DataConstrsPtr dataConstr;
    SignalType signalType;
};

struct ISignal
{
    std::string shortName;
    DataType dataType;
    int64_t length;
    SwBaseTypePtr baseType;
    SystemSignalPtr systemSignal;
    double initValue=0.0;
    CompuMethodPtr compuMethod;
};

struct SignalToPduMapping
{
    bool hasUB=false;
    std::string shortName;
    ISignalPtr isignal;
    ISignalGroupPtr isignalGroup;
    ByteOrder packingByteOrder;
    uint16_t startPosition;
    uint32_t ubPosition=0;
};

struct ISignalIPdu
{
    std::string shortName;
    int64_t length;
    std::vector<SignalToPduMappingPtr> isignalIpduMappings;
    double offset;
    double period;
    E2EPtr e2ePtr;
};

struct PduToFrameMapping
{
    std::string shortName;
    std::string packingByteOrder;
    PDUPtr pdu;
    ISignalIPduPtr isignalIpduPtr;
    int32_t startPosition;
    int32_t updateBitPosition;
};

struct PDU
{
    std::string shortname;
    uint32_t bitlen;
};

struct Frame
{
    std::string shortName;
    int64_t frameLength;
    std::vector<PduToFrameMappingPtr> pduToFrameMappings;
    double offset;
    double period;
};

struct EcuInstance
{
    std::string shortName;
    std::unordered_map<std::string,CommunicationConnectorPtr> connectors;
    Autosar::FlexrayControllerPtr flexrayControllerPtr;
    int64_t diagnosticAddress;
    bool sleepSupported;
    bool wakeUpOverBusSusport;
};

struct FlexrayChannel
{
    std::string shortName;
    std::unordered_map<std::string,CommunicationConnectorPtr> commConnectors;
    std::vector<FlexrayFrameTriggeringPtr> frameTriggerings;
};

struct CanChannel
{
    std::string shortName;
    std::unordered_map<std::string,CommunicationConnectorPtr> commConnectors;
    std::vector<CanFrameTriggeringPtr> frameTriggerings;
};

struct LinChannel
{
    std::string shortName;
    std::unordered_map<std::string,CommunicationConnectorPtr> commConnectors;
    std::vector<LinFrameTriggeringPtr> frameTriggerings;
};

struct FramePort
{
    std::string shortName;
    std::string direction;
    std::string belongEcu;
    Autosar::CommunicationConnectorPtr belongConnectorPtr;
};

struct CommunicationConnector
{
    std::string shortName;
    Autosar::FlexrayControllerPtr flexrayControllerPtr;
    std::unordered_map<std::string,FramePortPtr> portInstances;
    bool wakeUpChannel=false;
};

struct FlexrayFrameTriggering
{
    std::string shortName;
    std::vector<FramePortPtr> framePort;
    FramePtr frame;
    uint32_t baseCycle;
    std::string cycleRepetition;
    uint32_t slotId;
};

struct LinFrameTriggering
{
    std::string shortName;
    std::vector<FramePortPtr> framePort;
    FramePtr frame;
    uint32_t indentifier;
    std::string checkSum;
};

struct CanFrameTriggering
{
    std::string shortName;
    std::vector<FramePortPtr> framePort;
    FramePtr frame;
    std::string addressingMode;
    bool fdFrameSupport;
    std::string frameTxBeHavior;
    uint32_t identifier;
};

struct LinCluster
{
    std::string shortName;
    uint32_t baudRate;
    std::vector<LinChannelPtr> physicalChannels;
    std::string protocolName;
    std::string protocolVersion;
};

struct CanCluster
{
    std::string shortName;
    uint32_t baudRate;
    std::vector<CanChannelPtr> physicalChannels;
    std::string protocolName;
    std::string protocolVersion;
};

struct FlexrayCluster
{
    std::string shortName;
    uint32_t baudRate;
    std::vector<FlexrayChannelPtr> physicalChannels;
    std::string protocolName;
    std::string protocolVersion;
    FlexrayClusterParaInfoPtr flexrayParaInfo;
};

struct ISignalGroup
{
    std::string shortName;
    std::vector<std::string> isignalstrs;
    std::vector<SignalToPduMappingPtr> isignals;
};

struct FlexrayClusterParaInfo
{
    uint8_t m_actionPointOffset=32;
    float m_bit;
    uint8_t m_casRxLowMax;
    uint8_t m_coldStartAttempts=16;
    float m_cycle=0;
    uint16_t m_cycleCountMax=0;
    bool m_detectNitError=false;
    uint8_t m_dynamicSlotIdlePhase=0;
    uint8_t m_ignoreAfterTx=0;
    uint8_t m_listenNoise=8;
    uint16_t m_macroPerCycle=8000;
    float m_macrotickDuration=0;
    uint8_t m_maxWithoutClockCorrectionFatal=1;
    uint8_t m_maxWithoutClockCorrectionPassive=1;
    uint8_t m_minislotActionPointOffset=16;
    uint8_t m_minislotDuration=0;
    uint16_t m_networkIdleTime=0;
    uint16_t m_networkMVL=0;
    uint16_t m_numberOfMinislots=4096;
    uint16_t m_numberOfStaticSlots=512;
    uint16_t m_offsetCorrectionStart=8192;
    uint8_t m_payloadLengthStatic=64;
    uint16_t m_safetyMargin=0;
    float m_sampleClockPeriod=0;
    uint16_t m_staticSlotDuration=0;
    uint8_t m_symbolWindow=1;
    uint16_t m_swapo=0;
    uint16_t m_syncFrameIdCountMax=0;
    uint16_t m_transStartSeqDuration=0;
    uint16_t m_wakeUpRxIdle=0;
    uint16_t m_wakeRxLow=0;
    uint16_t m_wakeUpRxWindow=0;
    uint16_t m_wakeUpTxActive=0;
    uint16_t m_wakeUpTxIdle=0;
};

struct FlexrayController
{
    std::string shortName;
    uint16_t m_acceptedStartupRange=0;
    bool m_allowHaltDueToClock=false;
    uint8_t m_allowPassiveToActive=0;
    uint8_t m_clusterDriftDamping=0;
    uint8_t m_decodingCorrection=0;
    uint16_t m_delayCompensatiion_a=0;
    uint16_t m_delaycompensation_b=0;
    uint8_t m_externOffsetCorrection=0;
    uint8_t m_externRateCorrection=0;
    uint16_t m_keySlotId=0;
    bool m_keySlotOnlyEanbled=false;
    bool m_keySlotUsedForStartUp=false;
    bool m_keySlotUsedForSync=false;
    uint16_t m_latestTx=0;
    uint32_t m_listenTimeout=0;
    uint8_t m_macroInitialOffset_a=0;
    uint8_t m_macroInitialOffset_b=0;
    uint16_t m_maximumDynamicPayloadLength=0;
    uint8_t m_microInitialOffset_a=0;
    uint8_t m_microInitialOffset_b=0;
    uint32_t m_microPerCycle=0;
    float m_microtickDuration=0;
    uint16_t m_offsetCorrectionOut=0;
    uint16_t m_rateCorrectionOut=0;
    uint8_t m_samplesPerMicrotick=0;
    uint8_t m_wakeUpPattern=0;
};

struct DataConstrs
{
    std::string shortName;
    double lowwerLimit;
    double upperLimit;
    Autosar::UnitPtr unit;
};



struct E2E
{
    std::string shortName;
    E2EProfile category;
    std::vector<uint32_t> dataIds;
    uint32_t datalength;
    uint32_t maxDeltaCounterInit;
    uint32_t crcOffset;
    uint32_t counterOffset;
    std::unordered_map<std::string, int> e2EStateMachineParameters;
};

}

#endif // DATA_STRUCTURES_H
