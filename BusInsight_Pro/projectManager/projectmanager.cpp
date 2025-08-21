#include "projectmanager.h"
#include <QDomDocument>
#include <QtXml>
#include<QMessageBox>

const QString WizBusProjectRoot("WizbusProject");

using namespace WizbusPorject;
PModule ProjectManager::creatModule(const QString &p, ModuleType t)
{
    if(m_AllModule[t].contains(p))
        return nullptr;
    PModule m=nullptr;
    try{
        m.reset(new Module(p,t));
        m_AllModule[t][p]=m;
        hasChange=true;
        return m;
    }
    catch(std::bad_alloc)
    {
        return nullptr;
    }
}

void ProjectManager::rmModule(ModuleType t, const QString &name)
{
    int num=m_AllModule[t].remove(name);
    hasChange=(bool)num;
}

ModuleList ProjectManager::getModule(ModuleType t) const
{
    return m_AllModule[t].values();
}


ModuleList ProjectManager::getAllModule() const
{
    ModuleList list;
    for(auto& pr:m_AllModule)
    {
        list.append(pr.values());
    }

    return list;
}

PModule ProjectManager::getModule(ModuleType t, const QString &s)
{
    ModuleList list = getModule(t);
    for(int i =0;i<list.size();++i)
    {
        if(list[i]->getModuleName() == s) return list[i];
    }
    return nullptr;
}

QList<ModuleType> ProjectManager::getAllModuleType() const
{
    return m_AllModule.keys();
}

bool ProjectManager::getProjectChanged()
{
    if(hasChange)
        return true;
    for(auto& mdus:m_AllModule)
    {
        for(auto& mdu:mdus)
        {
            if(mdu->getHasChaged())
                return true;
        }
    }
    return false;
}

void ProjectManager::clearAllModule()
{
    m_AllModule.clear();
}

bool ProjectManager::loadConfigFromFile(const QString &path)
{
    lastpath=path;
    QDomDocument doc;
    // 指定读取的 xml 文件路径
    QFile file(path);
    // 文件以只读的方式打开
    if(!file.open(QIODevice::ReadOnly))
    {
        return false;
    }
    QString errorMsg;
    int errorLine, errorColumn;
   // QMessageBox::information(nullptr,tr(""),file.readAll());
    if (!doc.setContent(&file, &errorMsg, &errorLine, &errorColumn))
    {

        QString tmp;
        tmp += "Error parsing XML at line" + QString::number(errorLine) + "column" + QString::number(errorColumn) + ":" + errorMsg;
        QMessageBox::information(nullptr,tr(""),tmp);
        file.close();
        return false;
    }
    file.close();
    bool ret =readConfig(doc);
    if(ret){
        hasChange=false;
        emit projectReloaded();}
    return ret;
}

void ProjectManager::saveConfgiToFile(const QString &path)
{
    QString mpath;
    if(path.endsWith(".bip")||path.endsWith(".xml"))
    {
        mpath=path;
    }
    else
    {
        mpath=path+".bip";
    }

    QFile file(mpath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        QMessageBox::information(nullptr,tr("Save Project"),tr("Save Project failed. %1\nPlease try Save As.").arg(file.errorString()));
        return;
    }
    QTextStream out(&file);
    QDomDocument doc;
    // 文件头
    QDomProcessingInstruction instruction = doc.createProcessingInstruction("xml", "version = \'1.0\' encoding = \'UTF-8\'");
    doc.appendChild(instruction);
    QDomElement Project=doc.createElement(WizBusProjectRoot); //根节点
    doc.appendChild(Project);

    QDomElement Modules=doc.createElement("Modules");
    Project.appendChild(Modules);
    foreach(auto& mp,m_AllModule)
    {
        foreach (auto& mdl, mp) {
            QDomElement Module=doc.createElement("Module");
            mdl->saveConfig(doc,Module);
            Modules.appendChild(Module);
        }
    }

    //存储
    doc.save(out,2);
    file.close();
}

ProjectManager::ProjectManager(QObject *parent)
    : QObject{parent},m_AllModule(QMap<ModuleType,ModMap>())
{

}

bool ProjectManager::readConfig(const QDomDocument &dom)
{
    QDomElement root = dom.documentElement();
    if(root.isNull())
        return false;
    if(WizBusProjectRoot!=root.tagName())
        return false;

    m_AllModule.clear();
    auto Modules=root.firstChildElement("Modules");
    auto module=Modules.firstChildElement("Module");
    while(!module.isNull())
    {
        auto moduleType=module.firstChildElement("moduletype").text().toInt();
        auto moduleName=module.firstChildElement("modulename").text();
        auto pmod=creatModule(moduleName,(ModuleType)moduleType);
        if(!pmod)
        {
            return false;
        }
        pmod->loadConfig(module);
        module=module.nextSiblingElement("Module");
    }
    return true;
}



