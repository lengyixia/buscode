#ifndef REPLAYINFO_H
#define REPLAYINFO_H

#include <QString>
#include <QMap>

//回放要使用到的数据
struct ReplayInfo
{
    QString filePath;
    bool isOnline = false;
    int cycles = 1;         //回放次数
    int speed = 1;          //回放的倍数
    int dir = 2;            //需要显示的方向，1:tx 2:rx 3:both
    QMap<QString,QString> channelMap;

//    bool operator==(const ReplayInfo &info)
//    {
//        if(this == &info) return true;
//        return this->filePath == info.filePath && this->isOnline == info.isOnline &&
//               this->cycles == info.cycles && this->speed == info.speed && this->dir == info.dir;
//    }

//    bool operator!=(const ReplayInfo &info)
//    {
//        if(this == &info) return false;
//        return this->filePath != info.filePath || this->isOnline != info.isOnline ||
//               this->cycles != info.cycles || this->speed != info.speed || this->dir != info.dir;
//    }
};

#endif // REPLAYINFO_H
