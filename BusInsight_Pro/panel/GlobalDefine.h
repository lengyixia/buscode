#pragma once
#include<QObject>
#include<QColor>
#include"FibexKey.h"
#define DYColor QColor(0,128,128)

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
    MediaPlayer
};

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

enum signalType{
  signalContinuous, //只显示模拟量
  signalDiscrete,   //只显示离散量
  signalGroup,      //groupbox专属
  signalAll,   //模拟量，离散量都显示
  noSiganl
};

struct signalInfo
{
    signalType type; //1:离散量 0：模拟量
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
public:
    void reset();
    void printSignalInfo();
};

enum class ClockType{
    SystemTime,
    TimerNumber,
    Timing
};

enum class TimingType{
    NoAct,
    StartAct,
    StopAct
};

enum class msgType{
    canMsg,
    FlexMsg
};

QString color2rgb(const QColor &color,const QString &colorFormat="rgb");
QSharedPointer<QMap<int,QString>> splitSignalValueList(const QStringList & valueList);
