#ifndef PROJECTMANAGER_H
#define PROJECTMANAGER_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QObject>
#include "xmodule.h"
#include <QMap>
#include <QSettings>

namespace WizbusPorject {

typedef QSharedPointer<Module> PModule;
typedef QList<PModule> ModuleList;
class ProjectManager : public QObject
{
    Q_OBJECT
public:
    static ProjectManager* instance(){
        static  ProjectManager manager;
        return &manager;
    }
    //模块类型可以相同，相同类型的模块名称不可以相同
    PModule creatModule(
                        const QString&/*模块名*/,
                        ModuleType/*模块类型*/
                        );
    void rmModule(ModuleType,const QString& name);
    //返回这一类型下的所有模块
    ModuleList getModule(ModuleType)const;
    ModuleList getAllModule()const;
    PModule getModule(ModuleType,const QString &);
    QList<ModuleType> getAllModuleType()const;

    bool getProjectChanged();
    void clearAllModule();

    //加载配置
    bool loadConfigFromFile(const QString& path);
    void saveConfgiToFile(const QString& path);
    QString getLoadPath()const{return lastpath;}

private:
    explicit ProjectManager(QObject *parent = nullptr);
    typedef QMap<QString,PModule> ModMap;

    QMap<ModuleType,ModMap> m_AllModule;

    bool readConfig(const QDomDocument& dom);
    bool hasChange=false;
    QString lastpath;

signals:
    void projectReloaded();//当重新加载项目时发送

};

#define  ProIns ProjectManager::instance()
}

#endif // PROJECTMANAGER_H
