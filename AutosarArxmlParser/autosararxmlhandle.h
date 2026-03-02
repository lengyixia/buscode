#ifndef AUTOSARARXMLHANDLE_H
#define AUTOSARARXMLHANDLE_H

#include "autosararxmlLib_global.h"
#include "data_structures.h"

class AutosarArxmlLib;

struct AutosarEcu;
class AutosarFrame;
class AutosarPdu;
class AutosarSignal;
struct AutosarSignalGroup;
class FibexFrameKey;

using AutosarEcuPtr    = std::shared_ptr<AutosarEcu>;    ///< ECU对象的智能指针
using AutosarFramePtr  = std::shared_ptr<AutosarFrame>;  ///< 帧对象的智能指针
using AutosarPduPtr    = std::shared_ptr<AutosarPdu>;    ///< PDU对象的智能指针
using AutosarWeakPduPtr    = std::weak_ptr<AutosarPdu>;    ///< PDU对象的智能指针
using AutosarSignalPtr = std::shared_ptr<AutosarSignal>; ///< 信号对象的智能指针
using AutosarSignalGroupPtr = std::shared_ptr<AutosarSignalGroup>;

struct  AutosarEcu
{
    std::string ecuName;
    Autosar::FlexrayClusterParaInfoPtr flexrayClusterParaInfoPtr;
    Autosar::FlexrayControllerPtr flexrayControllerPtr;
    bool wakeUpChannel=false;
    std::vector<AutosarFramePtr> txFrames;
    std::vector<AutosarFramePtr> rxFrames;
};

class AUTOSAR_ARXML_EXPORT AutosarFrame
{
public:
    AutosarFrame(){}
    std::string     name;           ///< 帧名称
    bool            isTransmit{false};  ///< 是否为发送帧（true: 发送帧, false: 接收帧）
    uint32_t        identifier;     ///< 帧标识符（CAN ID等）
    std::string     addressingMode; ///< 寻址模式（如：物理寻址、功能寻址）
    std::string     txBehavior;     ///< 发送行为（如：周期发送、事件触发）
    uint32_t        length;         ///< 帧长度（单位：字节）
    double          period;         ///< 发送周期（单位：秒，0表示非周期）
    uint8_t         repetation;
    uint8_t         offset;         ///< 相对于周期的偏移量（单位：秒）
    uint16_t        slotId;
    std::vector<AutosarPduPtr> containPdus;  ///< 帧所包含的PDU列表
    bool hasSignalGroup();
};

class  AUTOSAR_ARXML_EXPORT AutosarPdu
{
public:
    std::string                   packingByteOrder;  ///< 数据打包的字节序（如："LittleEndian"、"BigEndian"）
    int32_t                       startPosition;     ///< 在帧中的起始位置（单位：位）
    int32_t                       updateBitPosition; ///< 更新位位置（用于指示数据是否更新）
    int64_t                       length;            ///< PDU长度（单位：位）
    std::vector<AutosarSignalPtr> containSignals;    ///< PDU所包含的信号列表
    std::vector<AutosarSignalGroupPtr> containSignalGroups;
    Autosar::E2EPtr e2ePtr;

    std::vector<uint8_t> decodeDataFromFrameData(const std::vector<uint8_t>& fmData);
    std::vector<uint8_t> makePduData();
    void encodeToFrameData(uint8_t* fmData,int32_t fmDataLen);
    void encodeDataToFrameData(std::vector<uint8_t>& pduData,uint8_t* fmData,int32_t fmDataLen);
};

class AUTOSAR_ARXML_EXPORT AutosarSignal
{
public:
    AutosarSignal(){}
    std::string name;                                  ///< 信号名称
    bool hasUB;
    bool isUB;
    uint32_t ubPosition=0;
    Autosar::ByteOrder packingByteOrder;               ///< 信号打包的字节序
    uint16_t startPosition;                            ///< 在PDU中的起始位置（单位：位）
    Autosar::CompuMethodPtr compuMethod;               ///< 信号的计算方法（用于原始值与物理值转换）
    Autosar::SwBaseTypePtr baseType;                   ///< 信号的基础数据类型
    uint32_t bitSize;                                   ///< 信号长度（单位：位）
    union{
        uint64_t uintRaw;
        int64_t  intRaw;
    }initRawValue;                                  ///< 信号的初始值（物理值）
    Autosar::DataConstrsPtr dataConstr;
    AutosarSignalPtr ubSignal;
    AutosarWeakPduPtr belongPdu;
    uint32_t mask;
    AutosarFramePtr belongFrame;
    /**
     * @brief 从原始消息数据中解码出信号的原始值
     * @param msgData 原始消息数据指针
     * @return 解码后的原始值
     */
    uint64_t decodeRawFromPduData(const uint8_t *msgData,uint16_t dataLen) const;

    /**
     * @brief 将信号的原始值编码到消息数据中
     * @param msgData 消息数据指针（输出）
     * @param rawValue 要编码的原始值
     */
    void encodeRawToPduData(uint8_t *msgData, uint16_t dataLen,unsigned long long rawValue) const;

    /**
     * @brief 从原始消息数据中处理得到信号的物理值
     * @param msgData 原始消息数据指针
     * @param outValue 输出的物理值
     * @return 处理成功返回true，否则返回false
     */
    bool processAsDouble(const uint8_t *msgData, double &outValue) const;

    /**
     * @brief 将原始值转换为物理值
     * @param rawValue 原始值
     * @return 转换后的物理值
     */
    double convertRawToPhysical(double rawValue) const;

    /**
     * @brief 将物理值转换为原始值
     * @param physicalValue 物理值
     * @return 转换后的原始值
     */
    double convertPhysicalToRaw(double physicalValue) const;

    /**
     * @brief 获取信号物理值的小数位数
     * @return 小数位数
     */
    int getDecimalPlaces();

    /**
     * @brief 获取原始值的最小值
     * @return 原始最小值
     */
    double minimumRawValue() const;

    /**
     * @brief 获取原始值的最大值
     * @return 原始最大值
     */
    double maximumRawValue() const;

    /**
     * @brief 获取物理值的最小值
     * @return 物理最小值
     */
    double minimumPhyValue() const;

    /**
     * @brief 获取物理值的最大值
     * @return 物理最大值
     */
    double maximumPhyValue() const;

    /**
     * @brief 获取信号的单位
     * @return 单位字符串（如："m/s"、"V"）
     */
    std::string getUnit() const;

    /**
     * @brief 根据键值获取信号的描述信息
     * @param key 描述信息的键值
     * @return 对应的描述字符串
     */
    std::string getSignalDescriptionValue(unsigned int key) const;

    /**
     * @brief 获取信号所有的描述信息（键值对）
     * @return 包含所有描述信息的键值对向量
     */
    std::vector<std::pair<uint32_t, std::string>> getSignalDescriptionValues();

    /**
     * @brief 从原始消息数据中获取信号的文本值和描述
     * @param msgData 原始消息数据指针
     * @param valueString 输出的文本值
     * @param descriptionString 输出的描述信息
     * @return 处理成功返回true，否则返回false
     */
    bool getTextValues(const uint8_t *msgData, std::string &valueString, std::string &descriptionString) const;

    /**
     * @brief 初始化信号的物理值（根据初始原始值计算）
     */
    void initPhysicalValue();
    bool isDiscrete();
    static uint16_t getStartBitByPosition(uint16_t bitPosition,bool isHighLowByteOrder,uint16_t bitSize);
    bool setStartBitByPosition(uint16_t bitPosition);
    double getInitValue();
};

struct AutosarSignalGroup
{
    std::string name;
    std::vector<AutosarSignalPtr> containSignals;
};

using PAutosarArxmlLib=std::shared_ptr<AutosarArxmlLib>;

class AUTOSAR_ARXML_EXPORT AutosarArxmlHandle
{
public:
    AutosarArxmlHandle();
    int parse(const std::string& path);
    std::unordered_map<std::string,AutosarEcuPtr>& getEcuCanMap();
    std::unordered_map<std::string,AutosarEcuPtr>& getEcuLinMap();
    std::unordered_map<std::string,AutosarEcuPtr>& getEcuFlexrayMap();
    std::unordered_map<uint32_t,AutosarFramePtr>& getAllCanFrames();
    std::unordered_map<uint32_t,AutosarFramePtr>& getAllLinFrames();
    std::unordered_map<std::string,AutosarFramePtr>& getAllFlexrayFrames();
    std::unordered_map<std::string,AutosarSignalGroupPtr> getAllFlexraySignalGroups();
    AutosarFramePtr getCanFrameById(uint32_t id);
    AutosarFramePtr getLinFrameById(uint32_t id);
    std::vector<uint32_t> getIdByDbNodeName(const std::string &nodeName);
    std::vector<uint32_t> getLinIdByDbNodeName(const std::string &nodeName);
    AutosarFramePtr getFbFrame(uint32_t slotId,uint16_t baseCycle,uint16_t cycleRepetition);
    AutosarFramePtr getFbFrame(int slotId, quint8 cycle);
    AutosarFramePtr getFbFrame(const std::string& name);
    AutosarFramePtr getCanFrame(const std::string& name);
    AutosarEcuPtr getFlexrayNodeByName(const std::string &node);
    AutosarSignalPtr getCanSignalByName(const std::string &name);
    AutosarSignalPtr getLinSignalByName(const std::string &name);
    AutosarSignalPtr getFlexraySignalByName(const std::string &name);
    std::pair<AutosarSignalPtr,AutosarFramePtr> findFlexraySignalAndFrameByName(const std::string &name);
    std::vector<Autosar::FlexrayClusterPtr> getAllFlexrayClusters();
    Autosar::FlexrayClusterPtr getFirstFlexrayCluster();
    void dealSignalsContainUB();
    void getCanFrameIsFD_BRS(uint32_t id,bool& isFd,bool& isBrs);

private:
    std::unordered_map<std::string,AutosarEcuPtr> m_ecuCanMap;
    std::unordered_map<std::string,AutosarEcuPtr> m_ecuLinMap;
    std::unordered_map<std::string,AutosarEcuPtr> m_ecuFlexrayMap;
    // 记录当前Arxml文件中所有ECU拥有的Frame
    std::unordered_map<uint32_t,AutosarFramePtr> m_canFrameMap;
    std::unordered_map<std::string,AutosarFramePtr> m_canFrameMapByName;
    std::unordered_map<uint32_t,AutosarFramePtr> m_linFrameMap;
    std::unordered_map<std::string,AutosarFramePtr> m_flexraynameFrameMap;
    std::unordered_map<std::uint32_t,AutosarFramePtr> m_flexrayIdFrameMap;
    PAutosarArxmlLib p_autosarArxmlParser=nullptr;

    void analysisCanModule();
    void analysisLinModule();
    void analysisFrModule();
};

#endif // AUTOSARARXMLHANDLE_H
