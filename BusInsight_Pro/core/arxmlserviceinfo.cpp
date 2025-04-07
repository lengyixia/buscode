#include "arxmlserviceinfo.h"
#include <QDir>
#include <QFuture>
#include <QFutureWatcher>
#include <QtConcurrent>
#include "appsingleton.h"
#include "arxmlfiledialog.h"

ArxmlServiceInfo::ArxmlServiceInfo(QObject *parent) : QObject(parent)
{
    auto &arxmlDialog = AppSingleton<ArxmlFileDialog>::instance();
    connect(this, &ArxmlServiceInfo::arxmlFileUpdate, &arxmlDialog, &ArxmlFileDialog::updateDialog);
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
    }
    ArxmlFile *arxml = new ArxmlFile(name.toUtf8().data());
    if(isSync)
    {
        if(!arxml->init())
        {
            noticeFunction(1);
            m_FileLdSt[name] = qMakePair(Loaded, arxml);
            m_FileList.append(name);
            m_ArxmlMp.insert(name, arxml);
            emit arxmlFileUpdate();
        }
        else
        {
            delete arxml;
            noticeFunction(0);
        }
    }
    else
    {
        m_FileLdSt[name] = qMakePair(IsLoding, arxml);
        auto func=std::bind(&ArxmlFile::init, arxml);
        QFuture<int> result=QtConcurrent::run(func);
        QFutureWatcher<int>* watch(new QFutureWatcher<int>());
        connect(watch,&QFutureWatcher<int>::finished,this,[=](){
            if(!result.result())
            {
                noticeFunction(1);
                m_FileLdSt[name] = qMakePair(Loaded, arxml);
                m_FileList.append(name);
                m_ArxmlMp.insert(name, arxml);
                emit arxmlFileUpdate();
            }
            else
            {
                delete arxml;
                noticeFunction(0);
            }
            watch->deleteLater();
        });
        watch->setFuture(result);
    }
}

void ArxmlServiceInfo::unloadArxmlFile(const QString &name)
{
    m_ArxmlMp.remove(name);
    m_FileList.removeAll(name);
    m_FileLdSt.remove(name);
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

QString ArxmlServiceInfo::getVlanIdStrByInstanceNm(const QString &name)
{
    for(auto fl : m_FileList)
    {
        std::shared_ptr<RequiredServiceInstaceInfo> requiredServiceInstace;
        int ret = m_ArxmlMp[fl]->getRequiredInstanceByRequiredInstance(name.toLatin1().data(), requiredServiceInstace);
        if(ret == 0) return requiredServiceInstace->unicastEndpoint->vlanName.data();
        std::shared_ptr<ProvidedServiceInstaceInfo> provideServiceInstace;
        ret = m_ArxmlMp[fl]->getProvidedInstanceByProvidedInstance(name.toLatin1().data(), provideServiceInstace);
        if(ret == 0) return provideServiceInstace->unicastEndpoint->vlanName.data();
    }
    return QString();
}

QList<std::shared_ptr<ProvidedServiceInstaceInfo>> ArxmlServiceInfo::getPsvcByIName(const QString &name)
{
    QList<std::shared_ptr<ProvidedServiceInstaceInfo>> psvList;
    auto interface = getInterfaceInformationByIName(name);
    std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>> psvcVec = *interface->providedServiceInstaceInfo;
    for(auto psv : psvcVec)
    {
        psvList.append(psv);
    }
    return psvList;

}

QList<QString> ArxmlServiceInfo::getPsvcStrByIName(const QString &name)
{
    QList<QString> psvNmList;
    auto interface = getInterfaceInformationByIName(name);
    std::vector<std::shared_ptr<ProvidedServiceInstaceInfo>> psvcVec = *(interface->providedServiceInstaceInfo);
    for(auto psv : psvcVec)
    {
        psvNmList.append(psv->shortName.data());
    }
    return psvNmList;
}

QList<std::shared_ptr<RequiredServiceInstaceInfo> > ArxmlServiceInfo::getRsvcByIName(const QString &name)
{
    QList<std::shared_ptr<RequiredServiceInstaceInfo>> rsvList;
    auto interface = getInterfaceInformationByIName(name);
    std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> rsvcVec = *(interface->requiredServiceInstaceInfo);
    for(auto rsv : rsvcVec)
    {
        rsvList.append(rsv);
    }
    return rsvList;
}

QList<QString> ArxmlServiceInfo::getRsvcStrByIName(const QString &name)
{
    QList<QString> rsvNmList;
    auto interface = getInterfaceInformationByIName(name);
    std::vector<std::shared_ptr<RequiredServiceInstaceInfo>> rsvcVec = *(interface->requiredServiceInstaceInfo);
    for(auto rsv : rsvcVec)
    {
        rsvNmList.append(rsv->shortName.data());
    }
    return rsvNmList;
}

QList<std::shared_ptr<FieldInfo>> ArxmlServiceInfo::getFieldInfoByIName(const QString &name)
{
    QList<std::shared_ptr<FieldInfo>> fieldList;
    for(auto fl : m_FileList)
    {
        std::vector<std::shared_ptr<FieldInfo>> interfaceFiled;
        int ret = m_ArxmlMp[fl]->getServiceInterfaceFiled(name.toLatin1().data(), interfaceFiled);
        if(ret == 0)
        {
            for(auto field : interfaceFiled)
            {
                if(!fieldList.contains(field))
                {
                    fieldList.append(field);
                }
            }
        }
    }
    return fieldList;
}

QList<QString> ArxmlServiceInfo::getFieldInfoStrByIName(const QString &name)
{
    QList<QString> fieldList;
    for(auto fl : m_FileList)
    {
        std::vector<std::shared_ptr<FieldInfo>> interfaceFiled;
        int ret = m_ArxmlMp[fl]->getServiceInterfaceFiled(name.toLatin1().data(), interfaceFiled);
        if(ret == 0)
        {
            for(auto field : interfaceFiled)
            {
                if(!fieldList.contains(field->shortName.data()))
                {
                    fieldList.append(field->shortName.data());
                }
            }
        }
    }
    return fieldList;
}

QList<std::shared_ptr<MethodInfo> > ArxmlServiceInfo::getMethodInfoByIName(const QString &name)
{
    QList<std::shared_ptr<MethodInfo>> methodList;
    for(auto fm : m_FileList)
    {
        std::vector<std::shared_ptr<MethodInfo>> interfaceMethod;
        int ret = m_ArxmlMp[fm]->getServiceInterfaceMethod(name.toLatin1().data(), interfaceMethod);
        if(ret != 0) continue;
        for(auto itfm : interfaceMethod)
        {
            methodList.append(itfm);
        }
    }
    return methodList;
}

QList<QString> ArxmlServiceInfo::getMethodInfoStrByIName(const QString &name)
{
    QList<QString> methodList;
    for(auto fm : m_FileList)
    {
        std::vector<std::shared_ptr<MethodInfo>> interfaceMethod;
        int ret = m_ArxmlMp[fm]->getServiceInterfaceMethod(name.toLatin1().data(), interfaceMethod);
        if(ret != 0) continue;
        for(auto itfm : interfaceMethod)
        {
            methodList.append(itfm.get()->shortName.data());
        }
    }
    return methodList;
}

QList<std::shared_ptr<InterfaceInformation> > ArxmlServiceInfo::getInterfaceInformations()
{
    QList<std::shared_ptr<InterfaceInformation>> inifList;
    for(auto fl : m_FileList)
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
    for(auto fl : m_FileList)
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

std::shared_ptr<InterfaceInformation> ArxmlServiceInfo::getInterfaceInformationByIName(const QString &name)
{
    for(auto fm : m_FileList)
    {
        std::shared_ptr<InterfaceInformation> inifPtr;
        int ret = m_ArxmlMp[fm]->getServiceInterfaceInformation(name.toLatin1().data(), inifPtr);
        if(ret == 0) return inifPtr;
    }
    return std::shared_ptr<InterfaceInformation>(nullptr);
}

QString ArxmlServiceInfo::getInterfaceStrByInsName(const QString &name)
{
    QString inifName;
    for(auto fl : m_FileList)
    {
        try
        {
            std::shared_ptr<InterfaceInformation> interfaceInfo;
            int ret = m_ArxmlMp[fl]->getServiceInterfacebyServiceIntanceName(name.toLatin1().data(), interfaceInfo);
            if(ret == 0) inifName = interfaceInfo->shortName.data();
        }
        catch (exception &e)
        {
            qDebug() << "interfaceStrByInsName" << e.what();
        }
    }
    return inifName;
}

std::shared_ptr<InterfaceInformation> ArxmlServiceInfo::getInterfaceByInsName(const QString &name)
{
    for(auto fl : m_FileList)
    {
        std::shared_ptr<InterfaceInformation> interfaceInfo;
        int ret = m_ArxmlMp[fl]->getServiceInterfacebyServiceIntanceName(name.toLatin1().data(), interfaceInfo);
        if(ret == 0) return interfaceInfo;
    }
    return std::shared_ptr<InterfaceInformation>(nullptr);
}

std::shared_ptr<FieldInfo> ArxmlServiceInfo::getFieldInfoByName(const QString &name)
{
    for(auto fl : m_FileList)
    {
        std::shared_ptr<FieldInfo> fieldInfo;
        int ret = m_ArxmlMp[fl]->getFieldInfoByName(name.toLatin1().data(), fieldInfo);
        if(ret == 0) return fieldInfo;
    }
    return std::shared_ptr<FieldInfo>(nullptr);
}

std::shared_ptr<MethodInfo> ArxmlServiceInfo::getMethodInfoByName(const QString &name)
{
    for(auto fl : m_FileList)
    {
        std::shared_ptr<MethodInfo> methodInfo;
        int ret = m_ArxmlMp[fl]->getMethodInfoByName(name.toLatin1().data(), methodInfo);
        if(ret == 0) return methodInfo;
    }
    return std::shared_ptr<MethodInfo>(nullptr);
}

std::shared_ptr<Cpp> ArxmlServiceInfo::getCppTypeByFieldName(const QString &name)
{
    for(auto fl : m_FileList)
    {
        std::shared_ptr<Cpp> cpp = make_shared<Cpp>();
        int ret = m_ArxmlMp[fl]->getCppStruct(name.toLatin1().data(), cpp);
        if(ret == 0) return cpp;
    }
    return std::shared_ptr<Cpp>(nullptr);
}

QList<std::shared_ptr<EventGroup>> ArxmlServiceInfo::getEventGroupByIName(const QString &name)
{
    QList<std::shared_ptr<EventGroup>> eventGroups;
    for(auto fl : m_FileList)
    {
        std::vector< std::shared_ptr<EventGroup>> eventGroup;
        int ret = m_ArxmlMp[fl]->getServiceInterfaceEventGroup(name.toLatin1().data(), eventGroup);
        if(ret != 0) continue;
        for(auto eg : eventGroup)
        {
            eventGroups.append(eg);
        }
    }
    return eventGroups;
}

QList<QString> ArxmlServiceInfo::getEventGroupStrByIName(const QString &name)
{
    QList<QString> eventGroups;
    for(auto fl : m_FileList)
    {
        std::vector< std::shared_ptr<EventGroup>> eventGroup;
        int ret = m_ArxmlMp[fl]->getServiceInterfaceEventGroup(name.toLatin1().data(), eventGroup);
        if(ret != 0) continue;
        for(auto eg : eventGroup)
        {
            eventGroups.append(eg->shortName.data());
        }
    }
    return eventGroups;
}

InstanceType ArxmlServiceInfo::getInstanceType(const QString &name)
{
    for(auto fl : m_FileList)
    {
        bool isRequired = false;
        int ret = m_ArxmlMp[fl]->getServiceInstanceType(name.toLatin1().data(), isRequired);
        if(ret != 0) continue;
        return isRequired ? REQUIRED_INSTANCE : PROVIDED_INSTANCE;
    }
    return UNKNOW_INSTANCE;
}

std::shared_ptr<RequiredServiceInstaceInfo> ArxmlServiceInfo::getRequiredInstanceByRIName(const QString &name)
{
    for(auto fl : m_FileList)
    {
        std::shared_ptr<RequiredServiceInstaceInfo> requiredServiceInstace;
        int ret = m_ArxmlMp[fl]->getRequiredInstanceByRequiredInstance(name.toUtf8().constData(), requiredServiceInstace);
        if(ret == 0) return requiredServiceInstace;
    }
    return std::shared_ptr<RequiredServiceInstaceInfo>(nullptr);
}

std::shared_ptr<ProvidedServiceInstaceInfo> ArxmlServiceInfo::getProvidedInstanceByPIName(const QString &name)
{
    for(auto fl : m_FileList)
    {
        std::shared_ptr<ProvidedServiceInstaceInfo> providedServiceInstance;
        int ret = m_ArxmlMp[fl]->getProvidedInstanceByProvidedInstance(name.toUtf8().constData(), providedServiceInstance);
        if(ret == 0) return providedServiceInstance;
    }
    return std::shared_ptr<ProvidedServiceInstaceInfo>(nullptr);
}

bool ArxmlServiceInfo::dySomeIpInit(ArxmlFile *arxml)
{

}

