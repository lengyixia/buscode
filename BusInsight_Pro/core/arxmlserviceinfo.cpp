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
    LibArxml *arxml = new LibArxml(name.toUtf8().data());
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
        auto func=std::bind(&LibArxml::init, arxml);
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

QList<QString> ArxmlServiceInfo::getServicesListInFile(const QString &name)
{
    QList<QString> retList;
    if(!m_ArxmlMp.contains(name)) return retList;
    std::unordered_map<std::string,InterfaceInformation*> mp = *(m_ArxmlMp[name]->getInterfaceInformation());
    for(auto interfaceInfo : mp)
    {
        retList.append(interfaceInfo.first.data());
    }
    return retList;
}

InterfaceInformation *ArxmlServiceInfo::getInterfaceInformation(const QString &name)
{
    for(auto fm : m_FileList)
    {
        if(m_ArxmlMp[fm]->getInterfaceInformationByName(name.toLatin1().data()) != nullptr)
        {
            return m_ArxmlMp[fm]->getInterfaceInformationByName(name.toLatin1().data());
        }
    }
    return nullptr;
}

QList<Field*> ArxmlServiceInfo::getFieldInInterface(InterfaceInformation *inif)
{
    QList<Field*> retList;
    auto fields = inif->field;
    for(auto field : *fields)
    {
        retList.append(field);
    }
    return retList;
}

QList<Method*> ArxmlServiceInfo::getMethodInInterface(InterfaceInformation *inif)
{
    QList<Method*> retList;
    auto methods = inif->method;
    for(auto method : *methods)
    {
        retList.append(method);
    }
    return retList;
}

Field *ArxmlServiceInfo::getFieldByName(const QString &name)
{
    auto inifStrList = getAllInterfaceInformation();
    for(auto inifStr : inifStrList)
    {
        InterfaceInformation *inif = getInterfaceInformation(inifStr);
        auto fieldList = getFieldInInterface(inif);
        for(auto field : fieldList)
        {
            if(field->shortName.data() == name)
                return field;
        }
    }
    return nullptr;
}

Method *ArxmlServiceInfo::getMethodByName(const QString &name)
{
    auto inifStrList = getAllInterfaceInformation();
    for(auto inifStr : inifStrList)
    {
        InterfaceInformation *inif = getInterfaceInformation(inifStr);
        auto methodList = getMethodInInterface(inif);
        for(auto method : methodList)
        {
            if(method->shortName.data() == name)
                return method;
        }
    }
    return nullptr;
}

QList<QString> ArxmlServiceInfo::getPdusInFile(const QString &name)
{
    return QList<QString>() << QString();
}

QList<QString> ArxmlServiceInfo::getInterfacesInFile(const QString &name)
{
    return QList<QString>() << QString();
}

QList<QString> ArxmlServiceInfo::getAllInterfaceInformation()
{
    QList<QString> retList;
    QList<QString> fileList = getFileListLoaded();
    for(auto fl : fileList)
    {
        std::unordered_map<std::string,InterfaceInformation*> mp = *m_ArxmlMp[fl]->getInterfaceInformation();
        for(auto m : mp)
        {
            retList.append(m.first.data());
        }
    }
    return retList;
}

QList<QString> ArxmlServiceInfo::getServicesInPdus(const QString &name)
{
    return QList<QString>() << QString();
}

QList<QString> ArxmlServiceInfo::getServicesInInterface(const QString &name)
{
    return QList<QString>() << QString();
}

bool ArxmlServiceInfo::isFieldHasGetting(uint8_t state)
{
    return state & 0x01;
}

bool ArxmlServiceInfo::isFieldHasSetting(uint8_t state)
{
    return state & 0x02;
}

bool ArxmlServiceInfo::isFieldHasNotifier(uint8_t state)
{
    return state & 0x04;
}

bool ArxmlServiceInfo::isInterfaceProvide(InterfaceInformation *iif)
{
    return iif->serviceInstaceType == 1;
}

QString ArxmlServiceInfo::getVlanIdStrByInterfaceNm(const QString &name)
{

    InterfaceInformation* iif = getInterfaceInformation(name);
    return iif->endpoint->vlanName.data();
}

