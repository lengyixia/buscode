#pragma once

enum class ModuleType
{
    ProgressBar=1,
    ComboBox,
    LED,
    Picture,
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
