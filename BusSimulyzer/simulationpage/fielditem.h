#ifndef FIELDITEM_H
#define FIELDITEM_H
#include <QObject>
#include <QString>
#include <QMap>
#include <QList>
#include <memory>
#include <QVariant>
#include "ethernetarxmlfile.h"
#include "SomeipItemType.h"

using namespace std;
using CharVector = vector<char>;


class FieldItem: public QObject
{
    Q_OBJECT
public:
    FieldItem(EthernetEcuSimulationItemType type, const std::shared_ptr<Cpp> cppStruct, FieldItem *pItem = nullptr);
    FieldItem(EthernetEcuSimulationItemType type, const std::shared_ptr<Cpp> cppStruct, const QString &itempath, FieldItem *pItem = nullptr);
    ~FieldItem();

    void appendChild(FieldItem *child);
    void insertChild(FieldItem *child, int row);
    void removeChilds();
    void removeChilds(int position, int count);
    void popChildItem();
    FieldItem *child(int row) const;
    FieldItem *parentItem() const;
    int childCount() const;
    QVariant data(int column) const;
    void setData(int column,const QVariant &value);
    int row();
    QString getArxmlFilePath() const;
    void constructArxmlPath();
    QString getCurrentLevelPath();
    QString getItemPath();
    void setItemPath(const QString &itemPath);

    EthernetEcuSimulationItemType getItemType();
    std::shared_ptr<Cpp> getinternalCppStruct() const;
    QVariant getCppStructinternalvalue(std::shared_ptr<Cpp> cppStruct) const;
    static void setTopLevelItem(FieldItem *topLevelItem);

private:
    EthernetEcuSimulationItemType m_nodetype;

    std::shared_ptr<Cpp> m_cppStruct; // 该Cpp结构体在构建树结构时使用，不要修改其中内容，修改item值调用SDK接口
    QString m_content; // 存储节点名称对应每个树节点第一列要显示的内容，如结构体名称，数组元素名称
    QString m_addtionalContent; // 存储节点名称对应每个树节点第二列额外要显示的内容
    FieldItem *p_ParentItem{nullptr};
    QList<FieldItem*> m_childItems;
    QString m_itemPath; // 第一次构建的时候更新一次，以及Vector大小更改的时候更改一次
    QString m_filePath; // 存储文件名称，TREE_ROOT会用到用于存储Arxml文件路径，如果子节点需要使用，就获取最顶层根节点再获得文件路径
    ElementValueType m_datatype; // SOMEIP根节点使用到该type设置ElementValue
    QString m_toplevelPath; // 第一层节点存储instancename.fieldname
    int m_row = 0;
    static FieldItem *m_topLevelItem;

};

#endif // FIELDITEM_H
