#include "etharxmlserviceinfo.h"
#include <QDir>
#include <QFuture>
#include <QFutureWatcher>
#include <QtConcurrent>
#include "appsingleton.h"
#include "arxmlfiledialog.h"
#include "SDeviceSomeip.h"
#include "etharxmlparser.h"
#include "panelsiganaldisplaydialog.h"
#include "databasepage.h"

int arxmlFileInit(HANDLE* h, std::string name)
{
    int ret =  creatArxmlParser(h, name.c_str());
    return ret;
}

ArxmlServiceInfo::ArxmlServiceInfo(QObject *parent) : QObject(parent)
{
}

QString getLastDirectoryName(const QString& path)
{
    QDir dir(path);
    return dir.dirName();
}

void ArxmlServiceInfo::loadArxmlFile(const QString &name, loadResultNotice noticeFunction, bool isSync)
{
    if(m_ArxmlMp.contains(name))
    {
        noticeFunction(2);
        return;
    }

    if(isSync)
    {
        EthArxmlFile* arxml=nullptr;
        if(!creatArxmlParser((void**)&arxml, name.toUtf8().data()))
        {
            noticeFunction(1);
            m_FileLdSt[name] = qMakePair(Loaded, arxml);
            m_FileList.append(name);
            m_ArxmlMp.insert(name, arxml);
            QStringList xmlFileList=m_FileList;
            DatabasePage::setArxmlFileList(xmlFileList);
            emit arxmlFileUpdate();
        }
        else
        {
            noticeFunction(0);
        }
    }
    else
    {
        std::string fileName = name.toStdString();
        m_FileLdSt[name] = qMakePair(IsLoding, arxml);
        void** h=new HANDLE;
        auto func=std::bind(arxmlFileInit, h, fileName);
        QFuture<int> result=QtConcurrent::run(func);
        QFutureWatcher<int>* watch(new QFutureWatcher<int>());
        connect(watch,&QFutureWatcher<int>::finished,this,[=](){
            if(!result.result())
            {
                noticeFunction(1);
                m_FileLdSt[name] = qMakePair(Loaded, *(EthArxmlFile**)h);
                m_FileList.append(name);
                m_ArxmlMp.insert(name, *(EthArxmlFile**)h);
                QStringList xmlFileList=m_FileList;
                DatabasePage::setArxmlFileList(xmlFileList);
                emit arxmlFileUpdate();
            }
            else
            {
                noticeFunction(0);
            }
            delete h;
            watch->deleteLater();
        });
        watch->setFuture(result);
    }
}

void ArxmlServiceInfo::loadArxmlFiles(const QStringList &fileNames)
{
    for(auto &filePath : fileNames)
    {
        loadArxmlFile(filePath, [](int result){},true);
    }
}

void ArxmlServiceInfo::unloadArxmlFile(const QString &name)
{
    m_ArxmlMp.remove(name);
    m_FileList.removeAll(name);
    m_FileLdSt.remove(name);
    QStringList xmlFileList=m_FileList;
    DatabasePage::setArxmlFileList(xmlFileList);
    emit arxmlFileUpdate();
}

void ArxmlServiceInfo::uoloadAllArxmlFile()
{
    destroyAllParser();
    m_ArxmlMp.clear();
    m_FileLdSt.clear();
    m_FileList.clear();
    arxml=nullptr;
}

QList<QString> ArxmlServiceInfo::getFileListLoaded()
{
    return m_FileList;
}

bool ArxmlServiceInfo::isFieldHasGetting(uint8_t state)
{
    return state & 0x04;
}

bool ArxmlServiceInfo::isFieldHasSetting(uint8_t state)
{
    return state & 0x02;
}

bool ArxmlServiceInfo::isFieldHasNotifier(uint8_t state)
{
    return state & 0x01;
}

QString ArxmlServiceInfo::getVlanIdStrByInstanceNm(const QString &fileNm, const QString &name)
{
    if(!m_ArxmlMp.contains(fileNm)) return QString();
    std::shared_ptr<RequiredServiceInstaceInfo> requiredServiceInstace;
    int ret = m_ArxmlMp[fileNm]->getRequiredInstanceByRequiredInstance(name.toLatin1().data(), requiredServiceInstace);
    if(ret == 0) return requiredServiceInstace->unicastEndpoint->vlanName.data();
    std::shared_ptr<ProvidedServiceInstaceInfo> provideServiceInstace;
    ret = m_ArxmlMp[fileNm]->getProvidedInstanceByProvidedInstance(name.toLatin1().data(), provideServiceInstace);
    if(ret == 0) return provideServiceInstace->unicastEndpoint->vlanName.data();
    return QString();
}

QList<std::shared_ptr<ProvidedServiceInstaceInfo>> ArxmlServiceInfo::getPsvcByIName(const QString &fileNm, const QString &name)
{
    QList<std::shared_ptr<ProvidedServiceInstaceInfo>> psvList;
    if(!m_ArxmlMp.contains(fileNm)) return psvList;
    std::shared_ptr<InterfaceInformation> interfaceInfo;
    auto ret = m_ArxmlMp[fileNm]->getServiceInterfaceInformation(name.toLatin1().data(), interfaceInfo);
    if(ret != 0) return psvList;
    std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>> psvcVec = *interfaceInfo->providedServiceInstaceInfo;
    for(auto& psv : psvcVec)
    {
        psvList.append(psv);
    }
    return psvList;

}

QList<QString> ArxmlServiceInfo::getPsvcStrByIName(const QString &fileNm, const QString &name)
{
    QList<QString> psvNmList;
    if(!m_ArxmlMp.contains(fileNm)) return psvNmList;
    std::shared_ptr<InterfaceInformation> interfaceInfo;
    auto ret = m_ArxmlMp[fileNm]->getServiceInterfaceInformation(name.toLatin1().data(), interfaceInfo);
    if(ret != 0) return psvNmList;
    std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>> psvcVec = *interfaceInfo->providedServiceInstaceInfo;
    for(auto& psv : psvcVec)
    {
        psvNmList.append(psv->shortName.data());
    }
    return psvNmList;

}

QList<std::shared_ptr<RequiredServiceInstaceInfo> > ArxmlServiceInfo::getRsvcByIName(const QString &fileNm, const QString &name)
{
    QList<std::shared_ptr<RequiredServiceInstaceInfo>> rsvList;
    if(!m_ArxmlMp.contains(fileNm)) return rsvList;
    std::shared_ptr<InterfaceInformation> interfaceInfo;
    auto ret = m_ArxmlMp[fileNm]->getServiceInterfaceInformation(name.toLatin1().data(), interfaceInfo);
    if(ret != 0) return rsvList;
    std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> rsvcVec = *interfaceInfo->requiredServiceInstaceInfo;
    for(auto& rsv : rsvcVec)
    {
        rsvList.append(rsv);
    }
    return rsvList;
}

QList<QString> ArxmlServiceInfo::getRsvcStrByIName(const QString &fileNm, const QString &name)
{
    QList<QString> rsvNmList;
    if(!m_ArxmlMp.contains(fileNm)) return rsvNmList;
    std::shared_ptr<InterfaceInformation> interfaceInfo;
    auto ret = m_ArxmlMp[fileNm]->getServiceInterfaceInformation(name.toLatin1().data(), interfaceInfo);
    if(ret != 0) return rsvNmList;
    std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> rsvcVec = *interfaceInfo->requiredServiceInstaceInfo;
    for(auto& rsv : rsvcVec)
    {
        rsvNmList.append(rsv->shortName.data());
    }
    return rsvNmList;
}

QList<std::shared_ptr<FieldInfo>> ArxmlServiceInfo::getFieldInfoByIName(const QString &fileNm, const QString &name)
{
    QList<std::shared_ptr<FieldInfo>> fieldList;
    if(!m_ArxmlMp.contains(fileNm)) return fieldList;
    std::vector<std::shared_ptr<FieldInfo>> interfaceFiled;
    int ret = m_ArxmlMp[fileNm]->getServiceInterfaceFiled(name.toLatin1().data(), interfaceFiled);
    if(ret != 0) return fieldList;
    for(auto& field : interfaceFiled)
    {
        if(!fieldList.contains(field))
        {
            fieldList.append(field);
        }
    }
    return fieldList;
}

QList<QString> ArxmlServiceInfo::getFieldInfoStrByIName(const QString &fileNm, const QString &name)
{
    QList<QString> fieldList;
    if(!m_ArxmlMp.contains(fileNm)) return fieldList;
    std::vector<std::shared_ptr<FieldInfo>> interfaceFiled;
    int ret = m_ArxmlMp[fileNm]->getServiceInterfaceFiled(name.toLatin1().data(), interfaceFiled);
    if(ret != 0) return fieldList;
    for(auto& field : interfaceFiled)
    {
        if(!fieldList.contains(field->shortName.data()))
        {
            fieldList.append(field->shortName.data());
        }
    }
    return fieldList;
}

QList<std::shared_ptr<MethodInfo> > ArxmlServiceInfo::getMethodInfoByIName(const QString &fileNm, const QString &name)
{
    QList<std::shared_ptr<MethodInfo>> methodList;
    if(!m_ArxmlMp.contains(fileNm)) return methodList;
    std::vector<std::shared_ptr<MethodInfo>> interfaceMethod;
    int ret = m_ArxmlMp[fileNm]->getServiceInterfaceMethod(name.toLatin1().data(), interfaceMethod);
    if(ret != 0) return methodList;
    for(auto& itfm : interfaceMethod)
    {
        methodList.append(itfm);
    }
    return methodList;
}

QList<QString> ArxmlServiceInfo::getMethodInfoStrByIName(const QString &fileNm, const QString &name)
{
    QList<QString> methodList;
    if(!m_ArxmlMp.contains(fileNm)) return methodList;
    std::vector<std::shared_ptr<MethodInfo>> interfaceMethod;
    int ret = m_ArxmlMp[fileNm]->getServiceInterfaceMethod(name.toLatin1().data(), interfaceMethod);
    if(ret != 0) return methodList;
    for(auto& itfm : interfaceMethod)
    {
        methodList.append(itfm.get()->shortName.data());
    }
    return methodList;
}

QList<std::shared_ptr<InterfaceInformation> > ArxmlServiceInfo::getInterfaceInformations()
{
    QList<std::shared_ptr<InterfaceInformation>> inifList;
    for(auto& fl : m_FileList)
    {
        std::vector<std::string> serviceInterfaceNames;
        int ret = m_ArxmlMp[fl]->getAllServiceInterfaceNames(serviceInterfaceNames);
        if(ret == 1) continue;
        for(auto serviceInterfaceName : serviceInterfaceNames)
        {
            std::shared_ptr<InterfaceInformation> interfaceInfo;
            int res = m_ArxmlMp[fl]->getServiceInterfaceInformation(serviceInterfaceName.data(), interfaceInfo);
            if(res == 0) inifList.append(interfaceInfo);
        }
    }
    return inifList;
}

QList<QString> ArxmlServiceInfo::getInterfaceInformationsStr()
{
    QList<QString> inifList;
    for(auto& fl : m_FileList)
    {
        std::vector<std::string> serviceInterfaceNames;
        int ret = m_ArxmlMp[fl]->getAllServiceInterfaceNames(serviceInterfaceNames);
        if(ret == 1) continue;
        for(auto serviceInterfaceName : serviceInterfaceNames)
        {
            if(inifList.contains(serviceInterfaceName.data())) continue;
            inifList.append(serviceInterfaceName.data());
        }
    }
    return inifList;
}

QList<std::shared_ptr<InterfaceInformation>> ArxmlServiceInfo::getInterfaceInformationsByFName(const QString &name)
{
    QList<std::shared_ptr<InterfaceInformation>> retList;
    if(!m_ArxmlMp.contains(name)) return retList;
    std::vector<std::string> serviceInterfaceNames;
    int ret = m_ArxmlMp[name]->getAllServiceInterfaceNames(serviceInterfaceNames);
    if(ret != 0) return retList;
    for(auto serviceInterfaceName : serviceInterfaceNames)
    {
        std::shared_ptr<InterfaceInformation> interfaceInfo;
        int res = m_ArxmlMp[name]->getServiceInterfaceInformation(serviceInterfaceName.data(), interfaceInfo);
        if(res != 0) continue;
        if(retList.contains(interfaceInfo)) continue;
        retList.append(interfaceInfo);
    }
    return retList;
}

QList<QString> ArxmlServiceInfo::getInterfaceInformationStrsByFName(const QString &name)
{
    QList<QString> retList;
    if(!m_ArxmlMp.contains(name)) return retList;
    std::vector<std::string> serviceInterfaceNames;
    int ret = m_ArxmlMp[name]->getAllServiceInterfaceNames(serviceInterfaceNames);
    if(ret != 0) return retList;
    for(auto serviceInterfaceName : serviceInterfaceNames)
    {
        retList.append(serviceInterfaceName.data());
    }
    return retList;
}

std::shared_ptr<InterfaceInformation> ArxmlServiceInfo::getInterfaceInformationByIName(const QString &fileNm, const QString &name)
{
    std::shared_ptr<InterfaceInformation> interfaceInformation(nullptr);
    if(!m_ArxmlMp.contains(fileNm)) return interfaceInformation;
    std::shared_ptr<InterfaceInformation> inifPtr;
    int ret = m_ArxmlMp[fileNm]->getServiceInterfaceInformation(name.toLatin1().data(), inifPtr);
    if(ret == 0) return inifPtr;
    return std::shared_ptr<InterfaceInformation>(nullptr);
}

QString ArxmlServiceInfo::getInterfaceStrByInsName(const QString &fileNm, const QString &name)
{
    QString inifName;
    if(!m_ArxmlMp.contains(fileNm)) return inifName;
    std::shared_ptr<InterfaceInformation> interfaceInfo;
    int ret = m_ArxmlMp[fileNm]->getServiceInterfacebyServiceIntanceName(name.toLatin1().data(), interfaceInfo);
    if(ret == 0) inifName = interfaceInfo->shortName.data();
    return inifName;
}

std::shared_ptr<InterfaceInformation> ArxmlServiceInfo::getInterfaceByInsName(const QString &fileNm, const QString &name)
{
    std::shared_ptr<InterfaceInformation> interfaceInformation(nullptr);
    if(!m_ArxmlMp.contains(fileNm)) return interfaceInformation;
    std::shared_ptr<InterfaceInformation> interfaceInfo;
    int ret = m_ArxmlMp[fileNm]->getServiceInterfacebyServiceIntanceName(name.toLatin1().data(), interfaceInfo);
    if(ret == 0) return interfaceInfo;
    return std::shared_ptr<InterfaceInformation>(nullptr);
}

std::shared_ptr<FieldInfo> ArxmlServiceInfo::getFieldInfoByName(const QString &fileNm, const QString &name)
{
    std::shared_ptr<FieldInfo> fieldInfo(nullptr);
    if(!m_ArxmlMp.contains(fileNm)) return fieldInfo;
    int ret = m_ArxmlMp[fileNm]->getFieldInfoByName(name.toLatin1().data(), fieldInfo);
    if(ret == 0) return fieldInfo;
    return std::shared_ptr<FieldInfo>(nullptr);
}

std::shared_ptr<MethodInfo> ArxmlServiceInfo::getMethodInfoByName(const QString &fileNm, const QString &name)
{
    std::shared_ptr<MethodInfo> methodInfo(nullptr);
    if(!m_ArxmlMp.contains(fileNm)) return methodInfo;
    int ret = m_ArxmlMp[fileNm]->getMethodInfoByName(name.toLatin1().data(), methodInfo);
    if(ret == 0) return methodInfo;
    return std::shared_ptr<MethodInfo>(nullptr);
}

std::shared_ptr<Cpp> ArxmlServiceInfo::getCppTypeByFieldName(const QString &fileNm, const QString &name)
{
    std::shared_ptr<Cpp> cpp(nullptr);
    if(!m_ArxmlMp.contains(fileNm)) return cpp;
    int ret = m_ArxmlMp[fileNm]->getCppStruct(name.toLatin1().data(), cpp);
    if(ret == 0) return cpp;
    return std::shared_ptr<Cpp>(nullptr);
}

QList<std::shared_ptr<EventGroup>> ArxmlServiceInfo::getEventGroupByIName(const QString &fileNm, const QString &name)
{
    QList<std::shared_ptr<EventGroup>> eventGroups;
    if(!m_ArxmlMp.contains(fileNm)) return eventGroups;
    std::vector< std::shared_ptr<EventGroup>> eventGroup;
    int ret = m_ArxmlMp[fileNm]->getServiceInterfaceEventGroup(name.toLatin1().data(), eventGroup);
    if(ret != 0) return eventGroups;
    for(auto& eg : eventGroup)
    {
        eventGroups.append(eg);
    }
    return eventGroups;
}

QList<QString> ArxmlServiceInfo::getEventGroupStrByIName(const QString &fileNm, const QString &name)
{
    QList<QString> eventGroups;
    if(!m_ArxmlMp.contains(fileNm)) return eventGroups;
    std::vector< std::shared_ptr<EventGroup>> eventGroup;
    int ret = m_ArxmlMp[fileNm]->getServiceInterfaceEventGroup(name.toLatin1().data(), eventGroup);
    if(ret != 0) return eventGroups;
    for(auto eg : eventGroup)
    {
        eventGroups.append(eg->shortName.data());
    }
    return eventGroups;
}

InstanceType ArxmlServiceInfo::getInstanceType(const QString &fileNm, const QString &name)
{
    if(!m_ArxmlMp.contains(fileNm)) return UNKNOW_INSTANCE;
    bool isRequired = false;
    int ret = m_ArxmlMp[fileNm]->getServiceInstanceType(name.toLatin1().data(), isRequired);
    if(ret != 0) return UNKNOW_INSTANCE;;
    return isRequired ? REQUIRED_INSTANCE : PROVIDED_INSTANCE;
    return UNKNOW_INSTANCE;
}

std::shared_ptr<RequiredServiceInstaceInfo> ArxmlServiceInfo::getRequiredInstanceByRIName(const QString &fileNm, const QString &name)
{
    std::shared_ptr<RequiredServiceInstaceInfo> requiredServiceInstaceInfo(nullptr);
    if(!m_ArxmlMp.contains(fileNm)) return requiredServiceInstaceInfo;
    int ret = m_ArxmlMp[fileNm]->getRequiredInstanceByRequiredInstance(name.toUtf8().constData(), requiredServiceInstaceInfo);
    if(ret == 0) return requiredServiceInstaceInfo;
    return std::shared_ptr<RequiredServiceInstaceInfo>(nullptr);
}

std::shared_ptr<ProvidedServiceInstaceInfo> ArxmlServiceInfo::getProvidedInstanceByPIName(const QString &fileNm, const QString &name)
{
    std::shared_ptr<ProvidedServiceInstaceInfo> providedServiceInstaceInfo(nullptr);
    if(!m_ArxmlMp.contains(fileNm)) return providedServiceInstaceInfo;
    int ret = m_ArxmlMp[fileNm]->getProvidedInstanceByProvidedInstance(name.toUtf8().constData(), providedServiceInstaceInfo);
    if(ret == 0) return providedServiceInstaceInfo;
    return std::shared_ptr<ProvidedServiceInstaceInfo>(nullptr);
}

EthArxmlFile *ArxmlServiceInfo::getArxmlFileByFName(const QString &fileNm)
{
    if(!m_ArxmlMp.contains(fileNm)) return nullptr;
    return m_ArxmlMp[fileNm];
}

QString ArxmlServiceInfo::getServiceNameByServiceId(quint16 serviceId)
{
    for(auto it=m_ArxmlMp.begin();it!=m_ArxmlMp.end();it++)
    {
        QString arxmlFile=it.key();
        auto serviceList=getInterfaceInformationsByFName(arxmlFile);
        for(auto &service:serviceList)
        {
            if(service->serviceInterfaceId==serviceId)
                return QString(service->shortName.data());
        }
    }
    return "";
}

QString ArxmlServiceInfo::getMethodNameByMethodId(quint16 serviceId, quint16 methodId)
{
    for(auto it=m_ArxmlMp.begin();it!=m_ArxmlMp.end();it++)
    {
        QString arxmlFile=it.key();
        auto serviceList=getInterfaceInformationsByFName(arxmlFile);
        for(auto &service:serviceList)
        {
            if(service->serviceInterfaceId==serviceId)
            {
                auto methods=service->method;
                for(auto &method:*methods)
                {
                    if(method->methodId==methodId)
                    {
                        return method->shortName.data();
                    }
                }
            }
        }
    }
    return "";
}

QString ArxmlServiceInfo::getFieldNameByNotifierId(quint16 serviceId, quint16 methodId)
{
    for(auto it=m_ArxmlMp.begin();it!=m_ArxmlMp.end();it++)
    {
        QString arxmlFile=it.key();
        auto serviceList=getInterfaceInformationsByFName(arxmlFile);
        for(auto &service:serviceList)
        {
            if(service->serviceInterfaceId==serviceId)
            {
                auto fields=service->field;
                for(auto &field:*fields)
                {
                    auto status=field->hasGetSetNotifier;
                    if(isFieldHasNotifier(status)&&field->notifier->eventId==methodId)
                    {
                        return QString(field->shortName.data())+"-Notifier";
                    }
                }
            }
        }
    }
    return "";
}

QString ArxmlServiceInfo::getFieldNameByGettingSettingId(quint16 serviceId, quint16 methodId)
{
    for(auto it=m_ArxmlMp.begin();it!=m_ArxmlMp.end();it++)
    {
        QString arxmlFile=it.key();
        auto serviceList=getInterfaceInformationsByFName(arxmlFile);
        for(auto &service:serviceList)
        {
            if(service->serviceInterfaceId==serviceId)
            {
                auto fields=service->field;
                for(auto &field:*fields)
                {
                    auto status=field->hasGetSetNotifier;
                    if(isFieldHasSetting(status)&&field->setting->methodId==methodId)
                    {
                        return QString(field->shortName.data())+"-Setting";
                    }
                    if(isFieldHasGetting(status)&&field->getting->methodId==methodId)
                    {
                        return QString(field->shortName.data())+"-Getting";
                    }
                }
            }
        }
    }
    return "";
}

std::shared_ptr<Cpp> ArxmlServiceInfo::getCppStructByPath(const QString &fileName, const QString &path)
{
    if(!m_ArxmlMp.contains(fileName))
        return nullptr;
    std::shared_ptr<Cpp> retCpp=nullptr;
    auto ret=m_ArxmlMp[fileName]->getCppStructByPathName(path.toUtf8().data(),retCpp);
    if(ret)
        return nullptr;
    return retCpp;
}

QStringList ArxmlServiceInfo::getFieldListByEventGroupId(quint16 sericeId, quint16 eventGroupId)
{
    QStringList result;
    for(auto &arxmlFile:m_ArxmlMp.keys())
    {
        auto serviceList=getInterfaceInformationsByFName(arxmlFile);
        QList<quint16> eventIdList;
        for(auto &service:serviceList)
        {
            if(service->serviceInterfaceId!=sericeId)
                continue;
            auto eventGroups=service->eventGroup;
            for(auto &eventGroup:*eventGroups)
            {
                if(eventGroup->eventGroupId!=eventGroupId)
                    continue;
                for(auto &notifier:*eventGroup->notifier)
                {
                    eventIdList.push_back(notifier->eventId);
                }
            }
            auto fields=service->field;
            for(auto &field:*fields)
            {
                auto methodFlag=field->hasGetSetNotifier;
                if(!AppSingleton<ArxmlServiceInfo>::instance().isFieldHasNotifier(methodFlag))
                    continue;
                if(eventIdList.contains(field->notifier->eventId))
                    result.push_back(field->shortName.data());
            }
        }
    }
    return result;
}

QString ArxmlServiceInfo::getinstanceNameByinstanceId(quint16 serviceId, quint16 instanceId)
{
    QString result;
    for(auto &arxmlFile:m_ArxmlMp.keys())
    {
        auto serviceList=getInterfaceInformationsByFName(arxmlFile);
        for(auto &service:serviceList)
        {
            if(service->serviceInterfaceId!=serviceId)
                continue;
            auto provideInstances=getPsvcByIName(arxmlFile,service->shortName.data());
            for(auto &provideInstance:provideInstances)
            {
                if(provideInstance->serviceInstanceId!=instanceId)
                    continue;
                result=provideInstance->shortName.data();
            }
            auto requiredInstances=getRsvcByIName(arxmlFile,service->shortName.data());
            for(auto &requiredInstance:requiredInstances)
            {
                if(requiredInstance->requiredServiceInstanceId!=instanceId)
                    continue;
                result=requiredInstance->shortName.data();
            }
        }
    }
    return result;
}

QString ArxmlServiceInfo::getFileNameByInstanceName(const QString &instanceName)
{
    QString result;
    for(auto &arxmlFile:m_ArxmlMp.keys())
    {
        auto serviceList=getInterfaceInformationsByFName(arxmlFile);
        for(auto &service:serviceList)
        {
            auto provideInstances=getPsvcByIName(arxmlFile,service->shortName.data());
            for(auto &provideInstance:provideInstances)
            {
                if(provideInstance->shortName.data()!=instanceName)
                    continue;
                return arxmlFile;
            }
            auto requiredInstances=getRsvcByIName(arxmlFile,service->shortName.data());
            for(auto &requiredInstance:requiredInstances)
            {
                if(requiredInstance->shortName.data()!=instanceName)
                    continue;
                return arxmlFile;
            }
        }
    }
    return result;
}

void ArxmlServiceInfo::setServiceValueVectorSize(const QString &filename, const QString &itempath)
{
    if (!m_ArxmlMp.contains(filename))
        return;
    if (!itempath.contains('[') || !itempath.contains(']'))
        return;
    QString dealingvecpath; // 记录当前要设置数组的路径
    QString dealingpath{itempath};
    int startindex{0};
    while (dealingpath.indexOf('[', startindex) != -1)
    {
        int lindex{dealingpath.indexOf('[', startindex)};
        int rindex{dealingpath.indexOf(']', startindex)};
        if (lindex == -1 || rindex == -1)
            break;
        QString numbersrt{itempath.mid(lindex + 1, rindex - lindex - 1)};
        uint vecsize{numbersrt.toUInt()};
        dealingvecpath = itempath.mid(0, lindex);
        ::setServiceValueVectorSize(m_ArxmlMp[filename], dealingvecpath.toUtf8().data(), vecsize);
        startindex = rindex + 1;
    }
}

