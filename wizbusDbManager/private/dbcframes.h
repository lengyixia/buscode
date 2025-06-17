#ifndef DBCFRAMES_H
#define DBCFRAMES_H

#include "DbcFile.h"
#include "wizbus_message.h"
#include <QString>

struct QCanE2EOption{
    QCanE2EOption(const char* sname,const char* rname,const E2EType& tp,const E2eOption& op):
        e2eSignalName(sname),rollSignalName(rname),e2eType(tp),e2eOption(op){

    }
    QCanE2EOption()= default;
    QString e2eSignalName;
    QString rollSignalName;
    E2EType e2eType;
    E2eOption e2eOption;
};

class DbcFrames
{
public:
    DbcFrames(const QString& chnName);
    ~DbcFrames();
    bool loadDbc(const char* dbcPath);
    std::function<void (int,wizbus::MessageID &, std::string &)> getCalcIdFunc();

    Vector::DBC::DbcFile *getDbc()const;
    void setDbc(Vector::DBC::DbcFile * file);

    int calSignalRawValue(const QString& frameName, const QString& sigName,
                          const uint8_t *data,const uint16_t len,wb_uint64_t& ret);
    int calSignalPhyValue(const QString& frameName, const QString& sigName,
                          const uint8_t *data,const uint16_t len,double& ret);

    int getSignalRawValue(const QString& frameName, const QString& sigName,
                          wb_uint64_t &ret);
    int getSignalPhyValue(const QString& frameName, const QString& sigName,
                          double& ret);

    int generateData(const QString& frameName,uint32_t& id,std::vector<uint8_t>&);
    int setSigRawValue(const QString& frameName, const QString& sigName, wb_uint64_t value);
    int setSigPhyValue(const QString& frameName, const QString& sigName, double value);
    int setSigPhyValueToFrameRaw(const QString& frameName, const QString& sigName, double value,uint8_t *data,const uint16_t len);
    int setSigRawValueToFrameRaw(const QString& frameName, const QString& sigName, wb_uint64_t value,uint8_t *data,const uint16_t len);

    int setFrameE2eOption(const QString&,const CanE2EOption*);
    int calcFrameE2eData(const QString&, int rollCount, uint8_t *data, int dataLen);
private:
    QString m_chnName;
    Vector::DBC::DbcFile * pDbcFile=nullptr;
    bool isUserDbc=false;

    void CalcCanMsgById(int,const wizbus::MessageID &, std::string & msgName);
    QMap<QString/*frameName*/,QCanE2EOption> FrameE2eOption;
};

#endif // DBCFRAMES_H
