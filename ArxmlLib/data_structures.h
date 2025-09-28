#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <memory>
#include <string>
#include <vector>

#include "data_enums.h"

namespace Autosar
{
// 类型前置声明
struct SwBaseType;
struct CompuMethod;

struct CompuScale;

// 类型重命名
typedef std::shared_ptr<SwBaseType> SwBaseTypePtr;
typedef std::shared_ptr<CompuMethod> CompuMethodPtr;
typedef std::shared_ptr<CompuScale> CompuScalePtr;
typedef std::vector<std::shared_ptr<CompuScale>> CompuScalePtrVec;

// 类型定义
struct SwBaseType
{
    std::string shortName;
    Autosar::EnodingType encodingType;
    uint64_t absoluteSize;
};

struct CompuMethod
{
    std::string shortName;
    Autosar::CompuMethodCategory category;
    std::string unit;
    CompuScalePtrVec compuscales;

};

struct CompuScale
{
    int64_t minimum;
    int64_t maximum;
    // LINEAR类型使用
    std::vector<double> compuNumerator;
    std::vector<double> compuDenominator;
    // TEXTABLE类型使用
    std::string compuConst;
};
}

#endif // DATA_STRUCTURES_H
