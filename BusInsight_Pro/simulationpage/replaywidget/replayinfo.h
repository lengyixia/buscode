#ifndef REPLAYINFO_H
#define REPLAYINFO_H

#include <QString>
#include <QMap>
#include <QSet>

struct ChnSelect{
    QString defhn;
    QMap<QString,QString> userMap;
};

//回放要使用到的数据
struct ReplayInfo
{
    QString filePath;
    bool isOnline = false;
    int cycles = 1;         //回放次数
    int speed = 1;          //回放的倍数
    int dir = 2;            //需要显示的方向，1:tx 2:rx 3:both

    ChnSelect canCahnSelect;
    ChnSelect linCahnSelect;
    ChnSelect frCahnSelect;

    //filter
    bool isInclude;         //true:包含模式，排除模式
    QSet<quint32> filterIdSet;
};

#endif // REPLAYINFO_H







//#ifndef REPLAYINFO_H
//#define REPLAYINFO_H

//#include <QString>
//#include <QMap>
//#include <QSet>

////回放要使用到的数据
//struct ReplayInfo
//{
//    QString filePath;
//    bool isOnline = false;
//    int cycles = 1;         //回放次数
//    int speed = 1;          //回放的倍数
//    int dir = 2;            //需要显示的方向，1:tx 2:rx 3:both
//    QMap<QString,QString> channelMap;

//    //filter
//    bool isInclude;         //true:包含模式，排除模式
//    QSet<quint32> filterIdSet;
//};

//#endif // REPLAYINFO_H
