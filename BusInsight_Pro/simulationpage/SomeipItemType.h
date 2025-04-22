#ifndef SOMEIPITEMTYPE_H
#define SOMEIPITEMTYPE_H

#include <vector>

enum SomeipItemType
{
    STRUCTURE_ROOT,
    TYPEREFERENCE_IN_STRUCTURE,
    STRUCTURE_IN_STRUCTURE,
    ARRAY_IN_STRUCTURE,
    VECTOR_IN_STRUCTURE,
    STRING_IN_STRUCTURE,
    VECTOR_ROOT,
    VECTOR_ELE1,
    TYPEREFERENCE_IN_VECTOR,
    STRUCTURE_IN_VECTOR,
    ARRAY_IN_VECTOR,
    VECTOR_IN_VECTOR,
    STRING_IN_VECTOR,
    ARRAY_ROOT,
    ARRAY_ELE1,
    TYPEREFERENCE_IN_ARRAY,
    STRUCTURE_IN_ARRAY,
    ARRAY_IN_ARRAY,
    VECTOR_IN_ARRAY,
    STRING_IN_ARRAY,
    TYPEREFERENCE_ROOT,
    STRING_ROOT,
    TREE_ROOT
};

typedef std::vector<unsigned char> FieldRawDataType;

FieldRawDataType convertToBigEndian(const FieldRawDataType& data);
FieldRawDataType convertToLittleEndian(const FieldRawDataType& data);

#endif // SOMEIPITEMTYPE_H
