#pragma once
//#include"a2ltreemodel.h"
//#include"a2lfile.h"

#include<QPointer>
#include<QString>
#include<vector>
#include<QMap>
/*---------------------operate result status code---------------------*/
enum class A2lOperateResult:qint32
{
    Success=0,
    Failed,
    InvalidInput,
    Nullptr,
    NotExist,
    OpenFileFailed,
    HasMultiEcu
};


/*---------------------characteristic related---------------------*/
enum class CharacteristicType{
    Linear,
    Curve,
    Map
};


struct RecordLayout
{
    QString m_name;
    QString m_dataType; //数据类型 float，int等
};


enum class ConversionType
{
    Identical=0,
    Form,
    Linear,
    RatFunc,
    TabIntp,
    TabNoIntp,
    TabVerb
};


struct Coeffs
{
    QString m_a;
    QString m_b;
    QString m_c;
    QString m_d;
    QString m_e;
    QString m_f;
};


struct CoeffsLinear
{
    QString m_a;
    QString m_b;
};


struct CompuMethod
{
    void information();
    QString m_name;
    QString m_longIdentifier;
    QString m_conversionType;//
    QString m_format;
    QString m_unit; //单位
    Coeffs m_coeffs;
    CoeffsLinear m_coeffsLinear;
    QString m_compuTabRef;
    QString m_formula;
    QString m_formulaInv;
    QString m_refUnit;
    QString m_statusStringRef;
};


struct AxisDescr
{
    void information() const;
    QString m_attribute;
    QString m_inputQuantity;
    QString m_conversion;
    QString m_maxAxisPoints;
    QString m_lowerLimit;
    QString m_upperLimit;
    QString m_extendLowerLimit;
    QString m_extendUpperLimit;
    QString m_readOnly;
    QString m_byteOrder;
    QString m_deposit;
    QString m_format;
    QString m_axisPtsRef;
    QString m_fixAxisParDistOffset;
    QString m_fixAxisParDistDistance;
    QString m_fixAxisParDistNumberapo;
};


struct Characteristic
{
    void information();

    QString m_name;//标定量名称
    QString m_longIdentifier;
    QString m_type; //linear，curve，map
    QString m_address; //地址
    QString m_deposit; //跟存储相关的
    QString m_maxDiff; //最大分辨率
    QString m_conversion;
    QString m_lowerLimit; //上限
    QString m_upperLimit; //下限
    QString m_extensionAddr; //扩展地址
    QString m_extensionLowerLimit;
    QString m_extensionUpperLimit;
    QString m_byteOrder; //字节序
    RecordLayout m_recordLayout;

    QMap<QString,QString> *m_parameters{nullptr};
    QList<QPair<QString,QString>> m_optParList;
    QList<QList<QPair<QString,QString>>> m_axis;//map size=2,curve size=1,value size=0
    QList<AxisDescr> m_axisDescrList;
};


/*---------------------measurement related---------------------*/
enum class MeasurementDataType{
    UBYTE,
    SBYTE,
    UWORD,
    SWORD,
    ULONG,
    SLONG,
    FLOAT32_IEEE,
};


struct Measurement
{
    void information();
    QString m_name;
    QString m_longIdentifier;
    QString m_dataType;//数据类型 float，int等
    QString m_conversion; //compumethod 的名字
    QString m_resolution;
    QString m_accuracy;
    QString m_lowerLimit; //上限
    QString m_upperLimit; //下限
    QString m_byteOrder; //字节序
    QString m_ecuAddress; //地址
    QString m_ecuAddressExtension; //扩展地址
    QString m_format; //格式
    QString m_unit;  //单位
    QMap<QString,QString> *m_parameters{nullptr};
    QMap<QString,QString> *m_optParameters{nullptr};
};


/*---------------------protocol layer related---------------------*/
struct CommunicationMode
{
    void information();
    void clear();
    QString m_isSlaveSupportBlockMode;
    QString m_isMasterSupportBlockMode;
    QString m_maxBs;
    QString m_minSt;
    //const CommunicationMode& operator=(const CommunicationMode& rHand);
};


struct ProtocolLayer
{
    ProtocolLayer();
    void initCmd();
    void information();
    void clear();
    QString m_version;//a2ml version
    QString m_t1;//time unit=ms
    QString m_t2;
    QString m_t3;
    QString m_t4;
    QString m_t5;
    QString m_t6;
    QString m_t7;
    QString m_maxCto;
    QString m_maxDto;
    QString m_byteOrder;
    QString m_addressGranlarity;
    QMap<quint8,QPair<QString,bool>> m_optionanCmd;
    CommunicationMode m_block;
    QString m_interleaved;//QUEUE_SIZE
    QString m_seedAndKeyExternalFunction;//Name of the Seed&Key function
    //const ProtocolLayer& operator=(const ProtocolLayer& rHand);
};


/*---------------------daq related---------------------*/
struct Stim
{
    void information();
    void clear();
    QString m_granularityOdtEntrySizeStim;
    QString m_maxOdtEntrySizeStim;  /* MAX_ODT_ENTRY_SIZE_STIM */
    QString m_bitStimSupported;//bitwise stimulation
};


struct TimeStampSupported
{
    void information();
    void clear();
    QString m_timestampTicks;
    QString m_timestampSize;
    QString m_timeResolution;
    QString m_timestampFixed;//TIMESTAMP_FIXED
};


struct OdtEntry
{
    void information();
    void clear();
    QString m_odtEntryNumber;//ODT_ENTRY number
    QString m_addressOfElement;//address of element
    QString m_addressExtension;//address extension of element
    QString m_elementSize;//size of element [AG]
    QString m_bitOffset;//BIT_OFFSET
};


struct Odt
{
    void information();
    void clear();
    QString m_odtNumber;
    QList<OdtEntry> m_odtEntryList;
};


struct DaqList
{
    void information();
    void clear();
    QString m_daqListNumber;//DAQ_LIST_NUMBER
    QString m_daqListType;
    QString m_maxOdt;
    QString m_maxOdtEntries;
    QString m_firstPid;
    QString m_eventFixed;
    QList<Odt> m_preDefinedList;
};


struct Event
{
    void information();
    void clear();
    QString m_eventChannelName;
    QString m_eventChannelShortName;
    QString m_evntChannelNumber;
    QString m_eventType;//EVENT_CHANNEL_DIRECTION
    QString m_maxDaqList;
    QString m_timeCycle;
    QString m_timeUnit;
    QString m_priority;
};


struct DaqOptional
{
    void information();
    void clear();
    QString m_prescalerSupported;
    QString m_resumeSupported;
    Stim m_stim;
    TimeStampSupported m_timestampSupported;
    QString m_pidOffSupported;
    QList<DaqList> m_daqList;
    QList<Event> m_eventList;
} ;


struct Daq
{
    void information();
    void clear();
    QString m_daqType;
    QString m_maxDaq;
    QString m_maxEventChannel;
    QString m_minDaq;
    QString m_optimisationType;
    QString m_addressExtension;
    QString m_identificationFieldType;
    QString m_granularityOdtEntrySizeDaqType;
    QString m_maxOdtEntrySizeDaq;
    QString m_overloadIndicationType;
    DaqOptional m_optional;
};


/*---------------------daq event related---------------------*/
struct DaqEvent
{
    void clear();
    QList<QString> m_fixedEventList;
    QList<QString> m_availableEventList;
    QList<QString> m_defaultEventList;
};


/*---------------------pag related---------------------*/
struct Pag
{
    void information();
    void clear();
    QString m_maxSegment;
    QString m_freezeSupported;
};


/*---------------------pgm related---------------------*/
struct Sector
{
    void information() const;
    void clear();
    QString m_sectorName;
    QString m_sectorNumber;
    QString m_address;
    QString m_length;
    QString m_clearSequnceNumber;
    QString m_programSequnceNumber;
    QString m_programMethod;
};


struct Pgm
{
    void information();
    void clear();
    QString m_pgmMode;
    QString m_maxSectors;
    QString m_maxCtoPgm;
    QList<Sector> m_sectorList;
    CommunicationMode m_communicationMode;
    QString m_interleaved;//QUEUE_SIZE_PGM
};


/*---------------------segment related---------------------*/
struct CheckSum
{
    void information();
    void clear();
    QString m_checkSumType;
    QString m_maxBlockSize;//maximum block size  for checksum calculation
    QString m_externalFunction;//Name of the Checksum function including file extension without path
};


struct Page//PAGES for this SEGMENT multiple possible
{
    void information();
    void clear();
    QString m_pageNumber;
    QString m_ecuAccessType;
    QString m_xcpReadAccessType;
    QString m_xcpWriteAccessType;
    QString m_initSegment;//references segment that initialises this page
};


struct AddressMapping
{
    void information();
    void clear();
    QString m_sourceAddress;
    QString m_destinationAddress;
    QString m_length;
};


struct Segment
{
    void information();
    void clear();
    QString m_segmentNumber;//SEGMENT_NUMBER
    QString m_pageNumber;//number of pages
    QString m_extensionAddress;//ADDRESS_EXTENSION
    QString m_compressMethod;//COMPRESSION_METHOD
    QString m_encryptionMethod;//ENCRYPTION_METHOD
    //optoinal
    CheckSum m_checkSum;
    QList<Page> m_pageList;
    QList<AddressMapping> m_addressMappingList;
    QString m_pgmVerify;//verification value for pgm
};


/*---------------------common parameter related---------------------*/
struct CommonParameters
{
    void clear();
    ProtocolLayer m_protocolLayer;
    Segment m_segment;
    Daq m_daq;
    Pag m_pag;
    Pgm m_pgm;
    DaqEvent m_daqEvent;
};


/*---------------------can parameter related---------------------*/
struct DaqListCanId
{
    void information();
    void clear();
    QString m_daqListNumber;//reference to DAQ_LIST_NUMBER
    QString m_variable;
    QString m_fixed;//this DAQ_LIST always on this CAN_ID
};


struct EventCanIdList
{
    QString m_eventNumber;
    QList<QString> m_eventCanIdList;
};


struct CanParameters
{
    void information();
    void clear();
    QString m_version;//XCP on CAN version e.g. "1.0" = 0x0100
    QString m_broadcastCanId;//Auto detection CAN-ID
    QString m_masterCanId;//master -> slaves Bit31= 1: extended identifier
    QString m_slaveCanId;//CMD/STIM CAN-ID master -> slave Bit31= 1: extended identifier
    QString m_baudrate;// BAUDRATE [Hz]
    QString m_samplePoint;//sample point [% complete bit time]
    QString m_sampleRate;
    QString m_btlCycle;//BTL_CYCLES slots per bit time
    QString m_sjw;//length synchr. segment [BTL_CYCLES]
    QString m_syncEdge;
    QString m_maxDlcRquired;//master to slave frames always to have DLC = MAX_DLC = 8
    QString m_padding;
    QList<DaqListCanId> m_daqListCanId;
    QList<EventCanIdList> m_eventCanId;
    //for CAN_FD
    QString m_canFdMaxDlc;
    QString m_canFdDataTransferBaudrate;
    QString m_canFdSamplePoint;
    QString m_canFdBtlCycles;
    QString m_canFdSjw;
    QString m_canFdSyncEdge;
    QString m_canFdMaxDlcRequired{"0"};
    QString m_canFdSecondarySamplePoint;
    QString m_canFdTransceiverDelayCompensatoin;
};


struct XcpOnCan
{
    void clear();
    CanParameters m_canParameters;
    CommonParameters m_commonParameters;
};


/*---------------------get group info---------------------*/
struct Group
{
    QString m_groupName;
    QString m_isRoot;
    QStringList m_measurementList;
    QStringList m_characteristicList;
    QStringList m_subGroupNameList;
    //QList<Group*> m_subGroupList;
};


/*---------------------data structure difinition end---------------------*/
class A2LFILE;
class Q_DECL_EXPORT A2lLib : public QObject
{
    Q_OBJECT

public:
    A2lLib(QObject *parent = nullptr);
    ~A2lLib();

    /**
    * @brief parse parse the give a2l file
    * @param a2lFullName include path and file name
    * @return operate status
    */
    A2lOperateResult  parseA2l(const QString &fullA2lName);


    /**
     * @brief getCurrentA2lPath：获取解析好的a2l文件路径
     * @return ：文件路径
     */
    QString getCurrentA2lPath()const{return m_fileFullName;}


    /**
     * @brief setCurrentEcu：当a2l中有多个ecu时调用这个接口指定使用的ecu
     * @param ecuName：ecu名称
     * @return 解析结果
     */
    A2lOperateResult  setCurrentEcu(const QString &ecuName);


    /**
     * @brief getEcuNameList：获取a2l中包含的ecu名称
     * @return ：名称列表
     */
    QList<QString> getEcuNameList();


    /**
     * @brief getAllModuleName get a2l all module name
     * @param nameList the names will append to the QStringList
     * @return operate status
     */
    A2lOperateResult getAllCharacteristicName(QStringList &nameList);


    /**
     * @brief getAllMeasurementName：获取解析到的所有测量量名称
     * @param nameList：测量量名称列表
     * @return ：函数执行结果
     */
    A2lOperateResult getAllMeasurementName(QStringList &nameList);


    /**
     * @brief getCharactNode get characteristic or measurement node all infomation
     * @param nodeName measurement or characteristic name
     * @param nodePtr measurement or characteristic pointer,return value will be asigened to it
     * @return：函数执行结果
     */
    A2lOperateResult getCharactInfo(const QString &nodeName,Characteristic* charactInfo);


    /**
     * @brief getMeasureInfo：获取某个测量量相关信息
     * @param nodeName：测量量名称
     * @param measureInfo：输出的测量量信息
     * @return ：函数执行结果
     */
    A2lOperateResult getMeasureInfo(const QString &nodeName,Measurement* measureInfo);


    /**
     * @brief getEventInfo get all event infomation
     * @return when no event,there be an empty list
     */
    const QList<Event>& getEventInfo();


    /**
     * @brief getCanPara get can setting related para
     * @return：CAN 总线参数相关的结构体
     */
    const CanParameters& getCanPara();


    /**
     * @brief getProtocolLayer time cto dto and command related para
     * @return：XCP协议相关的参数
     */
    const ProtocolLayer& getProtocolLayer();


    /**
     * @brief isCmdValid：检验某个命令该ecu是否支持
     * @param cmdValue    hex type
     * @return if ecu support the cmd,return true
     */
    bool isCmdValid(const quint8 &cmdValue);


    /**
     * @brief getDaqPara：获取daq相关的信息
     * @return：daq信息
     */
    const Daq& getDaqPara();


    /**
     * @brief getDaqList：获取daq列表
     * @return
     */
    const QList<DaqList>& getDaqList();


    /**
     * @brief getStimPara：获取stim相关信息
     * @return
     */
    const Stim& getStimPara();


    /**
     * @brief getTimeStampPara：获取时间戳格式说明
     * @return
     */
    const TimeStampSupported& getTimeStampPara();


    /**
     * @brief getDaqOtherPara：获取daq相关的其他参数
     * @return
     */
    const DaqOptional& getDaqOtherPara();


    /**
     * @brief getSegment：获取段消息
     * @return
     */
    const Segment& getSegment();


    /**
     * @brief getAddressMapping：获取地址映射关系数据
     * @return
     */
    const QList<AddressMapping>& getAddressMapping();


    /**
     * @brief getPages：获取页参数
     * @return
     */
    const QList<Page>& getPages();


    /**
     * @brief getChecksumInfo
     * @return
     */
    const CheckSum& getChecksumInfo();


    /**
     * @brief getPgmInfo：获取刷程相关参数
     * @return
     */
    const Pgm& getPgmInfo();


    /**
     * @brief getSectors
     * @return
     */
    const QList<Sector>& getSectors();


    /**
     * @brief getPageInfo：获取某个页参数
     * @return
     */
    const Pag& getPageInfo();


    /**
     * @brief getGroupList：获取测量量额标定量的所有分组
     * @return
     */
    const QList<Group>&  getGroupList();


    /**
     * @brief getDataSegmentList：获取某个段对应的所有页映射
     * @param dataSegmentList
     * @return
     */
    A2lOperateResult getDataSegmentList(QList<QPair<QString,QList<Page>>> &dataSegmentList) const;//dataSegment number,pagelist


    /**
     * @brief getA2lVersion：获取ASAP2版本
     * @param version
     * @return
     */
    int getA2lVersion(QString &version);


    /**
     * @brief getEcuVersion：获取ecu中软件的版本信息
     * @param versionAndProjectNo：软件工程号和对应的版本号
     * @return
     */
    int getEcuVersion(QMap<QString,QString> &versionAndProjectNo);


    /**
     * @brief getA2lCreateDateTime：获取a2l创建日期
     * @param dateTime
     * @return
     */
    int getA2lCreateDateTime(QString &dateTime);


    /**
     * @brief getCompuMethod：获取转换公式
     * @param compuMethodName：公式名称
     * @param compuMethod：公式
     * @return
     */
    int getCompuMethod(const QString compuMethodName,CompuMethod &compuMethod);

private:
    void readSubset();

    A2lOperateResult parseCurrentEcu( QString &ecuContent);
    void clearOldData();
    QString m_fileFullName;//a2l文件路径和名称
    A2LFILE *mp_a2lFile{nullptr};//根节点
    QMap<QString,QString> m_ecuMap;
    QStringList m_a2lContent;//a2l内容，一个string 代表a2l文件里的一行
    QMap<QString,QPair<quint64,quint64>> m_moduleNameMap;//一个ecu对应的行数，比如100行到1000行属于ecu1的内容，其余属于ecu2的内容
    QList<Group> m_groupInfoList;//标定量和测量量分组信息
};

