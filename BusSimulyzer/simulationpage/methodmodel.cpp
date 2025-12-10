#include "methodmodel.h"

#include "someiphelp.h"

bool hasSameNodeInParentPath(const MethodItem* node, const MethodItem* targetNode)
{
    const MethodItem* current = node->parentItem();
    while (current != nullptr)
    {
        if (current == targetNode)
        {
            return true;
        }
        current = current->parentItem();
    }
    return false;
}

int byteArrayToInt(const FieldRawDataType& byteArray)
{
    if (byteArray.size()<4)
        return -1;
    FieldRawDataType tmpByteArray(byteArray.begin(),byteArray.begin()+4);
    uint32_t val=0;
    for (size_t i=0;i<tmpByteArray.size();++i)
    {
        val=(val<<8)|(static_cast<uint8_t>(tmpByteArray[i])&0xFF);
    }
    return static_cast<int>(val);
}

MethodModel::MethodModel(QTreeView *view, QObject *parent)
    : QAbstractItemModel(parent)
    , m_view(view)
{
    m_headerList << "Name" << "Direction";
    p_RootItem = new MethodItem(EthernetEcuSimulationItemType::TREE_ROOT, nullptr);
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
    MethodItem *item = static_cast<MethodItem*>(index.internalPointer());
    if(m_editEnable == false)
    {
        return defaultFlags & ~Qt::ItemIsEditable;
    }
    int column = index.column();
    if(column == 1 && (!hasChildren(index)||item->getItemType()==VECTOR_ELE1)) return defaultFlags | Qt::ItemIsEditable;
    bool editFlag = true;
    for(auto &argItemOut : m_argItemOutList)
    {
        if(hasSameNodeInParentPath(item, argItemOut))
        {
            editFlag = false;
        }
    }
    if(!editFlag) return defaultFlags & ~Qt::ItemIsEditable;
    return defaultFlags;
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
               MethodItem *newItem = new MethodItem(EthernetEcuSimulationItemType::TYPEREFERENCE_IN_VECTOR, newVectorEle, item);
               item->appendChild(newItem);
               break;
            }
            case VECTOR:
            {
                MethodItem *newItem = new MethodItem(EthernetEcuSimulationItemType::VECTOR_IN_VECTOR, newVectorEle, item);
                item->appendChild(newItem);
                expandMethodVectorItem(newItem);
                break;
            }
            case STRUCTURE:
            {
                MethodItem *newItem = new MethodItem(EthernetEcuSimulationItemType::STRUCTURE_IN_VECTOR, newVectorEle, item);
                item->appendChild(newItem);
                expandMethodStructureItem(newItem);
                break;
            }
            case ARRAY:
            {
                MethodItem *newItem = new MethodItem(EthernetEcuSimulationItemType::ARRAY_IN_VECTOR, newVectorEle, item);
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

void MethodModel::getParameterInData(FieldRawDataType &rawData)
{
    for(auto &argumentInItem : m_argItemInList)
    {
        FieldRawDataType tmpData;
        int childCount = argumentInItem->childCount();
        for(int i  = 0; i < childCount; i++)
        {
            argumentInItem->child(0)->getRawData(tmpData);
        }
        rawData.insert(rawData.end(), tmpData.begin(), tmpData.end());
    }
}

QList<FieldRawDataType> MethodModel::getParameterInDataList()
{
    QList<FieldRawDataType> retList;
    for(auto &argumentInItem : m_argItemInList)
    {
        FieldRawDataType tmpData;
        int childCount = argumentInItem->childCount();
        for(int i = 0; i < childCount; i++)
        {
            argumentInItem->child(0)->getRawData(tmpData);
        }
        retList.push_back(tmpData);
    }
    return retList;
}

void MethodModel::getParameterOutData(FieldRawDataType &rawData)
{
    for(auto &argumentOutItem : m_argItemOutList)
    {
        FieldRawDataType tmpData;
        argumentOutItem->getRawData(tmpData);
        rawData.insert(rawData.end(), rawData.begin(), rawData.end());
    }
}

void MethodModel::setEditEnable(bool editStatus)
{
    beginResetModel();
    m_editEnable = editStatus;
    endResetModel();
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
    auto methodItem = new MethodItem(EthernetEcuSimulationItemType::METHOD_NAME, methodInfo, p_RootItem);
    p_RootItem->appendChild(methodItem);
    auto argumentPtr = methodInfo->ArgumentData;

    for(auto &argument : argumentPtr)
    {
        auto direction = argument->direction;
        MethodItem *argItem = nullptr;
        if(direction == "IN")
        {
            argItem = new MethodItem(EthernetEcuSimulationItemType::METHOD_ARGUMENT_IN, argument->cpp, argument->shortName.data(), methodItem);
            m_argItemInList.push_back(argItem);
        }
        else if(direction == "OUT")
        {
            argItem = new MethodItem(EthernetEcuSimulationItemType::METHOD_ARGUMENT_OUT, argument->cpp, argument->shortName.data(), methodItem);
            m_argItemOutList.push_back(argItem);
        }
        methodItem->appendChild(argItem);
    }
}

void MethodModel::removeAllData()
{
    beginResetModel();
    p_RootItem->removeChilds();
    m_argItemInList.clear();
    m_argItemOutList.clear();
    endResetModel();
}

void MethodModel::fillInputNode()
{
    for(auto& argItem : std::as_const(m_argItemInList))
    {
        expandMethodArgumentItem(argItem);
    }
}

void MethodModel::fillInputNodeByData(FieldRawDataType &rawData)
{
    for(auto& argItem : m_argItemInList)
    {
        argItem->removeChilds();
        expandMethodArgumentItemExt(argItem, rawData);
    }
}

void MethodModel::fillOutputNodeByData(FieldRawDataType &rawData)
{
    for(auto& argItem : m_argItemOutList)
    {
        argItem->removeChilds();
        expandMethodArgumentItemExt(argItem, rawData);
    }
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
        auto vectorItem = new MethodItem(VECTOR_ROOT, argumentCpp, argumentItem);
        argumentItem->appendChild(vectorItem);
        expandMethodVectorItem(vectorItem);
        break;
    }
    case STRUCTURE:
    {
        auto structItem = new MethodItem(STRUCTURE_ROOT, argumentCpp, argumentItem);
        argumentItem->appendChild(structItem);
        expandMethodStructureItem(structItem);
        break;
    }
    case ARRAY:
    {
        auto arrayItem = new MethodItem(ARRAY_ROOT, argumentCpp, argumentItem);
        argumentItem->appendChild(arrayItem);
        expandMethodArrayItem(arrayItem);
        break;
    }
    case TYPE_REFERENCE:
    {
        MethodItem *argCppItem = new MethodItem(EthernetEcuSimulationItemType::TYPEREFERENCE_ROOT, argumentCpp, argumentItem);
        argumentItem->appendChild(argCppItem);
        break;
    }
    default:
        break;
    }
}

void MethodModel::expandMethodArgumentItemExt(MethodItem *argumentItem, FieldRawDataType &rawData)
{
    if(rawData.size()==0)
        return;
    auto argumentCpp = argumentItem->getCppPtr();
    if(argumentCpp == nullptr) return;
    auto arguCategory = argumentCpp->categry;
    switch (arguCategory)
    {
    case VECTOR:
    {
        auto vectorItem = new MethodItem(VECTOR_ROOT, argumentCpp, argumentItem);
        argumentItem->appendChild(vectorItem);
        expandMethodVectorItemExt(vectorItem, rawData);
        break;
    }
    case STRUCTURE:
    {
        auto structItem = new MethodItem(STRUCTURE_ROOT, argumentCpp, argumentItem);
        argumentItem->appendChild(structItem);
        expandMethodStructureItemExt(structItem, rawData);
        break;
    }
    case ARRAY:
    {
        auto arrayItem = new MethodItem(ARRAY_ROOT, argumentCpp, argumentItem);
        argumentItem->appendChild(arrayItem);
        expandMethodArrayItemExt(arrayItem, rawData);
        break;
    }
    case TYPE_REFERENCE:
    {
        FieldRawDataType tmpData;
        if(setTypeReferenceData(argumentCpp, rawData, tmpData))
        {
            MethodItem *argCppItem = new MethodItem(EthernetEcuSimulationItemType::TYPEREFERENCE_ROOT, argumentCpp, tmpData, argumentItem);
            argumentItem->appendChild(argCppItem);
        }

        break;
    }
    case STRING:
    {
        if(rawData.size() < 4)
            return;
        FieldRawDataType rawTmpData;
        rawTmpData.resize(rawData.size()-4);
        memcpy(rawTmpData.data(),rawData.data()+4,rawData.size()-4);
        argumentItem->appendChild(new MethodItem(STRING_ROOT, argumentCpp, rawTmpData, argumentItem));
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
    MethodItem *itemEle1dx = new MethodItem(EthernetEcuSimulationItemType::VECTOR_ELE1, vectorCpp, methodItem);
    methodItem->appendChild(itemEle1dx);
    for(auto &vectorItem : *vectorItems)
    {
        auto cagry = vectorItem->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            MethodItem *itemTpRf = new MethodItem(EthernetEcuSimulationItemType::TYPEREFERENCE_IN_VECTOR, vectorItem, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            break;
        }
        case VECTOR:
        {
            MethodItem *itemVec = new MethodItem(EthernetEcuSimulationItemType::VECTOR_IN_VECTOR, vectorItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandMethodVectorItem(itemVec);
            break;
        }
        case STRUCTURE:
        {
            MethodItem *itemVec = new MethodItem(EthernetEcuSimulationItemType::STRUCTURE_IN_VECTOR, vectorItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandMethodStructureItem(itemVec);
            break;
        }
        case ARRAY:
        {
            MethodItem *itemArray = new MethodItem(EthernetEcuSimulationItemType::ARRAY_IN_VECTOR, vectorItem, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            expandMethodArrayItem(itemArray);
            break;
        }
        case STRING:
        {
            MethodItem *itemStr = new MethodItem(EthernetEcuSimulationItemType::STRING_IN_VECTOR, vectorItem, itemEle1dx);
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
    vectorItems->clear();
    auto vecTemplate = vectorCpp->elementTemplate;
    MethodItem *itemEle1dx = new MethodItem(EthernetEcuSimulationItemType::VECTOR_ELE1, vectorCpp, methodItem);
    methodItem->appendChild(itemEle1dx);
    int vectIndex = 0;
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
            MethodItem *itemTpRf = new MethodItem(EthernetEcuSimulationItemType::TYPEREFERENCE_IN_VECTOR, vecTemplate, retData, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            itemSize += getLenByType(vecTemplate->type);
            break;
        }
        case VECTOR:
        {
            MethodItem *itemVec = new MethodItem(EthernetEcuSimulationItemType::VECTOR_IN_VECTOR, vecTemplate, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandMethodVectorItemExt(itemVec, rawData);
            itemSize += 4;
            break;
        }
        case STRUCTURE:
        {
            MethodItem *itemVec = new MethodItem(EthernetEcuSimulationItemType::STRUCTURE_IN_VECTOR, vecTemplate, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandMethodStructureItemExt(itemVec,rawData);
            itemSize += 4;
            break;
        }
        case ARRAY:
        {
            MethodItem *itemArray = new MethodItem(EthernetEcuSimulationItemType::ARRAY_IN_VECTOR, vecTemplate, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            itemSize += expandMethodArrayItemExt(itemArray, rawData);
            itemSize += 4;
            break;
        }
        case STRING:
        {
            FieldRawDataType retData;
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
            MethodItem *item = new MethodItem(EthernetEcuSimulationItemType::TYPEREFERENCE_IN_STRUCTURE, structureEle, methodItem);
            methodItem->appendChild(item);
            break;
        }
        case VECTOR:
        {
            MethodItem *item = new MethodItem(EthernetEcuSimulationItemType::VECTOR_IN_STRUCTURE, structureEle, methodItem);
            methodItem->appendChild(item);
            expandMethodVectorItem(item);
            break;
        }
        case ARRAY:
        {
            MethodItem *item = new MethodItem(EthernetEcuSimulationItemType::ARRAY_IN_STRUCTURE, structureEle, methodItem);
            methodItem->appendChild(item);
            expandMethodArrayItem(item);
            break;
        }
        case STRUCTURE:
        {
            MethodItem *item = new MethodItem(EthernetEcuSimulationItemType::STRUCTURE_IN_STRUCTURE, structureEle, methodItem);
            methodItem->appendChild(item);
            expandMethodStructureItem(item);
            break;
        }
        case STRING:
        {
            MethodItem *item = new MethodItem(EthernetEcuSimulationItemType::STRING_IN_STRUCTURE, structureEle, methodItem);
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
    for(auto& ele : *elements)
    {
        auto childCag = ele->categry;
        switch (childCag)
        {
        case TYPE_REFERENCE:
        {
            FieldRawDataType retData;
            bool flag = setTypeReferenceData(ele, rawData, retData);
            if(!flag) return -1;
            MethodItem *item = new MethodItem(EthernetEcuSimulationItemType::TYPEREFERENCE_IN_STRUCTURE, ele, retData, methodItem);
            methodItem->appendChild(item);
            itemSize += getLenByType(ele->type);
            break;
        }
        case VECTOR:
        {
            MethodItem *item = new MethodItem(EthernetEcuSimulationItemType::VECTOR_IN_STRUCTURE, ele, methodItem);
            methodItem->appendChild(item);
            itemSize += expandMethodVectorItemExt(item, rawData);
            itemSize += 4;
            break;
        }
        case ARRAY:
        {
            MethodItem *item = new MethodItem(EthernetEcuSimulationItemType::ARRAY_IN_STRUCTURE, ele, methodItem);
            methodItem->appendChild(item);
            itemSize += expandMethodArrayItemExt(item, rawData);
            itemSize += 4;
            break;
        }
        case STRUCTURE:
        {
            MethodItem *item = new MethodItem(EthernetEcuSimulationItemType::STRUCTURE_IN_STRUCTURE, ele, methodItem);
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
    MethodItem *itemEle1dx = new MethodItem(EthernetEcuSimulationItemType::ARRAY_ELE1, arrayCpp, methodItem);
    methodItem->appendChild(itemEle1dx);
    for(auto &arrayItem : *arrayItems)
    {
        auto cagry = arrayItem->categry;
        switch (cagry)
        {
        case TYPE_REFERENCE:
        {
            MethodItem *itemTpRf = new MethodItem(EthernetEcuSimulationItemType::TYPEREFERENCE_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            break;
        }
        case VECTOR:
        {
            MethodItem *itemVec = new MethodItem(EthernetEcuSimulationItemType::VECTOR_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandMethodVectorItem(itemVec);
            break;
        }
        case STRUCTURE:
        {
            MethodItem *itemVec = new MethodItem(EthernetEcuSimulationItemType::STRUCTURE_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            expandMethodStructureItem(itemVec);
            break;
        }
        case ARRAY:
        {
            MethodItem *itemArray = new MethodItem(EthernetEcuSimulationItemType::ARRAY_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemArray);
            expandMethodArrayItem(itemArray);
            break;
        }
        case STRING:
        {
            MethodItem *itemStr = new MethodItem(EthernetEcuSimulationItemType::STRING_IN_ARRAY, arrayItem, itemEle1dx);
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
    MethodItem *itemEle1dx = new MethodItem(EthernetEcuSimulationItemType::ARRAY_ELE1, cppArray, methodItem);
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
            MethodItem *itemTpRf = new MethodItem(EthernetEcuSimulationItemType::TYPEREFERENCE_IN_ARRAY, arrayItem, retData, itemEle1dx);
            itemEle1dx->appendChild(itemTpRf);
            itemSize += getLenByType(arrayItem->type);
            break;
        }
        case VECTOR:
        {
            MethodItem *itemVec = new MethodItem(EthernetEcuSimulationItemType::VECTOR_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandMethodVectorItemExt(itemVec, rawData);
            itemSize += 4;
            break;
        }
        case STRUCTURE:
        {
            MethodItem *itemVec = new MethodItem(EthernetEcuSimulationItemType::STRUCTURE_IN_ARRAY, arrayItem, itemEle1dx);
            itemEle1dx->appendChild(itemVec);
            itemSize += expandMethodStructureItemExt(itemVec, rawData);
            itemSize += 4;
            break;
        }
        case ARRAY:
        {
            MethodItem *itemArray = new MethodItem(EthernetEcuSimulationItemType::ARRAY_IN_ARRAY, arrayItem, itemEle1dx);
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

int MethodModel::getLenByType(DataType type)
{
    switch (type)
    {
    case type_bool:
    case type_uint8_t:
    case type_int8_t:
    {
        return 1;
    }
    case type_uint16_t:
    case type_int16_t:
    {
        return 2;
    }
    case type_uint32_t:
    case type_int32_t:
    {
        return 4;
    }
    case type_uint64_t:
    case type_int64_t:
    {
        return 8;
    }
    case type_float:
    {
        return 4;
    }
    case type_double:
    {
        return 8;
    }
    default:
        return 0;
    }
}

bool MethodModel::setTypeReferenceData(std::shared_ptr<Cpp> cpp, FieldRawDataType &rawData, FieldRawDataType &retData)
{
    auto type=cpp->type;
    auto compumethod=cpp->computhed;
    if(compumethod)
    {
        switch (type)
        {
        case type_bool:
        {
            retData.resize(1);
            if(rawData.size()<1)
                return false;
            bool phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+1);
            SomeIPElement element(type_bool,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            bool rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_uint8_t:
        {
            retData.resize(1);
            if(rawData.size()<1)
                return false;
            uint8_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+1);
            SomeIPElement element(type_uint8_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            uint8_t rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_int8_t:
        {
            retData.resize(1);
            if(rawData.size()<1)
                return false;
            int8_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+1);
            SomeIPElement element(type_int8_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            int8_t rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_uint16_t:
        {
            retData.resize(2);
            if(rawData.size()<2)
                return false;
            uint16_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+2);
            SomeIPElement element(type_uint16_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            uint16_t rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_int16_t:
        {
            retData.resize(2);
            if(rawData.size()<2)
                return false;
            int16_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+2);
            SomeIPElement element(type_int16_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            int16_t rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_uint32_t:
        {
            retData.resize(4);
            if(rawData.size()<4)
                return false;
            uint32_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+4);
            SomeIPElement element(type_uint32_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            uint32_t rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_int32_t:
        {
            retData.resize(4);
            if(rawData.size()<4)
                return false;
            int32_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+4);
            SomeIPElement element(type_int32_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            int32_t rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_uint64_t:
        {
            retData.resize(8);
            if(rawData.size()<8)
                return false;
            uint64_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+8);
            SomeIPElement element(type_uint64_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            uint64_t rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_int64_t:
        {
            retData.resize(8);
            if(rawData.size()<8)
                return false;
            int64_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+8);
            SomeIPElement element(type_int64_t,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            int64_t rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_float:
        {
            retData.resize(4);
            if(rawData.size()<4)
                return false;
            float phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+4);
            SomeIPElement element(type_float,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            float rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        case type_double:
        {
            retData.resize(8);
            if(rawData.size()<8)
                return false;
            double phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+8);
            SomeIPElement element(type_double,phyvalue);
            compumethod->convertPhysicalToRaw(element);
            double rawvalue=getVariantValue(element.getValue());
            memcpy(retData.data(),&rawvalue,sizeof(rawvalue));
            break;
        }
        // case string_type:
        // {
        //     // string类型先提取其长度，再根据长度截取数据
        //     int stringLen=byteArrayToInt(rawData);
        //     if(stringLen==-1||rawData.size()<stringLen)
        //         return false;
        //     memcpy(retData.data(),rawData.data(),stringLen);
        //     rawData.erase(rawData.begin(),rawData.begin()+stringLen);
        //     break;
        // }
        default:
        {
            return false;
            break;
        }
        }
    }
    else
    {
        switch (type)
        {
        case type_bool:
        {
            retData.resize(1);
            if(rawData.size()<1)
                return false;
            bool phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+1);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_uint8_t:
        {
            retData.resize(1);
            if(rawData.size()<1)
                return false;
            uint8_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+1);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_int8_t:
        {
            retData.resize(1);
            if(rawData.size()<1)
                return false;
            int8_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+1);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_uint16_t:
        {
            retData.resize(2);
            if(rawData.size()<2)
                return false;
            uint16_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+2);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_int16_t:
        {
            retData.resize(2);
            if(rawData.size()<2)
                return false;
            int16_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+2);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_uint32_t:
        {
            retData.resize(4);
            if(rawData.size()<4)
                return false;
            uint32_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+4);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_int32_t:
        {
            retData.resize(4);
            if(rawData.size()<4)
                return false;
            int32_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+4);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_uint64_t:
        {
            retData.resize(8);
            if(rawData.size()<8)
                return false;
            uint64_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+8);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_int64_t:
        {
            retData.resize(8);
            if(rawData.size()<8)
                return false;
            int64_t phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+8);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_float:
        {
            retData.resize(4);
            if(rawData.size()<4)
                return false;
            float phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+4);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        case type_double:
        {
            retData.resize(8);
            if(rawData.size()<8)
                return false;
            double phyvalue;
            memcpy(&phyvalue,rawData.data(),sizeof(phyvalue));
            rawData.erase(rawData.begin(),rawData.begin()+8);
            memcpy(retData.data(),&phyvalue,sizeof(phyvalue));
            break;
        }
        // case string_type:
        // {
        //     // string类型先提取其长度，再根据长度截取数据
        //     int stringLen=byteArrayToInt(rawData);
        //     if(stringLen==-1)
        //         return false;
        //     rawData.erase(rawData.begin(),rawData.begin()+4);
        //     if(rawData.size()<stringLen)
        //         return false;
        //     retData.resize(stringLen);
        //     memcpy(retData.data(),rawData.data(),stringLen);
        //     rawData.erase(rawData.begin(),rawData.begin()+stringLen);
        //     break;
        // }
        default:
        {
            return false;
            break;
        }
        }
    }

    return true;
}
