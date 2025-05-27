#include "methodmodel.h"

MethodModel::MethodModel(QTreeView *view, QObject *parent)
    : QAbstractItemModel(parent)
    , m_view(view)
{
    m_headerList << "Name" << "Direction";
    p_RootItem = new MethodItem(SomeipItemType::TREE_ROOT, nullptr);
}

QVariant MethodModel::headerData(int section, Qt::Orientation orientation, int role) const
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

QVariant MethodModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    MethodItem *item = static_cast<MethodItem*>(index.internalPointer());
    if (role == Qt::DisplayRole)
    {
        const int col = index.column();
        return item->data(col);
    }
    return QVariant();
}

bool MethodModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || role != Qt::EditRole) return false;
    MethodItem *item = static_cast<MethodItem*>(index.internalPointer());
    if (!item)
        return false;
    if(item->getItemType() == VECTOR_ELE1 && index.column() == 1)
    {
        item->setData(index.column(), value);
        resetItemChilds(index, item->getCppPtr()->vectorSize);
        emit updateVectorData();
        return true;
    }
    if (index.column () != 1 || item->childCount () != 0)
        return false;
    item->setData (index.column (), value);
    emit dataChanged (index, index);
    return true;
}

QModelIndex MethodModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();
    MethodItem *parentItem;
    if (!parent.isValid())
        parentItem = p_RootItem;
    else
        parentItem = static_cast<MethodItem*>(parent.internalPointer());
    MethodItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

QModelIndex MethodModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    MethodItem *childItem = static_cast<MethodItem*>(index.internalPointer());
    MethodItem *parentItem = childItem->parentItem();

    if (parentItem == p_RootItem || parentItem == nullptr)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int MethodModel::rowCount(const QModelIndex &parent) const
{
    MethodItem *parentItem;
    if (parent.column() > 0)
        return 0;
    if (!parent.isValid())
        parentItem = p_RootItem;
    else
        parentItem = static_cast<MethodItem*>(parent.internalPointer());
    return parentItem->childCount();
}

int MethodModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_headerList.size();
}

bool MethodModel::hasChildren(const QModelIndex &parent) const
{
    if(!parent.isValid()) return true;

    MethodItem *item = static_cast<MethodItem*>(parent.internalPointer());
    return item->childCount() > 0;
}

Qt::ItemFlags MethodModel::flags(const QModelIndex &index) const
{
    Qt::ItemFlags defaultFlags = QAbstractItemModel::flags(index);
    int column = index.column();
    if(column == 1 && !hasChildren(index)) return defaultFlags | Qt::ItemIsEditable;
    return defaultFlags & ~Qt::ItemIsEditable;
}

void MethodModel::resetItemChilds(const QModelIndex &index, int count)
{
    MethodItem *item = static_cast<MethodItem*>(index.internalPointer());
    auto vectorEleCpp = item->getCppPtr();
    auto templateVectorEle = vectorEleCpp->elementTemplate;
    auto cppType = item->getCppPtr();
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
               MethodItem *newItem = new MethodItem(SomeipItemType::TYPEREFERENCE_IN_VECTOR, newVectorEle, item);
               item->appendChild(newItem);
               break;
            }
            case VECTOR:
            {
                MethodItem *newItem = new MethodItem(SomeipItemType::VECTOR_IN_VECTOR, newVectorEle, item);
                item->appendChild(newItem);
                expandMethodVectorItem(newItem);
                break;
            }
            case STRUCTURE:
            {
                MethodItem *newItem = new MethodItem(SomeipItemType::STRUCTURE_IN_VECTOR, newVectorEle, item);
                item->appendChild(newItem);
                expandMethodStructureItem(newItem);
                break;
            }
            case ARRAY:
            {
                MethodItem *newItem = new MethodItem(SomeipItemType::ARRAY_IN_VECTOR, newVectorEle, item);
                item->appendChild(newItem);
                expandMethodArrayItem(newItem);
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

void MethodModel::setViewColumnWidth()
{
    for(int i = 0; i < m_headerList.size(); ++i)
    {
        p_TreeView->setColumnWidth(i,80);
    }
}

void MethodModel::appendData(const std::shared_ptr<MethodInfo> &methodInfo)
{
    p_RootItem->appendChild(new MethodItem(SomeipItemType::METHOD_NAME, methodInfo, p_RootItem));
}

void MethodModel::removeAllData()
{
    beginResetModel();
    p_RootItem->removeChilds();
    endResetModel();
}

void MethodModel::expanded(const QModelIndex &index)
{
    MethodItem *curItem = static_cast<MethodItem*>(index.internalPointer());
    if(curItem->childCount() != 0) return;
    auto methodInfoPtr = curItem->getMethodInfoPtr();
    if(methodInfoPtr == nullptr) return;
    auto argumentPtr = methodInfoPtr->ArgumentData;
    if(argumentPtr == nullptr) return;
    beginInsertRows(index, 0, 0);
    for(auto &argument : *argumentPtr)
    {
        auto direction = argument->direction;
        MethodItem *argItem = nullptr;
        if(direction == "IN")
        {
            argItem = new MethodItem(SomeipItemType::METHOD_ARGUMENT_IN, argument->cpp, argument->shortName.data(), curItem);
        }
        else if(direction == "OUT")
        {
            argItem = new MethodItem(SomeipItemType::METHOD_ARGUMENT_OUT, argument->cpp, argument->shortName.data(), curItem);
            curItem->appendChild(argItem);
            continue;
        }
        if(argItem != nullptr)
        {
            curItem->appendChild(argItem);
        }
        auto cpp = argument->cpp;
        switch (cpp->categry)
        {
        case TYPE_REFERENCE:
        {
            MethodItem *argCppItem = new MethodItem(SomeipItemType::TYPEREFERENCE_ROOT, cpp, argItem);
            argItem->appendChild(argCppItem);
            break;
        }
        case VECTOR:
        {
            expandMethodVectorItem(argItem);
            break;
        }
        case ARRAY:
        {
            expandMethodArrayItem(argItem);
            break;
        }
        case STRUCTURE:
        {
            expandMethodStructureItem(argItem);
            break;
        }
        default:
        {
            break;
        }
        }
    }
    endInsertRows();
}

void MethodModel::expanded(const QModelIndex &index, FieldRawDataType &rawData)
{
    MethodItem *curItem = static_cast<MethodItem*>(index.internalPointer());
    if(curItem->childCount() != 0) return;
    auto methodInfoPtr = curItem->getMethodInfoPtr();
    if(methodInfoPtr == nullptr) return;
    auto argumentPtr = methodInfoPtr->ArgumentData;
    if(argumentPtr == nullptr) return;
    beginInsertRows(index, 0, 0);
    for(auto &argument : *argumentPtr)
    {
        auto direction = argument->direction;
        MethodItem *argItem = nullptr;
        if(direction == "IN")
        {
            argItem = new MethodItem(SomeipItemType::METHOD_ARGUMENT_IN, argument->cpp, argument->shortName.data(), curItem);
        }
        else if(direction == "OUT")
        {
            argItem = new MethodItem(SomeipItemType::METHOD_ARGUMENT_OUT, argument->cpp, argument->shortName.data(), curItem);
            curItem->appendChild(argItem);
            continue;
        }
        if(argItem != nullptr)
        {
            curItem->appendChild(argItem);
        }
        auto cpp = argument->cpp;
        switch (cpp->categry)
        {
        case TYPE_REFERENCE:
        {
            FieldRawDataType tmpData;
            if(setTypeReferenceData(cpp, tmpData, rawData))
            {
                MethodItem *argCppItem = new MethodItem(SomeipItemType::TYPEREFERENCE_ROOT, cpp, rawData, argItem);
                argItem->appendChild(argCppItem);
            }
            else
            {
                return;
            }
            break;
        }
        case VECTOR:
        {
            expandMethodVectorItem(argItem);
            break;
        }
        case ARRAY:
        {
            expandMethodArrayItem(argItem);
            break;
        }
        case STRUCTURE:
        {
            expandMethodStructureItem(argItem);
            break;
        }
        default:
        {
            break;
        }
        }
    }
    endInsertRows();
}

void MethodModel::expandAllItems()
{
    int rowCount = this->rowCount();
    QModelIndex index = this->index(0, 0);
    for(int row = 0; row < rowCount; ++row)
    {
        QModelIndex Index = index.sibling(row,0);
        if (Index.isValid()) // 如果父项无效，即没有父项
        {
            expanded(Index); // 展开该行
            this->updateUi();
            rowCount = this->rowCount(); // 重新获取 rowCount
        }
    }
}

void MethodModel::expandAllItemsExt(FieldRawDataType &rawData)
{
    int rowCount = this->rowCount();
    QModelIndex index = this->index(0, 0);
    for(int row = 0; row < rowCount; ++row)
    {
        QModelIndex Index = index.sibling(row,0);
        if (Index.isValid()) // 如果父项无效，即没有父项
        {
            expanded(Index, rawData); // 展开该行
            this->updateUi();
            rowCount = this->rowCount(); // 重新获取 rowCount
        }
    }
}

void MethodModel::updateUi()
{

}

void MethodModel::expandMethodArgumentItem(MethodItem *argumentItem)
{
    auto argumentCpp = argumentItem->getCppPtr();
    if(argumentCpp == nullptr) return;
    auto arguCategory = argumentCpp->categry;
    switch (arguCategory)
    {
    case VECTOR:
    {
        expandMethodVectorItem(argumentItem);
        break;
    }
    case STRUCTURE:
    {
        expandMethodStructureItem(argumentItem);
        break;
    }
    case ARRAY:
    {
        expandMethodArrayItem(argumentItem);
        break;
    }
    default:
        break;
    }
}

void MethodModel::expandMethodVectorItem(MethodItem *methodItem)
{
    auto vectorCpp = methodItem->getCppPtr();
    if(vectorCpp == nullptr) return;
    auto vectorItems = vectorCpp->subElements;
    MethodItem *itemEle1dx = new MethodItem(SomeipItemType::VECTOR_ELE1, vectorCpp, methodItem);
    methodItem->appendChild(itemEle1dx);
    for(auto &vectorItem : *vectorItems)
    {
        auto cagry = vectorItem->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            MethodItem *itemTpRf = new MethodItem(SomeipItemType::TYPEREFERENCE_IN_VECTOR, vectorItem, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            break;
        }
        case VECTOR:
        {
            MethodItem *itemVec = new MethodItem(SomeipItemType::VECTOR_IN_VECTOR, vectorItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandMethodVectorItem(itemVec);
            break;
        }
        case STRUCTURE:
        {
            MethodItem *itemVec = new MethodItem(SomeipItemType::STRUCTURE_IN_VECTOR, vectorItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandMethodStructureItem(itemVec);
            break;
        }
        case ARRAY:
        {
            MethodItem *itemArray = new MethodItem(SomeipItemType::ARRAY_IN_VECTOR, vectorItem, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            expandMethodArrayItem(itemArray);
            break;
        }
        case STRING:
        {
            MethodItem *itemStr = new MethodItem(SomeipItemType::STRING_IN_VECTOR, vectorItem, itemEle1dx);
            itemEle1dx->appendChild(itemStr);
            break;
        }
        default:
            break;
        }
    }
}

int MethodModel::expandMethodVectorItemExt(MethodItem *methodItem, FieldRawDataType &rawData)
{
    int vectorSize = 0, itemSize = 0;
    if(!parseDataSize(rawData, vectorSize)) return -1;
    auto vectorCpp = methodItem->getCppPtr();
    if(vectorCpp == nullptr) return -1;
    auto vectorItems = vectorCpp->subElements;
    auto vecTemplate = vectorCpp->elementTemplate;
    MethodItem *itemEle1dx = new MethodItem(SomeipItemType::VECTOR_ELE1, vectorCpp, methodItem);
    methodItem->appendChild(itemEle1dx);
    for(int i = 0; i < vectorSize; i++)
    {
        if(itemSize == vectorSize) break;
        if(itemSize > vectorSize)
        {
            return -1;
        }
        if(rawData.size() == 0) break;
        auto cagry = vecTemplate->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            FieldRawDataType retData;
            bool flag = setTypeReferenceData(vecTemplate, rawData, retData);
            if(!flag)
            {
                return -1;
            }
            MethodItem *itemTpRf = new MethodItem(SomeipItemType::TYPEREFERENCE_IN_VECTOR, vecTemplate, retData, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            itemSize += getLenByType(vecTemplate->type);
            break;
        }
        case VECTOR:
        {
            MethodItem *itemVec = new MethodItem(SomeipItemType::VECTOR_IN_VECTOR, vecTemplate, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandMethodVectorItemExt(itemVec, rawData);
            itemSize += 4;
            break;
        }
        case STRUCTURE:
        {
            MethodItem *itemVec = new MethodItem(SomeipItemType::STRUCTURE_IN_VECTOR, vecTemplate, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandMethodStructureItemExt(itemVec,rawData);
            itemSize += 4;
            break;
        }
        case ARRAY:
        {
            MethodItem *itemArray = new MethodItem(SomeipItemType::ARRAY_IN_VECTOR, vecTemplate, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            itemSize += expandMethodArrayItemExt(itemArray, rawData);
            itemSize += 4;
            break;
        }
        case STRING:
        {
            FieldRawDataType retData;
//            bool flag = setStringData(rawData, retData);
//            if(!flag)
//            {
//                errorFlag = true;
//                return 0;
//            }
//            FieldItem *itemString = new FieldItem(SomeipItemType::STRING_IN_VECTOR, templateVectorEle, retData, itemEle1dx);
//            itemEle1dx->appendChild(itemString);
//            itemSize += retData.size();
            break;
        }
        default:
            break;
        }
        auto newVectorEle = std::shared_ptr<Cpp>(vecTemplate);
        vectorItems->push_back(newVectorEle);
    }
    return itemSize;
}

void MethodModel::expandMethodStructureItem(MethodItem *methodItem)
{
    std::shared_ptr<Cpp> structureCpp = methodItem->getCppPtr();
    if(structureCpp == nullptr) return;
    auto structureEles = structureCpp->subElements;
    for(auto &structureEle : *structureEles)
    {
        auto childCag = structureEle->categry;
        switch (childCag)
        {
        case TYPE_REFERENCE:
        {
            MethodItem *item = new MethodItem(SomeipItemType::TYPEREFERENCE_IN_STRUCTURE, structureEle, methodItem);
            methodItem->appendChild(item);
            break;
        }
        case VECTOR:
        {
            MethodItem *item = new MethodItem(SomeipItemType::VECTOR_IN_STRUCTURE, structureEle, methodItem);
            methodItem->appendChild(item);
            expandMethodVectorItem(item);
            break;
        }
        case ARRAY:
        {
            MethodItem *item = new MethodItem(SomeipItemType::ARRAY_IN_STRUCTURE, structureEle, methodItem);
            methodItem->appendChild(item);
            expandMethodArrayItem(item);
            break;
        }
        case STRUCTURE:
        {
            MethodItem *item = new MethodItem(SomeipItemType::STRUCTURE_IN_STRUCTURE, structureEle, methodItem);
            methodItem->appendChild(item);
            expandMethodStructureItem(item);
            break;
        }
        case STRING:
        {
            MethodItem *item = new MethodItem(SomeipItemType::STRING_IN_STRUCTURE, structureEle, methodItem);
            methodItem->appendChild(item);
            break;
        }
        default:
            break;
        }
    }
}

int MethodModel::expandMethodStructureItemExt(MethodItem *methodItem, FieldRawDataType &rawData)
{
    int structSize = 0, itemSize = 0;
    if(!parseDataSize(rawData, structSize)) return -1;
    auto structCpp = methodItem->getCppPtr();
    if(structSize == -1 || structCpp == nullptr)
    {
        return -1;
    }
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
            if(!flag) return -1;
            MethodItem *item = new MethodItem(SomeipItemType::TYPEREFERENCE_IN_STRUCTURE, ele, retData, methodItem);
            methodItem->appendChild(item);
            itemSize += getLenByType(ele->type);
            break;
        }
        case VECTOR:
        {
            MethodItem *item = new MethodItem(SomeipItemType::VECTOR_IN_STRUCTURE, ele, methodItem);
            methodItem->appendChild(item);
            itemSize += expandMethodVectorItemExt(item, rawData);
            itemSize += 4;
            break;
        }
        case ARRAY:
        {
            MethodItem *item = new MethodItem(SomeipItemType::ARRAY_IN_STRUCTURE, ele, methodItem);
            methodItem->appendChild(item);
            itemSize += expandMethodArrayItemExt(item, rawData);
            itemSize += 4;
            break;
        }
        case STRUCTURE:
        {
            MethodItem *item = new MethodItem(SomeipItemType::STRUCTURE_IN_STRUCTURE, ele, methodItem);
            methodItem->appendChild(item);
            itemSize += expandMethodStructureItemExt(item, rawData);
            itemSize += 4;
            break;
        }
        case STRING:
        {
            FieldRawDataType retData;

            itemSize += retData.size();
            break;
        }
        default:
            break;
        }
    }
    return itemSize;
}

void MethodModel::expandMethodArrayItem(MethodItem *methodItem)
{
    auto arrayCpp = methodItem->getCppPtr();
    if(arrayCpp == nullptr) return;
    auto arrayItems = arrayCpp->subElements;
    MethodItem *itemEle1dx = new MethodItem(SomeipItemType::ARRAY_ELE1, arrayCpp, methodItem);
    methodItem->appendChild(itemEle1dx);
    for(auto &arrayItem : *arrayItems)
    {
        auto cagry = arrayItem->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            MethodItem *itemTpRf = new MethodItem(SomeipItemType::TYPEREFERENCE_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            break;
        }
        case VECTOR:
        {
            MethodItem *itemVec = new MethodItem(SomeipItemType::VECTOR_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandMethodVectorItem(itemVec);
            break;
        }
        case STRUCTURE:
        {
            MethodItem *itemVec = new MethodItem(SomeipItemType::STRUCTURE_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandMethodStructureItem(itemVec);
            break;
        }
        case ARRAY:
        {
            MethodItem *itemArray = new MethodItem(SomeipItemType::ARRAY_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            expandMethodArrayItem(itemArray);
            break;
        }
        case STRING:
        {
            MethodItem *itemStr = new MethodItem(SomeipItemType::STRING_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemStr);
            break;
        }
        default:
            break;
        }
    }
}

int MethodModel::expandMethodArrayItemExt(MethodItem *methodItem, FieldRawDataType &rawData)
{
    int arsize = 0;
    if(!parseDataSize(rawData, arsize)) return -1;
    auto cppArray = methodItem->getCppPtr();
    if(cppArray == nullptr) return -1;
    auto arrayItems = cppArray->subElements;
    MethodItem *itemEle1dx = new MethodItem(SomeipItemType::ARRAY_ELE1, cppArray, methodItem);
    methodItem->appendChild(itemEle1dx);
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
            if(!flag) return -1;
            MethodItem *itemTpRf = new MethodItem(SomeipItemType::TYPEREFERENCE_IN_ARRAY, arrayItem, retData, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            itemSize += getLenByType(arrayItem->type);
            break;
        }
        case VECTOR:
        {
            MethodItem *itemVec = new MethodItem(SomeipItemType::VECTOR_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandMethodVectorItemExt(itemVec, rawData);
            itemSize += 4;
            break;
        }
        case STRUCTURE:
        {
            MethodItem *itemVec = new MethodItem(SomeipItemType::STRUCTURE_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandMethodStructureItemExt(itemVec, rawData);
            itemSize += 4;
            break;
        }
        case ARRAY:
        {
            MethodItem *itemArray = new MethodItem(SomeipItemType::ARRAY_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            itemSize += expandMethodArrayItemExt(itemArray, rawData);
            itemSize += 4;
            break;
        }
        case STRING:
        {
            FieldRawDataType retData;
            itemSize += retData.size();
        }
        default:
            break;
        }
    }
    return itemSize;
}

bool MethodModel::parseDataSize(FieldRawDataType &rawData, int &size)
{
    FieldRawDataType tmpData;
    tmpData.resize(4);
    if(rawData.size() < 4) return false;
    memcpy(tmpData.data(), rawData.data(), sizeof(int));
    tmpData = convertToBigEndian(tmpData);
    memcpy(&size, tmpData.data(), sizeof(int));
    rawData.erase(rawData.begin(), rawData.begin() + 4);
    return true;
}

int MethodModel::getLenByType(Type type)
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

bool MethodModel::setTypeReferenceData(std::shared_ptr<Cpp> cpp, FieldRawDataType &rawData, FieldRawDataType &retData)
{
    auto type = cpp->type;
    switch (type)
    {
    case bool_type:
    {
        retData.resize(1);
        if(rawData.size() < 1) return false;
        memcpy(retData.data(), rawData.data(), sizeof(bool));
        rawData.erase(rawData.begin(), rawData.begin() + 1);
        break;
    }
    case uint8_t_type:
    {
        retData.resize(1);
        if(rawData.size() < 1) return false;
        memcpy(retData.data(), rawData.data(), sizeof(uint8_t));
        rawData.erase(rawData.begin(), rawData.begin() + 1);
        break;
    }
    case int8_t_type:
    {
        retData.resize(1);
        if(rawData.size() < 1) return false;
        memcpy(retData.data(), rawData.data(), sizeof(int8_t));
        rawData.erase(rawData.begin(), rawData.begin() + 1);
        break;
    }
    case uint16_t_type:
    {
        retData.resize(2);
        if(rawData.size() < 2) return false;
        memcpy(retData.data(), rawData.data(), sizeof(uint16_t));
        rawData.erase(rawData.begin(), rawData.begin() + 2);
        break;
    }
    case int16_t_type:
    {
        retData.resize(2);
        if(rawData.size() < 2) return false;
        memcpy(retData.data(), rawData.data(), sizeof(int16_t));
        rawData.erase(rawData.begin(), rawData.begin() + 2);
        break;
    }
    case uint32_t_type:
    {
        retData.resize(4);
        if(rawData.size() < 4) return false;
        memcpy(retData.data(), rawData.data(), sizeof(uint32_t));
        rawData.erase(rawData.begin(), rawData.begin() + 4);
        break;
    }
    case int32_t_type:
    {
        retData.resize(4);
        if(rawData.size() < 4) return false;
        memcpy(retData.data(), rawData.data(), sizeof(int32_t));
        rawData.erase(rawData.begin(), rawData.begin() + 4);
        break;
    }
    case uint64_t_type:
    {
        retData.resize(8);
        if(rawData.size() < 8) return false;
        memcpy(retData.data(), rawData.data(), sizeof(uint64_t));
        rawData.erase(rawData.begin(), rawData.begin() + 8);
        break;
    }
    case int64_t_type:
    {
        retData.resize(8);
        if(rawData.size() < 8) return false;
        memcpy(retData.data(), rawData.data(), sizeof(int64_t));
        rawData.erase(rawData.begin(), rawData.begin() + 8);
        break;
    }
    case float_type:
    {
        retData.resize(sizeof(float));
        if(rawData.size() < sizeof(float)) return false;
        memcpy(retData.data(), rawData.data(), sizeof(float));
        rawData.erase(rawData.begin(), rawData.begin() + 4);
        break;
    }
    case double_type:
    {
        retData.resize(sizeof(double));
        if(rawData.size() < sizeof(double)) return false;
        memcpy(retData.data(), rawData.data(), sizeof(double));
        rawData.erase(rawData.begin(), rawData.begin() + 8);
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
