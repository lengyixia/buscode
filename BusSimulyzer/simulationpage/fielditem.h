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

    EthernetEcuSimulationItemType getItemType();
    std::shared_ptr<Cpp> getinternalCppStruct() const;
    QVariant getCppStructinternalvalue(std::shared_ptr<Cpp> cppStruct) const;
    void setCppStructData(const QVariant &data);

private:
    EthernetEcuSimulationItemType m_nodetype;

    std::shared_ptr<Cpp> m_cppStruct; // 该Cpp结构体在构建树结构时使用，不要修改其中内容，修改item值调用SDK接口
    FieldItem *p_ParentItem{nullptr};
    QList<FieldItem*> m_childItems;
    int m_row = 0;

};

#endif // FIELDITEM_H
