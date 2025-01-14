#ifndef DBCFRAMES_H
#define DBCFRAMES_H

#include "DbcFile.h"
#include "wizbus_message.h"
class DbcFrames
{
public:
    DbcFrames(const QString& chnName);
    ~DbcFrames();
    bool loadDbc(const char* dbcPath);
    std::function<void (int,wizbus::MessageID &, std::string &)> getCalcIdFunc();
    // QMap<int/*消息Id*/, Vector::DBC::Message> DbcFramesInfoMap;
    // QMap<QString/*Name*/,int> dbcMsges;
    // QMap<QString/*节点名*/,QString/*消息名*/> NodeMsgMap; //节点中信号列表
    Vector::DBC::DbcFile *getDbc()const;
    void setDbc(Vector::DBC::DbcFile * file);

    int calSignalRawValue(const QString frameName, const QString sigName, const uint8_t *data,const uint16_t len,uint64_t& ret);
    int calSignalPhyValue(const QString frameName, const QString sigName, const uint8_t *data,const uint16_t len,double& ret);

    int getSignalRawValue(const QString frameName, const QString sigName,uint64_t& ret);
    int getSignalPhyValue(const QString frameName, const QString sigName,double& ret);

    int generateData(const QString& frameName,uint32_t& id,std::vector<uint8_t>&);
    int setSigRawValue(const QString frameName, const QString sigName, uint64_t value);
    int setSigPhyValue(const QString frameName, const QString sigName, double value);
private:
    QString m_chnName;
    Vector::DBC::DbcFile * pDbcFile=nullptr;
    bool isUserDbc=false;

    void CalcCanMsgById(int,const wizbus::MessageID &, std::string & msgName);
};

#endif // DBCFRAMES_H
