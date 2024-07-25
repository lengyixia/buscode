#include"GlobalDefine.h"
#include"lasaLog.h"

void signalInfo::reset()
{
    m_msgId=0;
    m_vname.clear();
    m_sigName.clear();
    m_valueList.clear();
    m_unit.clear();
    m_minPhyValue=0;
    m_maxPhyValue=0;
    defaultValue=0;
    defaultText.clear();

}

void signalInfo::printSignalInfo()
{
    sabug<<"m_msgId:"<<m_msgId<<"m_vname:"<<m_vname
        <<"m_sigName:"<<m_sigName<<"m_valueList:"<<m_valueList
       <<"m_unit:"<<m_unit<<"m_minPhyValue:"<<m_minPhyValue
      <<"m_maxPhyValue:"<<m_maxPhyValue<<"defaultValue:"<<defaultValue
     <<"defaultText:"<<defaultText;
}

QString color2rgb(const QColor &color, const QString &colorFormat)
{
    if (colorFormat == "rgba")
    {
        return QString("rgba(%1,%2,%3,%4)")
                .arg(color.red())
                .arg(color.green())
                .arg(color.blue())
                .arg(color.alpha());
    }
    else if (colorFormat == "rgb")
    {
        return QString("rgb(%1,%2,%3)")
                .arg(color.red())
                .arg(color.green())
                .arg(color.blue());
    }
    return color.name();
}

QSharedPointer<QMap<int,QString>> splitSignalValueList(const QStringList &valueList)
{
    QSharedPointer<QMap<int,QString>> splitted{new QMap<int,QString>};
    foreach(auto item,valueList)
    {
        int pos = item.indexOf(']');
        if(pos != -1)
        {
            splitted->insert(item.mid(1,pos-1).toInt(),item.mid(pos+1));
        }
    }
    return splitted;
}
