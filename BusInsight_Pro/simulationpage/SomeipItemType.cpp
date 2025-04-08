#include "SomeipItemType.h"
FieldRawDataType convertToLittleEndian(const FieldRawDataType &data)
{
    {
        FieldRawDataType result = data;
        int size = result.size();
        for (int i = 0; i < size / 2; ++i)
        {
            std::swap(result[i], result[size - i - 1]);
        }
        return result;
    }
}

FieldRawDataType convertToBigEndian(const FieldRawDataType &data)
{
    {
        FieldRawDataType result = data;
        int size = result.size();
        for (int i = 0; i < size / 2; ++i)
        {
            std::swap(result[i], result[size - i - 1]);
        }
        return result;
    }
}
