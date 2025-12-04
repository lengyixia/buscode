#ifndef NODETYPE_H
#define NODETYPE_H
/// @date: 2025.12.01 change by wtf
/// @brief: 该文件用于规范Tree、Table等Widget中节点的类型定义，避免UserRole被滥用，后续添加的UserRole均在该文件中添加
///

enum NodeType
{
    Normal = -1,
    Differentiate_NodeType = 2001, // 该枚举值表明节点存储的data用于区分不同的节点类型
};

#endif // NODETYPE_H
