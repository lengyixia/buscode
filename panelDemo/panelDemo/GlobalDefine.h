#pragma once

enum class ModuleType
{
    ProgressBar=1,
    ComboBox,
    LED,
};

enum class LineType
{
    Appearance = 0,
    General,
    Settings,
    Symbol,
    BasicSettings,
};

enum class EditType
{
    IntType=0,
    DoubleType,
    StringType,
    ColorType,
    EnumType
};
