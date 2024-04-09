#pragma once
#include <QString>
#include <QMap>

namespace Vector {
namespace LDF {



class message
{
public:
  //  message();

public:
    QString frmName;
    QString frmId;
    QString frmTransNodeName;
    QString frmLength;   //可能为0（表示为空）
    QMap<quint8,QString> signalsMap;

};


}
}
