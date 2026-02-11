#ifndef GLOBALDEFINE_H
#define GLOBALDEFINE_H
#include <stdint.h>
#include <QString>

#include <QList>

struct ProgrammeSettings{
    QString logDir; //日志目录
};

enum FlushConfigWidgetType
{
    FileFlushConfigDialog, FlushConfigDialog
};

template<typename T>
QByteArray Type2ByteArray(const T& t,bool changEndian)
{
    QByteArray ret((char*)&t,sizeof(T));
    if(changEndian)
        std::reverse(ret.begin(),ret.end());
    return ret;
}

#endif // GLOBALDEFINE_H
