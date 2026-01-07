#pragma once
#include<QObject>
#include<QColor>
#include"FibexKey.h"
#define DYColor QColor(0,128,128)

struct Cpp;

/// @date: 2024.08.23 change by jyq
/// @brief:组件类型
enum class ItemType
{
    ProgressBar=1,
    ComboBox,
    LED,
    Picture,
    LCD,
    AnalogGauge,
    DisplayValue,
    Clock,
    CheckBox,
    RadioButton,
    ImageItem,
    Thermometer,
    GroupBox,
    Button,
    TextEditor,
    SpinBox,
    TrackBar,
    MediaPlayer,
    ControlGroupBox,
    VerticalTrackBar
};

/// @date: 2024.08.23 change by jyq
/// @brief:区分组件时显示组件还是发送组件
enum class component
{
    Display = 0,
    SendData,
    nothing
};

enum class LineType
{
    Appearance = 0,
    General,
    Settings,
    Symbol,
    BasicSettings,
    Gear,
};

enum class EditType
{
    IntType=0,
    DoubleType,
    StringType,
    ColorType,
    EnumType
};


struct sigInfo{
    quint32 msgid;
    QString vname;
    QString sigName;
    QString customname;
    QString value;
};

//用于标记一个信号（包含系统变量）的item类型
enum ItemOfSignalType:uint8_t{
  signalContinuous, //模拟量
  signalDiscrete,   //离散量
  signalString, //字符串


  NotSignalItem = 0xff, //不是一个信号
};

Q_DECLARE_FLAGS(TreeItemType, ItemOfSignalType);

//用于标记想选择哪种类型的信号
enum SelectType:uint8_t{
    selectContinuous, //选择模拟量信号
    selectDiscrete,   //选择离散量信号
    selectString, //选择字符串信号
    selectContinuousAndDiscrete, //选择模拟量和离散量信号
    selectAll,   //模拟量，离散量、字符串都显示

    selectSignalGroup,   //期望选择信号组

    selectInvalid =0xff
};


/// @date: 2024.08.23 change by jyq
/// @brief:信号选择返回结构体
struct signalInfo
{
    ItemOfSignalType type; //1:离散量 0：模拟量
    quint32 m_msgId;//QString m_frameName;
    QString m_vname;//通道名
    QString m_sigName;
    QStringList m_valueList;
    QString m_unit;
    double m_minPhyValue;
    double m_maxPhyValue;
    double defaultValue;
    QString flexFrameName;
    QString defaultText;
    qint16 m_baseCycle;
    qint16 m_cycleRepetition;
    int decimalNumber;
    QString m_sysVarName;

    //someip
    QString m_fieldName;
    QString m_fileName;
    QString m_instanceName;
    QString m_itemInfo;
    std::uint16_t m_serviceInstanceId;
    std::uint16_t m_serviceId;
    std::shared_ptr<Cpp> m_cpp;
public:
    void reset();
    void printSignalInfo();
};

/// @date: 2024.08.23 change by jyq
/// @brief:clock组件功能类型
enum class ClockType{
    SystemTime,
    TimerNumber,
    Timing
};

/// @date: 2024.08.23 change by jyq
/// @brief:clock组件延迟开始结束的状态
enum class TimingType{
    NoAct,
    StartAct,
    StopAct
};

/// @date: 2024.08.23 change by jyq
/// @brief:组件修改信号帧类型
enum class msgType{
    canMsg=0,
    FlexMsg,
    AllMsg
};

QString color2rgb(const QColor &color,const QString &colorFormat="rgb");
QSharedPointer<QMap<int,QString>> splitSignalValueList(const QStringList & valueList);
