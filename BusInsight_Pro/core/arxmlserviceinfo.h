#ifndef ARXMLSERVICEINFO_H
#define ARXMLSERVICEINFO_H

#include <QObject>
#include <QList>
#include <QMap>

#include "arxmlfile.h"
#include "databasemanager.h"
#include "someipfordy.h"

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
    void unloadArxmlFile(const QString &name);
    QList<QString> getFileListLoaded();
    bool isFieldHasGetting(uint8_t state);
    bool isFieldHasSetting(uint8_t state);
    bool isFieldHasNotifier(uint8_t state);
    bool isInterfaceProvide(const QString &name);
    QString getVlanIdStrByInstanceNm(const QString &name);
    QList<std::shared_ptr<ProvidedServiceInstaceInfo>> getPsvcByIName(const QString &name);
    QList<QString> getPsvcStrByIName(const QString &name);
    QList<std::shared_ptr<RequiredServiceInstaceInfo>> getRsvcByIName(const QString &name);
    QList<QString> getRsvcStrByIName(const QString &name);
    QList<std::shared_ptr<FieldInfo>> getFieldInfoByIName(const QString &name);
    QList<QString> getFieldInfoStrByIName(const QString &name);
    QList<std::shared_ptr<MethodInfo>> getMethodInfoByIName(const QString &name);
    QList<QString> getMethodInfoStrByIName(const QString &name);
    QList<std::shared_ptr<InterfaceInformation>> getInterfaceInformations();
    QList<QString> getInterfaceInformationsStr();
    QList<std::shared_ptr<InterfaceInformation>> getInterfaceInformationsByFName(const QString &name);
    QList<QString> getInterfaceInformationStrsByFName(const QString &name);
    std::shared_ptr<InterfaceInformation> getInterfaceInformationByIName(const QString &name);
    QString getInterfaceStrByInsName(const QString &name);
    std::shared_ptr<InterfaceInformation> getInterfaceByInsName(const QString &name);
    std::shared_ptr<FieldInfo> getFieldInfoByName(const QString &name);
    std::shared_ptr<MethodInfo> getMethodInfoByName(const QString &name);
    std::shared_ptr<Cpp> getCppTypeByFieldName(const QString &name);
    QList<std::shared_ptr<EventGroup>> getEventGroupByIName(const QString &name);
    QList<QString> getEventGroupStrByIName(const QString &name);

    InstanceType getInstanceType(const QString &name);
    std::shared_ptr<RequiredServiceInstaceInfo> getRequiredInstanceByRIName(const QString &name);
    std::shared_ptr<ProvidedServiceInstaceInfo> getProvidedInstanceByPIName(const QString &name);

public:
    bool dySomeIpInit(ArxmlFile *arxml);

signals:
    void arxmlFileUpdate();


private:
    QMap<QString, ServiceInterface> m_SerivceInterfaceMp;
    QMap<QString, ArxmlFile*> m_ArxmlMp;
    QList<QString> m_FileList;
    QMap<QString, QPair<DataBaseLoadState, ArxmlFile*>> m_FileLdSt;


};


#endif // ARXMLSERVICEINFO_H
