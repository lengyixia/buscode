#pragma once
#include<QObject>
enum class ModuleType
{
    ProgressBar=1,
    ComboBox,
    LED,
    Picture,
    LCD,
    AnalogGauge,
    StaticText,
<<<<<<< HEAD
    Clock
=======
    GroupBox
>>>>>>> 123c6473854b049135fcbe50ae7824a678070e0f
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

//enum class GearType {
//    First,
//    Second,
//    Third,
//    Fourth,
//    Fifth
//};

struct sigInfo{
    quint32 msgid;
    QString vname;
    QString sigName;
    QString customname;
    QString value;
};

enum signalType{
  signalContinuous,
  signalDiscrete,
  signalGroup
};

struct signalInfo
{
    quint32 m_msgId;//QString m_frameName;
    QString m_vname;//通道名
    QString m_sigName;
    QStringList m_valueList;
    QString m_unit;
    double m_minPhyValue;
    double m_maxPhyValue;
    double defaultValue;
    QString defaultText;
public:
    void reset();
    void printSignalInfo();
};
