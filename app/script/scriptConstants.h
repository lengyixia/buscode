#ifndef SCRIPTCONSTANTS_H
#define SCRIPTCONSTANTS_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <qnamespace.h>
#include <QMap>
#include <QVector>

const QMap<QString, Qt::Key> keyMap =
{
    {"0", Qt::Key_0},
    {"1", Qt::Key_1},
    {"2", Qt::Key_2},
    {"3", Qt::Key_3},
    {"4", Qt::Key_4},
    {"5", Qt::Key_5},
    {"6", Qt::Key_6},
    {"7", Qt::Key_7},
    {"8", Qt::Key_8},
    {"9", Qt::Key_9},
    {"a", Qt::Key_A},
    {"b", Qt::Key_B},
    {"c", Qt::Key_C},
    {"d", Qt::Key_D},
    {"e", Qt::Key_E},
    {"f", Qt::Key_F},
    {"g", Qt::Key_G},
    {"h", Qt::Key_H},
    {"i", Qt::Key_I},
    {"j", Qt::Key_J},
    {"k", Qt::Key_K},
    {"l", Qt::Key_L},
    {"m", Qt::Key_M},
    {"n", Qt::Key_N},
    {"o", Qt::Key_O},
    {"p", Qt::Key_P},
    {"q", Qt::Key_Q},
    {"r", Qt::Key_R},
    {"s", Qt::Key_S},
    {"t", Qt::Key_T},
    {"u", Qt::Key_U},
    {"v", Qt::Key_V},
    {"w", Qt::Key_W},
    {"x", Qt::Key_X},
    {"y", Qt::Key_Y},
    {"z", Qt::Key_Z},
    {"f1", Qt::Key_F1},
    {"f2", Qt::Key_F2},
    {"f3", Qt::Key_F3},
    {"f4", Qt::Key_F4},
    {"f5", Qt::Key_F5},
    {"f6", Qt::Key_F6},
    {"f7", Qt::Key_F7},
    {"f8", Qt::Key_F8},
    {"f9", Qt::Key_F9},
    {"f10", Qt::Key_F10},
    {"f11", Qt::Key_F11},
    {"f12", Qt::Key_F12},
    {"`", Qt::Key_QuoteLeft},
    {"~", Qt::Key_AsciiTilde},
    {"!", Qt::Key_Exclam},
    {"@", Qt::Key_At},
    {"#", Qt::Key_NumberSign},
    {"$", Qt::Key_Dollar},
    {"%", Qt::Key_Percent},
    {"^", Qt::Key_AsciiCircum},
    {"&", Qt::Key_Ampersand},
    {"*", Qt::Key_Asterisk},
    {"(", Qt::Key_ParenLeft},
    {")", Qt::Key_ParenRight},
    {"-", Qt::Key_Minus},
    {"_", Qt::Key_Underscore},
    {"=", Qt::Key_Equal},
    {"+", Qt::Key_Plus},
    {"[", Qt::Key_BracketLeft},
    {"]", Qt::Key_BracketRight},
    {"{", Qt::Key_BraceLeft},
    {"}", Qt::Key_BraceRight},
    {";", Qt::Key_Semicolon},
    {":", Qt::Key_Colon},
    {"'", Qt::Key_Apostrophe},
    {"\"", Qt::Key_QuoteDbl},
    {",", Qt::Key_Comma},
    {"<", Qt::Key_Less},
    {".", Qt::Key_Period},
    {">", Qt::Key_Greater},
    {"/", Qt::Key_Slash},
    {"?", Qt::Key_Question},
    {"\\", Qt::Key_Backslash},
    {"|", Qt::Key_Bar},
    {"backspace", Qt::Key_Backspace},
    {"enter", Qt::Key_Return},
};

static QVector<int> g_fdArbitrationRate = {
    1000000, 800000, 500000, 400000, 250000, 200000, 160000, 125000,
    100000, 83300, 80000, 62500, 50000, 40000, 33330
};

static QVector<int> g_fdDataRate = {
    5000000, 4000000, 3000000, 2500000, 2000000, 1600000, 1250000, 1000000,
    800000, 500000, 400000, 250000, 200000
};

int getfdArbitrationRateIndexByValue(int64_t value)
{
    for (int index = 0; index < g_fdArbitrationRate.size(); index++) {
        if (value == g_fdArbitrationRate[index]) {
            return index;
        }
    }

    return -1;
}

int getfdDataRateIndexByValue(int64_t value)
{
    for (int index = 0; index < g_fdDataRate.size(); index++) {
        if (value == g_fdDataRate[index]) {
            return index;
        }
    }

    return -1;
}

static QByteArray protocolArray;

void removeFromByteArray(QByteArray &byte, char num){
    for(int i = 0; i < byte.size(); i++){
        if (byte[i] == num){
            byte.remove(i, 1);
        }
    }
}

#endif // SCRIPTCONSTANTS_H
