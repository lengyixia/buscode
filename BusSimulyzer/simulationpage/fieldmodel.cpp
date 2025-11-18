#include "fieldmodel.h"
#include "fielditem.h"

#include "someipmanager.h"
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"
#include "EthArxmlGlobalDefine.h"
#include "someiphelp.h"

#include <QDebug>

FieldModel::FieldModel(QTreeView *view, QObject *parent)
    : QAbstractItemModel(parent)
    , m_view(view)
{
    m_headerList << "Name" << "Value";
    p_RootItem = new FieldItem(TREE_ROOT, nullptr);
}

QVariant FieldModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal)
    {
        if(role == Qt::DisplayRole && section >= 0 && section < m_headerList.size())
        {
            return m_headerList.at(section);
        }
    }
    return QVariant();
}

QVariant FieldModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    FieldItem *item = static_cast<FieldItem*>(index.internalPointer());
    if (role == Qt::DisplayRole || role == Qt::EditRole)
    {
        const int col = index.column();
        return item->data(col);
    }
    else if (role == Qt::SizeHintRole)
    {
        return QSize(100, 15); // 设置条目高度为 30 像素
    }
    return QVariant();
}

bool FieldModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || role != Qt::EditRole) return false;
    FieldItem *item = static_cast<FieldItem*>(index.internalPointer());
    if (!item)
        return false;
    if(item->getItemType() == VECTOR_ELE1 && index.column() == 1)
    {
        item->setData(index.column(), value);
        resetItemChilds(index, item->getCppStructure()->vectorSize);
        emit updateVectorData();
        return true;
    }
    if (index.column () != 1 || item->childCount () != 0)
        return false;
    item->setData (index.column (), value);
    emit dataChanged (index, index);
    return true;
}

QModelIndex FieldModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();
    FieldItem *parentItem;
    if (!parent.isValid())
        parentItem = p_RootItem;
    else
        parentItem = static_cast<FieldItem*>(parent.internalPointer());
    FieldItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

QModelIndex FieldModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    FieldItem *childItem = static_cast<FieldItem*>(index.internalPointer());
    FieldItem *parentItem = childItem->parentItem();

    if (parentItem == p_RootItem || parentItem == nullptr)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int FieldModel::rowCount(const QModelIndex &parent) const
{
    FieldItem *parentItem;
    if (parent.column() > 0)
        return 0;
    if (!parent.isValid())
        parentItem = p_RootItem;
    else
        parentItem = static_cast<FieldItem*>(parent.internalPointer());
    return parentItem->childCount();
}

int FieldModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_headerList.size();
}

bool FieldModel::hasChildren(const QModelIndex &parent) const
{
    if(!parent.isValid()) return true;

    FieldItem *item = static_cast<FieldItem*>(parent.internalPointer());
    return item->childCount() > 0;
}

Qt::ItemFlags FieldModel::flags(const QModelIndex &index) const
{
    Qt::ItemFlags defaultFlags = QAbstractItemModel::flags(index);
    int column = index.column();
    if((column == 1 && !hasChildren(index)) || (static_cast<FieldItem*>(index.internalPointer())->getItemType() == VECTOR_ELE1 && column == 1)) return defaultFlags | Qt::ItemIsEditable;
    return defaultFlags & ~Qt::ItemIsEditable;
}

void FieldModel::resetItemChilds(const QModelIndex &index, int count)
{
    FieldItem *item = static_cast<FieldItem*>(index.internalPointer());
    auto vectorEleCpp = item->getCppStructure();
    auto templateVectorEle = vectorEleCpp->elementTemplate;
    auto cppType = item->getCppStructure();
    int vectorSize = cppType->subElements->size();
    while(count != vectorSize)
    {
        if(count > vectorSize)
        {
            auto newVectorEle = std::shared_ptr<Cpp>(templateVectorEle);
            auto ctg = newVectorEle->categry;
            switch (ctg)
            {
            case TYPE_REFERENCE:
            {
               FieldItem *newItem = new FieldItem(SomeipItemType::TYPEREFERENCE_IN_VECTOR, newVectorEle, item);
               item->appendChild(newItem);
               break;
            }
            case VECTOR:
            {
                FieldItem *newItem = new FieldItem(SomeipItemType::VECTOR_IN_VECTOR, newVectorEle, item);
                item->appendChild(newItem);
                expandVector(newItem);
                break;
            }
            case STRUCTURE:
            {
                FieldItem *newItem = new FieldItem(SomeipItemType::STRUCTURE_IN_VECTOR, newVectorEle, item);
                item->appendChild(newItem);
                expandStructure(newItem);
                break;
            }
            case ARRAY:
            {
                FieldItem *newItem = new FieldItem(SomeipItemType::ARRAY_IN_VECTOR, newVectorEle, item);
                item->appendChild(newItem);
                expandArray(newItem);
                break;
            }
            default:
            {
                break;
            }
            }

            vectorEleCpp->subElements->push_back(newVectorEle);
        }
        else if(count < vectorSize)
        {
            vectorEleCpp->subElements->pop_back();
            item->popChildItem();
        }
        vectorSize = cppType->subElements->size();
    }
}

void FieldModel::setViewColumnWidth()
{
    for(int i = 0; i < m_headerList.size(); ++i)
    {
        p_TreeView->setColumnWidth(i,80);
    }
}

void FieldModel::appendData(const std::shared_ptr<FieldInfo> &fieldInfo)
{
    auto cppStructure = fieldInfo->Cpp;
    auto categry = cppStructure->categry;
    switch (categry)
    {
    case TYPE_REFERENCE:
    {
        p_RootItem->appendChild(new FieldItem(TYPEREFERENCE_ROOT, cppStructure, fieldInfo, p_RootItem));
        break;
    }
    case VECTOR:
    {
        p_RootItem->appendChild(new FieldItem(VECTOR_ROOT, cppStructure, categry, fieldInfo, p_RootItem));
        break;
    }
    case STRUCTURE:
    {
        p_RootItem->appendChild(new FieldItem(STRUCTURE_ROOT, cppStructure, categry, fieldInfo, p_RootItem));
        break;
    }
    case ARRAY:
    {
        p_RootItem->appendChild(new FieldItem(ARRAY_ROOT, cppStructure, categry, fieldInfo, p_RootItem));
        break;
    }
    case STRING:
    {
        p_RootItem->appendChild(new FieldItem(STRING_ROOT, cppStructure, categry, fieldInfo, p_RootItem));
        break;
    }
    default:
        break;
    }
}

void FieldModel::appendData(const std::shared_ptr<FieldInfo> &fieldInfo, FieldRawDataType rawData, bool &errorFlag)
{
    auto cppStructure = fieldInfo->Cpp;
    auto categry = cppStructure->categry;
    switch (categry)
    {
    case TYPE_REFERENCE:
    {
        FieldRawDataType retData;
        bool flag = setTypeReferenceData(cppStructure, rawData, retData);
        if(!flag)
        {
            errorFlag = true;
            return;
        }
        p_RootItem->appendChild(new FieldItem(TYPEREFERENCE_ROOT, cppStructure, fieldInfo, retData, p_RootItem));
        break;
    }
    case VECTOR:
    {
        p_RootItem->appendChild(new FieldItem(VECTOR_ROOT, cppStructure, fieldInfo, p_RootItem));
        break;
    }
    case STRUCTURE:
    {
        p_RootItem->appendChild(new FieldItem(STRUCTURE_ROOT, cppStructure, categry, fieldInfo, p_RootItem));
        break;
    }
    case ARRAY:
    {
        p_RootItem->appendChild(new FieldItem(ARRAY_ROOT, cppStructure, categry, fieldInfo, p_RootItem));
        break;
    }
    case STRING:
    {
        p_RootItem->appendChild(new FieldItem(STRING_ROOT, cppStructure, categry, fieldInfo, p_RootItem));
        break;
    }
    default:
        break;
    }
}

void FieldModel::removeAllData()
{
    beginResetModel();
    p_RootItem->removeChilds();
    endResetModel();
}

void FieldModel::expanded(const QModelIndex &index)
{
    FieldItem *curItem = static_cast<FieldItem*>(index.internalPointer());
    if(curItem->childCount() != 0) return;
    SomeipItemType itemType = curItem->getItemType();
    switch (itemType)
    {
    case STRUCTURE_ROOT:
    {
        expandStructure(curItem);
        break;
    }
    case VECTOR_ROOT:
    {
        expandVector(curItem);
        break;
    }
    case ARRAY_ROOT:
    {
        expandArray(curItem);
        break;
    }
    default:
        break;
    }
}

void FieldModel::expandedExt(const QModelIndex &index, FieldRawDataType &rawData, bool &errorFlag)
{
    FieldItem *curItem = static_cast<FieldItem*>(index.internalPointer());
    if(curItem->childCount() != 0) return;
    SomeipItemType itemType = curItem->getItemType();
    switch (itemType)
    {
    case STRUCTURE_ROOT:
    {
        expandStructureExt(curItem, rawData, errorFlag);
        break;
    }
    case VECTOR_ROOT:
    {
        expandVectorExt(curItem, rawData, errorFlag);
        break;
    }
    case ARRAY_ROOT:
    {
        expandArrayExt(curItem, rawData, errorFlag);
        break;
    }
    default:
        break;
    }
}

void FieldModel::expandAllItems()
{
    int rowCount = this->rowCount();
    QModelIndex index = this->index(0, 0);
    for(int row = 0; row < rowCount; ++row)
    {
        QModelIndex Index = index.sibling(row,0);
        if (Index.isValid()) // 如果父项无效，即没有父项
        {
            expanded(Index); // 展开该行
            rowCount = this->rowCount(); // 重新获取 rowCount
        }
    }
}

void FieldModel::expandAllItemsExt(FieldRawDataType &rawData, bool &errorFlag)
{
    int rowCount = this->rowCount();
    QModelIndex index = this->index(0, 0);
    for(int row = 0; row < rowCount; ++row)
    {
        QModelIndex Index = index.sibling(row,0);
        if (Index.isValid()) // 如果父项无效，即没有父项
        {
            expandedExt(Index, rawData, errorFlag); // 展开该行
            rowCount = this->rowCount(); // 重新获取 rowCount
        }
    }
}

void FieldModel::expandStructure(FieldItem *structItem)
{
    std::shared_ptr<Cpp> structureCpp = structItem->getCppStructure();
    if(structureCpp == nullptr) return;
    auto structureEles = structureCpp->subElements;
    for(auto &structureEle : *structureEles)
    {
        auto childCag = structureEle->categry;
        switch (childCag)
        {
        case TYPE_REFERENCE:
        {
            FieldItem *item = new FieldItem(SomeipItemType::TYPEREFERENCE_IN_STRUCTURE, structureEle, structItem);
            structItem->appendChild(item);
            break;
        }
        case VECTOR:
        {
            FieldItem *item = new FieldItem(SomeipItemType::VECTOR_IN_STRUCTURE, structureEle, VECTOR, structItem);
            structItem->appendChild(item);
            expandVector(item);
            break;
        }
        case ARRAY:
        {
            FieldItem *item = new FieldItem(SomeipItemType::ARRAY_IN_STRUCTURE, structureEle, ARRAY, structItem);
            structItem->appendChild(item);
            expandArray(item);
            break;
        }
        case STRUCTURE:
        {
            FieldItem *item = new FieldItem(SomeipItemType::STRUCTURE_IN_STRUCTURE, structureEle, STRUCTURE, structItem);
            structItem->appendChild(item);
            expandStructure(item);
            break;
        }
        case STRING:
        {
            FieldItem *item = new FieldItem(SomeipItemType::STRING_IN_STRUCTURE, structureEle, STRING, structItem);
            structItem->appendChild(item);
            break;
        }
        default:
            break;
        }
    }
}

int FieldModel::expandVectorExt(FieldItem *vectorItem, FieldRawDataType &rawData, bool &errorFlag)
{
    std::shared_ptr<Cpp> vectorStructure = vectorItem->getCppStructure();
    auto vectorSize = getTypeSize(rawData);
    if(vectorSize == -1 || vectorStructure == nullptr)
    {
        errorFlag = true;
        return 0;
    }
    auto vectorItems = vectorStructure->subElements;
    vectorItems->clear();
    auto templateVectorEle = vectorStructure->elementTemplate;
    FieldItem *itemEle1dx = new FieldItem(SomeipItemType::VECTOR_ELE1, vectorStructure, VECTOR, vectorItem);
    vectorItem->appendChild(itemEle1dx);
    /// @date: 2025.05.09 change by wtf
    /// @brief: 创建的vector节点的size以接收到的字节数据为准，同时根据收到的字节数据对vectorSize进行更改
    int itemSize = 0;
    for(int i = 0; i < vectorSize; i++)
    {
        if(itemSize == vectorSize) break;
        if(itemSize > vectorSize)
        {
            errorFlag = true;
            return 0;
        }
        if(rawData.size() == 0) break;
        auto cagry = templateVectorEle->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            FieldRawDataType retData;
            bool flag = setTypeReferenceData(templateVectorEle, rawData, retData);
            if(!flag)
            {
                errorFlag = true;
                return 0;
            }
            FieldItem *itemTpRf = new FieldItem(SomeipItemType::TYPEREFERENCE_IN_VECTOR, templateVectorEle, retData, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            itemSize += getLenByType(templateVectorEle->type);
            break;
        }
        case VECTOR:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::VECTOR_IN_VECTOR, templateVectorEle, VECTOR, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandVectorExt(itemVec, rawData, errorFlag);
            itemSize += 4;
            break;
        }
        case STRUCTURE:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::STRUCTURE_IN_VECTOR, templateVectorEle, STRUCTURE, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandStructureExt(itemVec,rawData, errorFlag);
            itemSize += 4;
            break;
        }
        case ARRAY:
        {
            FieldItem *itemArray = new FieldItem(SomeipItemType::ARRAY_IN_VECTOR, templateVectorEle, ARRAY, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            itemSize += expandArrayExt(itemArray, rawData, errorFlag);
            itemSize += 4;
            break;
        }
        case STRING:
        {
            FieldRawDataType retData;
            bool flag = setStringData(rawData, retData);
            if(!flag)
            {
                errorFlag = true;
                return 0;
            }
            FieldItem *itemString = new FieldItem(SomeipItemType::STRING_IN_VECTOR, templateVectorEle, retData, itemEle1dx);
            itemEle1dx->appendChild(itemString);
            itemSize += retData.size();
            break;
        }
        default:
            break;
        }
        auto newVectorEle = std::shared_ptr<Cpp>(templateVectorEle);
        vectorItems->push_back(newVectorEle);
    }
    itemEle1dx->setItemSize(itemSize);
    return itemSize;
}

void FieldModel::expandVector(FieldItem *vectorItem)
{
    auto vectorCpp = vectorItem->getCppStructure();
    if(vectorCpp == nullptr) return;
    auto vectorItems = vectorCpp->subElements;
    FieldItem *itemEle1dx = new FieldItem(SomeipItemType::VECTOR_ELE1, vectorCpp, VECTOR, vectorItem);
    vectorItem->appendChild(itemEle1dx);
    for(auto &vectorItem : *vectorItems)
    {
        auto cagry = vectorItem->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            FieldItem *itemTpRf = new FieldItem(SomeipItemType::TYPEREFERENCE_IN_VECTOR, vectorItem, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            break;
        }
        case VECTOR:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::VECTOR_IN_VECTOR, vectorItem, VECTOR, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandVector(itemVec);
            break;
        }
        case STRUCTURE:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::STRUCTURE_IN_VECTOR, vectorItem, STRUCTURE, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandStructure(itemVec);
            break;
        }
        case ARRAY:
        {
            FieldItem *itemArray = new FieldItem(SomeipItemType::ARRAY_IN_VECTOR, vectorItem, ARRAY, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            expandArray(itemArray);
            break;
        }
        case STRING:
        {
            FieldItem *itemStr = new FieldItem(SomeipItemType::STRING_IN_VECTOR, vectorItem, STRING, itemEle1dx);
            itemEle1dx->appendChild(itemStr);
            break;
        }
        default:
            break;
        }
    }
}

int FieldModel::expandStructureExt(FieldItem *structItem, FieldRawDataType &rawData, bool &errorFlag)
{
    auto structSize = getTypeSize(rawData);
    auto structCpp = structItem->getCppStructure();
    if(structSize == -1 || structCpp == nullptr)
    {
        errorFlag = true;
        return 0;
    }
    int itemSize = 0;
    auto elements = structCpp->subElements;
    for(auto ele : *elements)
    {
        auto childCag = ele->categry;
        switch (childCag)
        {
        case TYPE_REFERENCE:
        {
            FieldRawDataType retData;
            bool flag = setTypeReferenceData(ele, rawData, retData);
            if(!flag)
            {
                errorFlag = true;
                return 0;
            }
            FieldItem *item = new FieldItem(SomeipItemType::TYPEREFERENCE_IN_STRUCTURE, ele, retData, structItem);
            structItem->appendChild(item);
            itemSize += getLenByType(ele->type);
            break;
        }
        case VECTOR:
        {
            FieldItem *item = new FieldItem(SomeipItemType::VECTOR_IN_STRUCTURE, ele, VECTOR, structItem);
            structItem->appendChild(item);
            itemSize += expandVectorExt(item, rawData, errorFlag);
            itemSize += 4;
            break;
        }
        case ARRAY:
        {
            FieldItem *item = new FieldItem(SomeipItemType::ARRAY_IN_STRUCTURE, ele, ARRAY, structItem);
            structItem->appendChild(item);
            itemSize += expandArrayExt(item, rawData, errorFlag);
            itemSize += 4;
            break;
        }
        case STRUCTURE:
        {
            FieldItem *item = new FieldItem(SomeipItemType::STRUCTURE_IN_STRUCTURE, ele, STRUCTURE, structItem);
            structItem->appendChild(item);
            itemSize += expandStructureExt(item, rawData, errorFlag);
            itemSize += 4;
            break;
        }
        case STRING:
        {
            FieldRawDataType retData;
            bool flag = setStringData(rawData, retData);
            if(!flag)
            {
                errorFlag = true;
                return 0;
            }
            FieldItem *itemString = new FieldItem(SomeipItemType::STRING_IN_STRUCTURE, ele, retData, structItem);
            structItem->appendChild(itemString);
            itemSize += retData.size();
            break;
        }
        default:
            break;
        }
    }
    return itemSize;
}

void FieldModel::expandArray(FieldItem *arrayItem)
{
    auto arrayCpp = arrayItem->getCppStructure();
    if(arrayCpp == nullptr) return;
    auto arrayItems = arrayCpp->subElements;
    FieldItem *itemEle1dx = new FieldItem(SomeipItemType::ARRAY_ELE1, arrayCpp, ARRAY, arrayItem);
    arrayItem->appendChild(itemEle1dx);
    for(auto &arrayItem : *arrayItems)
    {
        auto cagry = arrayItem->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            FieldItem *itemTpRf = new FieldItem(SomeipItemType::TYPEREFERENCE_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            break;
        }
        case VECTOR:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::VECTOR_IN_ARRAY, arrayItem, VECTOR, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandVector(itemVec);
            break;
        }
        case STRUCTURE:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::STRUCTURE_IN_ARRAY, arrayItem, STRUCTURE, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandStructure(itemVec);
            break;
        }
        case ARRAY:
        {
            FieldItem *itemArray = new FieldItem(SomeipItemType::ARRAY_IN_ARRAY, arrayItem, ARRAY, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            expandArray(itemArray);
            break;
        }
        case STRING:
        {
            FieldItem *itemStr = new FieldItem(SomeipItemType::STRING_IN_ARRAY, arrayItem, STRING, itemEle1dx);
            itemEle1dx->appendChild(itemStr);
            break;
        }
        default:
            break;
        }
    }
}

int FieldModel::expandArrayExt(FieldItem *arrayItem, FieldRawDataType &rawData, bool &errorFlag)
{
    int arsize = getTypeSize(rawData);
    auto cppStructure = arrayItem->getCppStructure();
    if(arsize == -1 || cppStructure == nullptr)
    {
        errorFlag = true;
        return 0;
    }
    auto arrayItems = cppStructure->subElements;
    FieldItem *itemEle1dx = new FieldItem(SomeipItemType::ARRAY_ELE1, cppStructure, ARRAY, arrayItem);
    arrayItem->appendChild(itemEle1dx);
    int itemSize = 0;
    for(auto &arrayItem : *arrayItems)

    {
        auto cagry = arrayItem->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            FieldRawDataType retData;
            bool flag = setTypeReferenceData(arrayItem, rawData, retData);
            if(!flag)
            {
                errorFlag = true;
                return 0;
            }
            FieldItem *itemTpRf = new FieldItem(SomeipItemType::TYPEREFERENCE_IN_ARRAY, arrayItem, retData, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            itemSize += getLenByType(arrayItem->type);
            break;
        }
        case VECTOR:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::VECTOR_IN_ARRAY, arrayItem, VECTOR, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandVectorExt(itemVec, rawData, errorFlag);
            itemSize += 4;
            break;
        }
        case STRUCTURE:
        {
            FieldItem *itemVec = new FieldItem(SomeipItemType::STRUCTURE_IN_ARRAY, arrayItem, STRUCTURE, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandStructureExt(itemVec, rawData, errorFlag);
            itemSize += 4;
            break;
        }
        case ARRAY:
        {
            FieldItem *itemArray = new FieldItem(SomeipItemType::ARRAY_IN_ARRAY, arrayItem, ARRAY, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            itemSize += expandArrayExt(itemArray, rawData, errorFlag);
            itemSize += 4;
            break;
        }
        case STRING:
        {
            FieldRawDataType retData;
            bool flag = setStringData(rawData, retData);
            if(!flag)
            {
                errorFlag = true;
                return 0;
            }
            FieldItem *itemString = new FieldItem(SomeipItemType::STRING_IN_ARRAY, arrayItem, retData, itemEle1dx);
            itemEle1dx->appendChild(itemString);
            itemSize += retData.size();
        }
        default:
            break;
        }
    }
    return itemSize;
}

int FieldModel::getLenByType(Type type)
{
    switch (type)
    {
    case bool_type:
    case uint8_t_type:
    case int8_t_type:
    {
        return 1;
    }
    case uint16_t_type:
    case int16_t_type:
    {
        return 2;
    }
    case uint32_t_type:
    case int32_t_type:
    {
        return 4;
    }
    case uint64_t_type:
    case int64_t_type:
    {
        return 8;
    }
    case float_type:
    {
        return 4;
    }
    case double_type:
    {
        return 8;
    }
    default:
        return 0;
    }
}

bool FieldModel::setTypeReferenceData(std::shared_ptr<Cpp> cpp, FieldRawDataType &rawData, FieldRawDataType &retData)
{
    auto type = cpp->type;
    auto compumethod=cpp->computhed;
    if(!compumethod)
        return false;
    switch (type)
    {
    case bool_type:
    {
        retData.resize(1);
        if(rawData.size()<1)
            return false;
        bool phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+1);
        SomeIPElement element(bool_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        bool rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    case uint8_t_type:
    {
        retData.resize(1);
        if(rawData.size()<1)
            return false;
        uint8_t phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+1);
        SomeIPElement element(uint8_t_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        uint8_t rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    case int8_t_type:
    {
        retData.resize(1);
        if(rawData.size()<1)
            return false;
        int8_t phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+1);
        SomeIPElement element(int8_t_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        int8_t rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    case uint16_t_type:
    {
        retData.resize(2);
        if(rawData.size()<2)
            return false;
        uint16_t phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+2);
        SomeIPElement element(uint16_t_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        uint16_t rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    case int16_t_type:
    {
        retData.resize(2);
        if(rawData.size()<2)
            return false;
        int16_t phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+2);
        SomeIPElement element(int16_t_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        int16_t rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    case uint32_t_type:
    {
        retData.resize(4);
        if(rawData.size()<4)
            return false;
        uint32_t phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+4);
        SomeIPElement element(uint32_t_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        uint32_t rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    case int32_t_type:
    {
        retData.resize(4);
        if(rawData.size()<4)
            return false;
        int32_t phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+4);
        SomeIPElement element(int32_t_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        int32_t rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    case uint64_t_type:
    {
        retData.resize(8);
        if(rawData.size()<8)
            return false;
        uint64_t phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+8);
        SomeIPElement element(uint64_t_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        uint64_t rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    case int64_t_type:
    {
        retData.resize(8);
        if(rawData.size()<8)
            return false;
        int64_t phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+8);
        SomeIPElement element(int64_t_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        int64_t rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    case float_type:
    {
        retData.resize(4);
        if(rawData.size()<4)
            return false;
        float phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+4);
        SomeIPElement element(float_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        float rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    case double_type:
    {
        retData.resize(8);
        if(rawData.size()<8)
            return false;
        double phyvalue;
        memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
        rawData.erase(rawData.begin(),rawData.begin()+8);
        SomeIPElement element(double_type,phyvalue);
        compumethod->convertPhysicalToRaw(element);
        double rawvalue=getVariantValue(element.getValue());
        memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
        break;
    }
    default:
    {
        return false;
        break;
    }
    }
    return true;
}

bool FieldModel::setStringData(FieldRawDataType &rawData, FieldRawDataType &retData)
{
    if(rawData.size() < 4) return false;
    FieldRawDataType strSizeData;
    strSizeData.resize(4);
    memcpy(strSizeData.data(), rawData.data(), sizeof(int));
    strSizeData = convertToLittleEndian(strSizeData);
    int strSize = 0;
    memcpy(&strSize, strSizeData.data(), sizeof(int));
    rawData.erase(rawData.begin(), rawData.begin() + 4);
    if(int(rawData.size()) < strSize) return false;
    retData.resize(strSize);
    memcpy(retData.data(), rawData.data(), strSize);
    rawData.erase(rawData.begin(), rawData.begin() + strSize);
    return true;
}

int FieldModel::getTypeSize(FieldRawDataType &rawData)
{
    int retSize;
    FieldRawDataType tmpData;
    tmpData.resize(4);
    if(rawData.size() < 4) return -1;
    memcpy(tmpData.data(), rawData.data(), sizeof(int));
    tmpData = convertToBigEndian(tmpData);
    memcpy(&retSize, tmpData.data(), sizeof(int));
    rawData.erase(rawData.begin(), rawData.begin() + 4);
    return retSize;
}

void FieldModel::makePanelSomeIpMessgaeItem(const QString &fileName, const QString &InstanceName)
{
    bool errorFlag = false;
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, InstanceName);
    auto interfaceItem = new FieldItem(SomeipItemType::INSTANCE_ROOT, interface, p_RootItem);
    p_RootItem->appendChild(interfaceItem);
    if(interface == nullptr) return;
    auto fields = interface->field;
    for(auto &field : *fields)
    {
        FieldItem *fieldItem = new FieldItem(SomeipItemType::FIELD_ROOT, field, interfaceItem);
        interfaceItem->appendChild(fieldItem);
        FieldValue fieldValue;
        auto ret = SomeIpManager::Instance()->readFieldValue(interface->serviceInterfaceId, field->shortName.data(), &fieldValue);
        auto cpp = field->Cpp;
        auto category = cpp->categry;
        if(!ret)
        {
            FieldRawDataType rawData;
            rawData.resize(fieldValue.len);
            memcpy(rawData.data(), fieldValue.value, fieldValue.len);
            switch (category)
            {
            case TYPE_REFERENCE:
            {
                FieldRawDataType retData;
                bool flag = setTypeReferenceData(cpp, rawData, retData);
                if(flag)
                {
                    errorFlag = true;
                    return;
                }
                fieldItem->appendChild(new FieldItem(TYPEREFERENCE_ROOT, cpp, field, retData, fieldItem));
                break;
            }
            case VECTOR:
            {
                auto vectorItem = new FieldItem(VECTOR_ROOT, cpp, field, fieldItem);
                expandVectorExt(vectorItem, rawData, errorFlag);
                fieldItem->appendChild(vectorItem);
                break;
            }
            case STRUCTURE:
            {
                auto structItem = new FieldItem(STRUCTURE_ROOT, cpp, category, field, fieldItem);
                expandStructureExt(structItem, rawData, errorFlag);
                fieldItem->appendChild(structItem);
                break;
            }
            case ARRAY:
            {
                auto arrayItem = new FieldItem(ARRAY_ROOT, cpp, category, field, fieldItem);
                expandStructureExt(arrayItem, rawData, errorFlag);
                fieldItem->appendChild(arrayItem);
                break;
            }
            case STRING:
            {
                auto stringItem = new FieldItem(STRING_ROOT, cpp, category, field, fieldItem);
                expandStructureExt(stringItem, rawData, errorFlag);
                fieldItem->appendChild(stringItem);
                break;
            }
            default:
                break;
            }
        }
        else
        {
            switch (category)
            {
            case TYPE_REFERENCE:
            {
                fieldItem->appendChild(new FieldItem(TYPEREFERENCE_ROOT, cpp, field, fieldItem));
                break;
            }
            case VECTOR:
            {
                auto vectItem = new FieldItem(VECTOR_ROOT, cpp, category, field, fieldItem);
                fieldItem->appendChild(vectItem);
                expandVector(vectItem);
                break;
            }
            case STRUCTURE:
            {
                auto structItem = new FieldItem(STRUCTURE_ROOT, cpp, category, field, fieldItem);
                fieldItem->appendChild(structItem);
                expandVector(structItem);
                break;
            }
            case ARRAY:
            {
                auto arrayItem = new FieldItem(ARRAY_ROOT, cpp, category, field, fieldItem);
                fieldItem->appendChild(arrayItem);
                expandArray(arrayItem);
                break;
            }
            case STRING:
            {
                fieldItem->appendChild(new FieldItem(STRING_ROOT, cpp, category, field, fieldItem));
                break;
            }
            default:
                break;
            }
        }

    }
}

void FieldModel::updateUi()
{
    beginResetModel();
    endResetModel();
}
