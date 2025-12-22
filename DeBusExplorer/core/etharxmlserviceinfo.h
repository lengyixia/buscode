#ifndef ETHARXMLSERVICEINFO_H
#define ETHARXMLSERVICEINFO_H

#include <QObject>
#include <QList>
#include <QMap>

#include "ethernetarxmlfile.h"
#include "databasemanager.h"
#include "Debus_SomeIpDefine.h"

enum InstanceType
{
    PROVIDED_INSTANCE,
    REQUIRED_INSTANCE,
    UNKNOW_INSTANCE
};

using loadResultNotice=std::function<void(int)>;

class ArxmlServiceInfo : public QObject
{
    Q_OBJECT
public:
    explicit ArxmlServiceInfo(QObject *parent = nullptr);
    void loadArxmlFile(const QString &name, loadResultNotice noticeFunction, bool isSync);
    void loadArxmlFiles(const QStringList &fileNames);
    void unloadArxmlFile(const QString &name);
    void uoloadAllArxmlFile();
    QList<QString> getFileListLoaded();
    static bool isFieldHasGetting(uint8_t state);
    static bool isFieldHasSetting(uint8_t state);
    static bool isFieldHasNotifier(uint8_t state);
    bool isInterfaceProvide(const QString &name);
    QString getVlanIdStrByInstanceNm(const QString &fileNm, const QString &name);
    QList<std::shared_ptr<ProvidedServiceInstaceInfo>> getPsvcByIName(const QString &fileNm, const QString &name);
    QList<QString> getPsvcStrByIName(const QString &fileNm, const QString &name);
    QList<std::shared_ptr<RequiredServiceInstaceInfo>> getRsvcByIName(const QString &fileNm, const QString &name);
    QList<QString> getRsvcStrByIName(const QString &fileNm, const QString &name);
    QList<std::shared_ptr<FieldInfo>> getFieldInfoByIName(const QString &fileNm, const QString &name);
    QList<QString> getFieldInfoStrByIName(const QString &fileNm, const QString &name);
    QList<std::shared_ptr<MethodInfo>> getMethodInfoByIName(const QString &fileNm, const QString &name);
    QList<QString> getMethodInfoStrByIName(const QString &fileNm, const QString &name);
    QList<std::shared_ptr<InterfaceInformation>> getInterfaceInformations();
    QList<QString> getInterfaceInformationsStr();
    QList<std::shared_ptr<InterfaceInformation>> getInterfaceInformationsByFName(const QString &name);
    QList<QString> getInterfaceInformationStrsByFName(const QString &name);
    std::shared_ptr<InterfaceInformation> getInterfaceInformationByIName(const QString &fileNm, const QString &name);
    QString getInterfaceStrByInsName(const QString &fileNm, const QString &name);
    std::shared_ptr<InterfaceInformation> getInterfaceByInsName(const QString &fileNm, const QString &name);
    std::shared_ptr<FieldInfo> getFieldInfoByName(const QString &fileNm, const QString &name);
    std::shared_ptr<MethodInfo> getMethodInfoByName(const QString &fileNm, const QString &name);
    std::shared_ptr<Cpp> getCppTypeByFieldName(const QString &fileNm, const QString &name);
    QList<std::shared_ptr<EventGroup>> getEventGroupByIName(const QString &fileNm, const QString &name);
    QList<QString> getEventGroupStrByIName(const QString &fileNm, const QString &name);

    InstanceType getInstanceType(const QString &fileNm, const QString &name);
    std::shared_ptr<RequiredServiceInstaceInfo> getRequiredInstanceByRIName(const QString &fileNm, const QString &name);
    std::shared_ptr<ProvidedServiceInstaceInfo> getProvidedInstanceByPIName(const QString &fileNm, const QString &name);
    EthArxmlFile* getArxmlFileByFName(const QString &fileNm);

    QString getServiceNameByServiceId(quint16 serviceId);
    QString getMethodNameByMethodId(quint16 serviceId,quint16 methodId);
    QString getFieldNameByNotifierId(quint16 serviceId,quint16 methodId);
    QString getFieldNameByGettingSettingId(quint16 serviceId,quint16 methodId);
    std::shared_ptr<Cpp> getCppStructByPath(const QString &fileName,const QString &path);
    QStringList getFieldListByEventGroupId(quint16 sericeId,quint16 eventGroupId);
    QString getinstanceNameByinstanceId(quint16 serviceId,quint16 instanceId);
    QString getFileNameByInstanceName(const QString &instanceName);
    void setServiceValueVectorSize(const QString &filename, const QString &itempath);

signals:
    void arxmlFileUpdate();


private:
    QMap<QString, EthArxmlFile*> m_ArxmlMp;
    QList<QString> m_FileList;
    QMap<QString, QPair<DataBaseLoadState, EthArxmlFile*>> m_FileLdSt;
    EthArxmlFile* arxml=nullptr;

};


#endif // ETHARXMLSERVICEINFO_H
