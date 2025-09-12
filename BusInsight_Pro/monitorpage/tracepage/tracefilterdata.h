#ifndef TRACEFILTERDATA_H
#define TRACEFILTERDATA_H


#include <QSet>
#include "traceitem.h"
#include "busdataframe.h"
#include "utils.h"
#include "someiphelp.h"

//保存需要过滤的数据
class TraceFilterData
{
public:
    void addChnName(const QString &chnName) {m_chnNameSet.insert(chnName);}
    void addId(const QString &id) {m_idSet.insert(id);}
    void addFrameType(const QString &type) {m_frameTypeSet.insert(type);}
    void addIsTx(const QString &dir) {m_dirSet.insert(dir);}

    void delChnName(const QString &chnName) {m_chnNameSet.remove(chnName);}
    void delId(const QString &id) {m_idSet.remove(id);}
    void delFrameType(const QString &type) {m_frameTypeSet.remove(type);}
    void delIsTx(const QString &dir) {m_dirSet.remove(dir);}

    bool hasChnName(const QString &chnName) {return m_chnNameSet.contains(chnName);}
    bool hasId(const QString &id) {return m_idSet.contains(id);}
    bool hasType(const QString &type) {return m_frameTypeSet.contains(type);}
    bool hasDir(const QString &dir) {return m_dirSet.contains(dir);}

    bool has(int col,const QString &n)
    {
        if(col==0) return hasChnName(n);
        else if(col==1) return hasType(n);
        else if(col==2) return hasDir(n);
        else if(col==3) return hasId(n);
        return false;
    }

    bool isNeedShow(TraceItem *item)
    {
        Q_ASSERT(item->getLevel()==1);
        QString tmpframeType="";
        if(item->getDataFrame())
        {
            tmpframeType=item->getDataFrame()->getIdStr();
        }
        else if(item->getDoipDataFrame())
        {
            tmpframeType="Doip";
        }
        else if(item->getSomeipDataFrame())
        {
            tmpframeType=item->getSomeipDataFrame()->isSomeIpSd()?"SOME/IP SD":"SOME/IP";
        }
        return !(hasChnName(item->data(CHNNAME_COL).toString()) ||
                 //hasId(item->data(ID_COL).toString()) || fxr的idString格式不一样，如0x11[0,1]
//                 hasId(Utils::Base::formatHexNum(item->getDataFrame()->getId())) ||
                 hasId(item->data(CHNNAME_COL).toString()+" "+tmpframeType) ||
                 hasType(item->data(FRAMETYPE_COL).toString()) ||
                 hasDir(item->data(DIR_COL).toString()));
    }
    bool isNeedShow(const std::shared_ptr<BusDataFrame> &frame)
    {
        return !(hasChnName(frame->vChnName) ||
//                 hasId(Utils::Base::formatHexNum(frame->getId())) ||
                 hasId(frame->vChnName+" "+frame->getIdStr()) ||
                 hasType(frame->getFrameTypeStr()) ||
                 hasDir(frame->rxMsg->isTx ? "Tx" : "Rx"));
    }
    bool isNeedShow(const std::shared_ptr<DgDoIpData> &frame)
    {
        return !(hasChnName("Ethernet")||hasType("Doip"));
    }
    bool isNeedShow(const std::shared_ptr<SomeIpRawData> &frame)
    {
        return !(hasChnName("Ethernet")||hasType(frame->isSomeIpSd()?"SOME/IP SD":"SOME/IP"));
    }
    QSet<QString> chnNameSet() {return m_chnNameSet;}
    QSet<QString> idSet() {return m_idSet;}
    QSet<QString> frameTypeSet() {return m_frameTypeSet;}
    QSet<QString> dirSet() {return m_dirSet;}
    void printData()
    {
        qDebug()<<"m_chnNameSet:"<<m_chnNameSet;
        qDebug()<<"m_idSet:"<<m_idSet;
        qDebug()<<"m_frameTypeSet:"<<m_frameTypeSet;
        qDebug()<<"m_dirSet:"<<m_dirSet;
    }

private:
    QSet<QString> m_chnNameSet;
    QSet<QString> m_idSet;
    QSet<QString> m_frameTypeSet;
    QSet<QString> m_dirSet;
    QSet<QString> m_ethFrameType;
};

#endif // TRACEFILTERDATA_H

