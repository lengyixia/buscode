#ifndef SDEVGLOBALDEFINE_H
#define SDEVGLOBALDEFINE_H
#include <stdint.h>
#include <functional>
#include <vector>

typedef  void* XCPHandle;
struct XcpFrameLen{
    uint8_t maxCtoLen;  //0X8-0XFF
    uint16_t maxDtoLen; //0X8-0XFFFF
    uint16_t maxStimLen;//0X8-0XFFFF
};

enum ConnectMode{
    Normal =0,
    UserDefined
};

enum TransferType{
  CAN,
  USB,
  TCPIP,
  UDP,
  FLEXRAY,
  UNKNOWN=127
};

struct SessionState{ //当前会话状态
    char storeCalReq:1;
    char reserve1:1;
    char storeDaqReq:1;
    char clearDaqReq:1;
    char reserve2:2;
    char daqRunning:1;
    char resume:1;
};

struct ProtectionState{ //当前受保护状态
    char CalPage:1; //标定页被保护，需解锁才能使用
    char reserve1:1;
    char daq:1;  //1：daq被保护，需解锁才能使用
    char stim:1; //
    char pgm:1;
    char reserve2:3;
};

enum UnlockLevel{
    Unlock_Calibration = 0x1,
    Unlock_Daq = 0x4,
    Unlock_Stim= 0x8,
    Unlock_Program =0x10
};

struct SlaveStatus{
    char respNumber;
    SessionState sessState;
    ProtectionState ptnStated;
    char stateNumber;
    char sessionId[2];
};

enum MsgLevel{
    Info,
    Warning,
    Error
};

enum XcpAg{
    XCP_BYTE =1,
    XCP_WORD =2,
    XCP_DWORD=4,

    XCP_INVALID_AG=0xff
};

enum ElementValueType:char{
    E_UNKOWN_TYPE=0,
    E_CHAR=1,
    E_UCHAR=2,
    E_WORD=3,
    E_SHORT=E_WORD,
    E_UWORD=4,
    E_USHORT=E_UWORD,
    E_DWORD=5,
    E_INT=E_DWORD,
    E_UDWORD=6,
    E_UINT=E_UDWORD,
    E_FLOAT=7,
    E_LONGLONG=8,
    E_DOUBLE=9
};
struct XcpElementValue{
  ElementValueType elementValueType=E_UNKOWN_TYPE;
  union{
      int8_t chData;
      uint8_t uchData;
      int16_t shData;
      uint16_t ushData;
      int32_t  inData;
      uint32_t uinData;
      float    flData;
      int64_t  llData;
      uint64_t ullData;
      double   dbData;
      uint8_t  rawData[8];
  } Data;

  int getTypeLen()const{
    return getTypeLen(elementValueType);
  }
  static int getTypeLen(ElementValueType type){
      switch (type) {
      case E_CHAR:
      case E_UCHAR:
          return 1;
      case E_WORD:
      case E_USHORT:
          return 2;
      case E_DWORD:
      case E_UDWORD:
      case E_FLOAT:
          return 4;
      case E_LONGLONG:
      case E_DOUBLE:
          return 8;

          break;
      default:
          return 0;
          break;
      }
  }
  void fillTypeByLen(int len){
      switch (len) {
      case 1:
          elementValueType=E_UCHAR;
          break;
      case 2:
          elementValueType=E_UWORD;
          break;
      case 4:
          elementValueType=E_UDWORD;
          break;
      case 8:
          elementValueType=E_LONGLONG;
          break;
      default:
          elementValueType=E_UNKOWN_TYPE;
          break;
      }
  }

  double value()const{
      switch (elementValueType) {
      case E_CHAR:
          return Data.chData;
      case E_UCHAR:
          return Data.uchData;
      case E_WORD:
          return Data.shData;
      case E_USHORT:
          return Data.ushData;
      case E_DWORD:
          return Data.inData;
      case E_UDWORD:
          return Data.uinData;
      case E_FLOAT:
          return Data.flData;
      case E_LONGLONG:
          return Data.llData;
      case E_DOUBLE:
          return Data.dbData;
          break;
      default:
          return 0;
          break;
      }
  }
  void setValue(ElementValueType type,double value){
      elementValueType=type;
      switch (type) {
      case E_CHAR:
          Data.chData=value;
          break;
      case E_UCHAR:
          Data.uchData=value;
          break;
      case E_WORD:
          Data.shData=value;
          break;
      case E_USHORT:
          Data.ushData=value;
          break;
      case E_DWORD:
          Data.inData=value;
          break;
      case E_UDWORD:
          Data.uinData=value;
          break;
      case E_FLOAT:
          Data.flData=value;
          break;
      case E_LONGLONG:
          Data.llData=value;
          break;
      case E_DOUBLE:
          Data.dbData=value;
          break;
      default:
          break;
      }
  }
  void setValue(double value){
      setValue(elementValueType,value);
  }
};

typedef XcpElementValue Variant;
struct DaqMeasuredValue{
    char elementName[64];
    uint64_t time;
    XcpElementValue value;
    int daqChannel;
};

struct DaqProcessInfo{
    uint8_t PacketId=0x00;
    union{
        struct{
         uint8_t DAQ_CONFIG_TYPE:1;//0 = static DAQ list configuration,1 = dynamic DAQ list configuration
         uint8_t PRESCALER_SUPPORTED:1;//是否支持分频
         uint8_t RESUME_SUPPORTED:1;  //是否支持resume
         uint8_t BIT_STIM_SUPPORTED:1;
         uint8_t TIMESTAMP_SUPPORTED:1;
         uint8_t PID_OFF_SUPPORTED:1;
         uint8_t OVERLOAD_MSB:1;
         uint8_t OVERLOAD_EVENT:1;
        }daqConfigBit;
        uint8_t daqConfigChar;
    }daqConfig;
   uint16_t  maxDaqNum;
   uint16_t  maxEventChn;
   uint8_t   minDaqNum;
   union{
       struct{
         uint8_t Optimisation_Type:4;
         uint8_t Address_Extension_ODT:1;
         uint8_t Address_Extension_DAQ:1;
         uint8_t Identification_Field_Type:2;
       }daqKeyByteBits;
       uint8_t daqKeyByteChar;
   }daqKeyByte;
};

struct DaqResulutionInfo{
    uint8_t PacketId=0x00;
    uint8_t GRANULARITY_ODT_ENTRY_SIZE_DAQ;
    uint8_t MAX_ODT_ENTRY_SIZE_DAQ;
    uint8_t GRANULARITY_ODT_ENTRY_SIZE_STIM;
    uint8_t MAX_ODT_ENTRY_SIZE_STIM;
    union{
        struct{
        uint8_t  timestampSize:3;
        uint8_t  timestampFixed:1;
        uint8_t  timestampUnit:4;
        }timestampModeBit;
        uint8_t timestampModeByte;
    }TIMESTAMP_MODE;
    uint16_t TIMESTAMP_TICKS;
};

struct DaqlistMode{
   uint8_t PacketId;
   union{
       struct{
       uint8_t  SELECTED:1;
       uint8_t  DIRECTION:1;
       uint8_t  reserved:1;
       uint8_t  DTO_CTR:1;  //是否有计数字节
       uint8_t  TIMESTAMP:1;
       uint8_t  PID_OFF:1;
       uint8_t  RUNNING:1;
       uint8_t  RESUME:1;
       }currentModeBit;
       uint8_t currentModeByte;
   }currentMode;
   uint16_t reserved[2];
   uint16_t currentEventChnNumber;
   uint8_t CurrentPrescaler;
   uint8_t CurrentPriority;
};

struct DaqlistInfo{
   uint8_t PacketId;
   union{
       struct{
       uint8_t  PREDEFINED:1;
       uint8_t  EVENT_FIXED:1;//0 = Event Channel can be changed,  1 = Event Channel is fixed
       uint8_t  DAQ:1;
       uint8_t  STIM:1;
       uint8_t  RESERVED:4;
       }daqListPropertyBit;
       uint8_t daqListPropertyByte;
   }daqListProperty;
   uint8_t maxOdt;
   uint8_t maxOdtEntries;
   uint16_t FIXED_EVENT;
};


typedef char int8;

typedef std::vector<uint8_t> ByteArray;


typedef std::function<void(int,const char*)> DebugFunction;

typedef void (*callbk)(int,const char*);
typedef std::function<void(int,const char*)> callbkobj;

enum CalibrationValueType:char{

    ASCII  = 0,//(string)
    CURVE ,//(1-dimensional array with axes)
    MAP ,//(2-dimensional array with axes)
    CUBOID ,//(3-dimensional array with axes)
    CUBE_4 ,//(4-dimensional array with axes)
    CUBE_5 ,//(5-dimensional array with axes)
    VAL_BLK ,//(array without axes)
    VALUE, //(scalar)

    OtherType=127  //not recognised
};

struct CalibrationValueDimention{
    CalibrationValueType type;
    union{
      uint16_t CurveNumber;
      uint16_t ValueBlkNumber;
      struct{
          uint8_t row;
          uint8_t colunm;
      }mapAxis;
    }ValueNumber;
};

struct DaqEventChannelInfo{
    int8_t* name;
    int8_t* shortName;
    uint8_t channelNumber;
    enum:int8_t{
      daq,
      stim,
      daqstim
    }direction;
    uint8_t maxDaqList;
    uint32_t cycle;
    int8_t *cycleUnit;
    uint8_t m_priority;
};

struct CharactorInfo
{
    char name[128];
    CalibrationValueType calibateValueType;
    uint32_t address;
    uint8_t extAddress;
    char unit[16];
    double upLimit;
    double lowLimit;
    bool byteOrder; //暂时没用
    ElementValueType elementValueType;
};

struct MeasuredInfo
{
    char name[128];
    uint32_t address;
    uint8_t extAddress;
    char unit[16];
    double upLimit;
    double lowLimit;
    bool byteOrder;
    ElementValueType valueType;
    uint32_t arraySize=1;
};

struct DaqId
{
    uint8_t channel;
    uint32_t id;
};

struct CanCommBaudrate{
    int abitBaudrate; //CAN:波特率，CANFD:仲裁段
    float abitSamplePoint; //CAN:采样点，CANFD:仲裁段采样点

    int dbitBaudrate; //CAN:无用，CANFD:数据段波特率
    float dbitSamplePoint; //CAN:无用，CANFD:数据段采样点
};
struct EcuParamit
{
    uint32_t broadCastCanId;
    uint32_t masterCanId;
    uint32_t slaveCanId;
    uint8_t maxDlc;
    /// @date: 2025.09.05 change by mahg
    /// @brief:添加
    uint8_t maxDlcRequired;
    uint8_t paddingData;
    uint8_t reserved;
    //---------------
    DaqId daqIds[8];
    uint8_t daqIdNum;
    CanCommBaudrate canCommBaudrate;

    DaqProcessInfo daqProcessInfo;
    DaqResulutionInfo daqResulutionInfo;
};


#define ArrSize(arr) (sizeof(arr)/sizeof((arr[0])))

struct CanOption{
    char chnName[64];
    bool isCanfd;
    bool txUseBrs;
    uint32_t txId;
    uint32_t rxId;
    DaqId daqId[8];
    uint8_t daqIdNumber;

    /// @date: 2025.09.04 change by mahg
    /// @brief:有些控制器必须发满MaxCtoSize字节
    uint8_t maxDLC;
    bool requiredMaxDLC;
    char paddingData;
}; //CAN配置

struct EthOption{
    char hostAddress;
    int txId;
    int rxId;
    int daqId[255];
    uint8_t daqIdNumber;
}; //以太网配置

struct TransferParamit{
    TransferType type=UNKNOWN;
    union {
        CanOption canOp;
        EthOption ethOp;
    }TransferOption;
};
enum ECU_ACCESS_TYPE{
    ECU_ACCESS_NOT_ALLOWED,
    ECU_ACCESS_WITHOUT_XCP_ONLY,
    ECU_ACCESS_WITH_XCP_ONLY,
    ECU_ACCESS_DONT_CARE
};
enum XCP_READ_ACCESS_TYPE{
   XCP_READ_ACCESS_NOT_ALLOWED,
   XCP_READ_ACCESS_WITHOUT_ECU_ONLY,
   XCP_READ_ACCESS_WITH_ECU_ONLY,
   XCP_READ_ACCESS_DONT_CARE
};
enum XCP_WRITE_ACCESS_TYPE{
    XCP_WRITE_ACCESS_NOT_ALLOWED,
    XCP_WRITE_ACCESS_WITHOUT_ECU_ONLY,
    XCP_WRITE_ACCESS_WITH_ECU_ONLY,
    XCP_WRITE_ACCESS_DONT_CARE
};

struct XcpPage
{
   uint8_t pageNumber;
   ECU_ACCESS_TYPE ecuAcessType;
   XCP_READ_ACCESS_TYPE xcpReadAccessType;
   XCP_WRITE_ACCESS_TYPE xcpWriteAccessType;
};
#define MaxPageInOneSeg 255
struct XcpSegment
{
   uint8_t segmentNumber;
   XcpPage pages[MaxPageInOneSeg];
   uint8_t realPageNum;
};

enum DaqMeasureState{
    DaqMeasuredNotStart =0,
    DaqMeasuredRuning =1,
    DaqMeasuredRecvOverTime =2
};

enum CompuMethodType{
    IDENTICAL=0,
    FORM,
    LINEAR,
    RAT_FUNC
};

struct ElementCompuMethod{
    ElementCompuMethod():type(IDENTICAL){}
    CompuMethodType type;
    union{
        struct{
            double factor;
            double offset;
        }linearPara;//f(x)=factor*x+offset; x为raw值，f(x)为物理值
        struct{
            float a;
            float b;
            float c;
            float d;
            float e;
            float f;
        }ratFuncPara; //f(x)=(ax^2+bx+c)/(dx^2+ex+f);x为物理值，f(x)为raw值
    }compuMethodPara;

};

//把rxDataMessage 强转为wizbus::RxDataMessage 进行处理（见wizbuslib库）
typedef void (* RawDataCallback)(const void* rxDataMessage);
typedef std::function<void(const void* rxDataMessage)> RawDataCallbackObj;
//时间为UTS时间，单位ms
typedef std::function<void(const char*,const Variant* v,uint64_t time)> DaqCalcValueCallBack;

typedef std::function<void(const int8* /*a array of chn names list*/)> PortInfoCbObj;
typedef std::function<void(const char* name,uint64_t timeMs, double* Value)> StimElementValueCallbackObj;
#endif // GLOBALDEFINE_H

