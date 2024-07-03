#ifndef XMODULE_H
#define XMODULE_H
#include <QByteArray>
#include <QString>
#include <QList>
#include <QDomDocument>
#include <QVariantMap>
#include <QSharedPointer>

namespace WizbusPorject {

typedef quint32 CANID;
typedef struct{
    quint32 linId:8;
    quint32 reserved :24;
}LINID;

typedef struct{
    quint32 flexrayID:16;
    quint32 offset :8;
    quint32 repetition :8;
}FLEXRAYID;

typedef union MsgId{
    CANID canid;
    LINID linid;
    FLEXRAYID frId;
}MsgID;

enum ModuleType{
    UNKNOWN=0,
    CanBusModule,
    LinBusModule,
    FrBusModule,
    EthBusModule,
    DoCanModule,
    DoLinModule,
    NoTypeModule,   //与协议无关的模块使用这个
    //有需要自己添加
};

//属性组
class AttriArray;
typedef QSharedPointer<AttriArray> PAttriArray;
typedef QPair<QString,PAttriArray> ChildPair;
class AttriArray{
public:
    explicit AttriArray(const QString& name);
    AttriArray(const AttriArray& other)=delete;
    void setAttribute(const QVariant& key,const QVariant& value);
    void rmAttribute(const QVariant& key);
    PAttriArray addChild(const QString& name);
    PAttriArray getChild(const QString& name)const;
    void rmChild(const QString& name);
    QString getName()const;
    void setName(const QString &name);
    QVariant getAttriValue(const QString& AttriName);
    const QVariantMap& getAttriMap()const;
    const QList<ChildPair>& getChildren()const;
    friend class Module;
    bool getHasChanged()const;
private:
    QVariantMap attriMap;  //存储节点的属性名称和值
    QString arrayName;

    QList<ChildPair> children; //存储节点的孩子
    void saveConfig(QDomDocument& doc, QDomElement &element)const; //保存属性和孩子的属性配置
    void loadConfig(const QDomElement& element);

    bool changed=false;
};

class Module
{
public:
    explicit Module(
        const QString& name/*模块名*/,
        ModuleType/*模块类型*/
        );
    Module(const Module&)=delete;
    ~Module();
    friend class ProjectManager;
    //创建新属性，单个模块不能有相同名字的属性名字重复时
    PAttriArray creatAttribudeArray(const QString& name);
    PAttriArray getAttribudeArray(const QString& name)const;
    void rmAttribudeArray(const QString& name);
    QString getModuleName()const;
    ModuleType getModuletype()const;
    const QList<ChildPair>& getAttriMap()const;
    bool getHasChaged();
private:
    QString m_ModuleName; //模块名字
    ModuleType m_ModuleType;
    QList<ChildPair> SubItemsMap;
    bool hasChange=false;
    void saveConfig(QDomDocument& doc, QDomElement &element);
    void loadConfig(const QDomElement& element);

};

}

#endif // XMODULE_H
