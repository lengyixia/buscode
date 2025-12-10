#include "methodmodel.h"
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"

MethodModel::MethodModel(QTreeView *view, QObject *parent)
{

}

QVariant MethodModel::headerData(int section, Qt::Orientation orientation, int role) const
{

}

QVariant MethodModel::data(const QModelIndex &index, int role) const
{

}

QModelIndex MethodModel::index(int row, int column, const QModelIndex &parent) const
{

}

QModelIndex MethodModel::parent(const QModelIndex &index) const
{

}

int MethodModel::rowCount(const QModelIndex &parent) const
{

}

int MethodModel::columnCount(const QModelIndex &parent) const
{

}

bool MethodModel::hasChildren(const QModelIndex &parent) const
{

}

Qt::ItemFlags MethodModel::flags(const QModelIndex &index) const
{

}

void MethodModel::appendData(const QString &arxmlPath, const QString &methodName)
{
    auto &arxmlServiceInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto methodPtr{arxmlServiceInfo.getMethodInfoByName(arxmlPath, methodName)};
    if (!methodPtr)
        return;
    auto methodItem{new MethodItem(METHOD_NAME, methodPtr, p_RootItem)};
    p_RootItem->appendChild(methodItem);
    auto &arguments{methodPtr->ArgumentData};
    for (const auto &argument: arguments)
    {
        MethodItem *directionItem{nullptr};
        auto direction{argument->direction};
        if (direction == "IN")
        {
            directionItem = new MethodItem(METHOD_ARGUMENT_IN, argument, methodItem);
        }
        else
        {
            directionItem = new MethodItem(METHOD_ARGUMENT_OUT, argument, methodItem);
        }
        methodItem->appendChild(directionItem);
    }
}

void MethodModel::removeAllData()
{

}

void MethodModel::constructArgumentItem(MethodItem *argumentItem)
{
    QList<MethodItem*> constructingNodes;
    auto argumentdata{argumentItem->getinternalArgumentDataPtr()};
    if (!argumentdata) return;
    auto tmpCppStruct{argumentdata->cpp};
    if (!tmpCppStruct) return;
    auto parentNodeType{argumentItem->getItemtype()};
    switch (parentNodeType) {
    case VECTOR_ROOT:
    case VECTOR_IN_ARRAY:
    case VECTOR_IN_VECTOR:
    case VECTOR_IN_STRUCTURE:
    {
        MethodItem *newItem{new MethodItem(VECTOR_ELE1, tmpCppStruct)};
        constructingNodes.append(newItem);
        argumentItem->appendChild(newItem);
        break;
    }
    case ARRAY_ROOT:
    case ARRAY_IN_ARRAY:
    case ARRAY_IN_VECTOR:
    case ARRAY_IN_STRUCTURE:
    {
        MethodItem *newItem{new MethodItem(ARRAY_ELE1, tmpCppStruct)};
        constructingNodes.append(newItem);
        argumentItem->appendChild(newItem);
        break;
    }
    case STRUCTURE_ROOT:
    case STRUCTURE_IN_ARRAY:
    case STRUCTURE_IN_VECTOR:
    case STRUCTURE_IN_STRUCTURE:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_STRUCTURE},
            {ARRAY, ARRAY_IN_STRUCTURE},
            {STRUCTURE, STRUCTURE_IN_STRUCTURE},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_STRUCTURE},
            {STRING, STRING_IN_STRUCTURE}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    case VECTOR_ELE1:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_VECTOR},
            {ARRAY, ARRAY_IN_VECTOR},
            {STRUCTURE, STRUCTURE_IN_VECTOR},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_VECTOR},
            {STRING, STRING_IN_VECTOR}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    case ARRAY_ELE1:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_ARRAY},
            {ARRAY, ARRAY_IN_ARRAY},
            {STRUCTURE, STRUCTURE_IN_ARRAY},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_ARRAY},
            {STRING, STRING_IN_ARRAY}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    default:
        break;
    }
    for (const auto &constructingNode : constructingNodes)
    {
        constructChildrenNodes(constructingNode);
    }
}

void MethodModel::constructChildrenNodes(MethodItem *parentItem)
{
    QList<MethodItem*> constructingNodes;
    auto tmpCppStruct{parentItem->getinternalCppStruct()};
    if (!tmpCppStruct) return;
    auto parentNodeType{parentItem->getItemtype()};
    switch (parentNodeType) {
    case VECTOR_ROOT:
    case VECTOR_IN_ARRAY:
    case VECTOR_IN_VECTOR:
    case VECTOR_IN_STRUCTURE:
    {
        MethodItem *newItem{new MethodItem(VECTOR_ELE1, tmpCppStruct)};
        constructingNodes.append(newItem);
        parentItem->appendChild(newItem);
        break;
    }
    case ARRAY_ROOT:
    case ARRAY_IN_ARRAY:
    case ARRAY_IN_VECTOR:
    case ARRAY_IN_STRUCTURE:
    {
        MethodItem *newItem{new MethodItem(ARRAY_ELE1, tmpCppStruct)};
        constructingNodes.append(newItem);
        parentItem->appendChild(newItem);
        break;
    }
    case STRUCTURE_ROOT:
    case STRUCTURE_IN_ARRAY:
    case STRUCTURE_IN_VECTOR:
    case STRUCTURE_IN_STRUCTURE:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_STRUCTURE},
            {ARRAY, ARRAY_IN_STRUCTURE},
            {STRUCTURE, STRUCTURE_IN_STRUCTURE},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_STRUCTURE},
            {STRING, STRING_IN_STRUCTURE}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    case VECTOR_ELE1:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_VECTOR},
            {ARRAY, ARRAY_IN_VECTOR},
            {STRUCTURE, STRUCTURE_IN_VECTOR},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_VECTOR},
            {STRING, STRING_IN_VECTOR}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    case ARRAY_ELE1:
    {
        QMap<FieldCategory, EthernetEcuSimulationItemType> categoryMaptoItemtype{
            {VECTOR, VECTOR_IN_ARRAY},
            {ARRAY, ARRAY_IN_ARRAY},
            {STRUCTURE, STRUCTURE_IN_ARRAY},
            {TYPE_REFERENCE, TYPEREFERENCE_IN_ARRAY},
            {STRING, STRING_IN_ARRAY}
        };
        auto childrens{tmpCppStruct->subElements};
        for (const auto &elementCpp: *childrens)
        {
            auto category{elementCpp->categry};
            if (categoryMaptoItemtype.contains(category))
            {
                auto itemtype{categoryMaptoItemtype[category]};
                MethodItem *newItem{new MethodItem(itemtype, elementCpp)};
                constructingNodes.append(newItem);
            }
        }
        break;
    }
    default:
        break;
    }
    for (const auto &constructingNode : constructingNodes)
    {
        constructChildrenNodes(constructingNode);
    }
}
