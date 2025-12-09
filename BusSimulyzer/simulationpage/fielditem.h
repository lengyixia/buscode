#ifndef FIELDITEM_H
#define FIELDITEM_H
#include <QObject>
#include <QString>
#include <QMap>
#include <QList>
#include <memory>
#include <QVariant>
#include "ethernetarxmlfile.h"

using namespace std;
using CharVector = vector<char>;

enum EthernetEcuSimulationItemType
{
    STRUCTURE_ROOT, TYPEREFERENCE_IN_STRUCTURE, STRUCTURE_IN_STRUCTURE, ARRAY_IN_STRUCTURE,
    VECTOR_IN_STRUCTURE, STRING_IN_STRUCTURE, VECTOR_ROOT, VECTOR_ELE1, TYPEREFERENCE_IN_VECTOR,
    STRUCTURE_IN_VECTOR, ARRAY_IN_VECTOR, VECTOR_IN_VECTOR, STRING_IN_VECTOR, ARRAY_ROOT, ARRAY_ELE1,
    TYPEREFERENCE_IN_ARRAY, STRUCTURE_IN_ARRAY, ARRAY_IN_ARRAY, VECTOR_IN_ARRAY, STRING_IN_ARRAY, TYPEREFERENCE_ROOT,
    STRING_ROOT, TREE_ROOT, INSTANCE_ROOT, FIELD_ROOT, METHOD_NAME, METHOD_ARGUMENT_IN, METHOD_ARGUMENT_OUT
};

class FieldItem: public QObject
{
    Q_OBJECT
public:
    FieldItem(EthernetEcuSimulationItemType type, const std::shared_ptr<Cpp> cppStruct, FieldItem *pItem = nullptr);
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

    EthernetEcuSimulationItemType getItemType();
    std::shared_ptr<Cpp> getinternalCppStruct();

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

    int m_row = 0;

};

#endif // FIELDITEM_H
