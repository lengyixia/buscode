#ifndef DBCFRAMES_H
#define DBCFRAMES_H

#include "DbcFile.h"
#include "Debus_Types.h"
#include <QString>
#include <QSharedPointer>
#include "autosarArxmlHandle.h"

using namespace DeBusDevice;
typedef Vector::DBC::Signal DyDbcSignal;

class QCanE2EOption{
public:
    QCanE2EOption(const char* sname,
                  const char* sigkey,
                  const char* sigPos,
                  const E2EType& tp,
                  const E2eOption& op,
                  Vector::DBC::Message* msg,
                  int& ret);
    QCanE2EOption()= default;
    QList<DyDbcSignal*> calSigsList;
    DyDbcSignal* rollCounterSig;
    DyDbcSignal* checkSumSignal;
    E2EType e2eType;
    E2eOption e2eOption;
    int msgSize;
private:

};

typedef QSharedPointer<QCanE2EOption> PQCanE2EOption;

class DbcFrames
{
public:
    DbcFrames(const QString& chnName);
    ~DbcFrames();
    bool loadDbc(const char* dbcPath);
    std::function<void (int,DeBusDevice::MessageID &, std::string &)> getCalcIdFunc();

    Vector::DBC::DbcFile *getDbc()const;
    void setDbc(Vector::DBC::DbcFile * file);

    int calSignalRawValue(const QString& frameName, const QString& sigName,
                          const uint8_t *data,const uint16_t len,c_uint64_t& ret);
    int calSignalPhyValue(const QString& frameName, const QString& sigName,
                          const uint8_t *data,const uint16_t len,double& ret);

    int getSignalRawValue(const QString& frameName, const QString& sigName,
                          c_uint64_t &ret);
    int getSignalPhyValue(const QString& frameName, const QString& sigName,
                          double& ret);

    int generateData(const QString& frameName,uint32_t& id,std::vector<uint8_t>&);
    int setSigRawValue(const QString& frameName, const QString& sigName, c_uint64_t value);
    int setSigPhyValue(const QString& frameName, const QString& sigName, double value);
    int setSigPhyValueToFrameRaw(const QString& frameName, const QString& sigName, double value,uint8_t *data,const uint16_t len);
    int setSigRawValueToFrameRaw(const QString& frameName, const QString& sigName,
                                 c_uint64_t value,uint8_t *data,const uint16_t len);

    int setFrameE2eOption(const QString&,const CanE2EOption*);
    int calcFrameE2eData(const QString&, int rollCount, uint8_t *data, int dataLen);
private:
    QString m_chnName;
    Vector::DBC::DbcFile * pDbcFile=nullptr;
    AutosarArxmlHandle* autosarArxmlFile=nullptr;
    bool isUserDbc=false;

    void CalcCanMsgById(int, const MessageID &, std::string & msgName);
    QMap<QString/*frameName*/,PQCanE2EOption> FrameE2eOption;
};

#endif // DBCFRAMES_H
