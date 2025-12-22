#include "indexallocater.h"

//IndexAllocater::IndexAllocater()
//{

//}

////获取一个可用的索引
//int IndexAllocater::getAvailableIndex()
//{
//    for (size_t i = 0; i < 6 * sizeof(m_index); i++) {
//        bool taken = m_index & (1 << i);
//        if (!taken) {
//            m_index |= (1 << i);
//            return i;
//        }
//    }
//    return -1;
//}

//bool IndexAllocater::returnIndex(int index)
//{
//    if (index < 0 || index >= 64) {
//        return false;
//    }
//    m_index &= ~(1 << index);
//    return !(m_index & (1 << index));
//}

//bool IndexAllocater::setIndex(int index)
//{
//    if (index < 0 || index >= 64) {
//        return false;
//    }
//    m_index |= (1 << index);
//    return (m_index & (1 << index));
//}
