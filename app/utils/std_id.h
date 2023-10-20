#pragma once

#include <bitset>

namespace appsk {
namespace utils {

template<int N>
class SimpleIdStorage {
public:
    std::bitset<N> ids;

    bool isIdExist()
    {
        return !ids.all();
    }

    int getId()
    {
        if (!isIdExist()) {
            return -1;
        }

        for (int i = 0; i < N; ++i) {
            if (!ids.test(static_cast<size_t>(i))) {
                ids.set(static_cast<size_t>(i));
                return i;
            }
        }
        return -1;
    }

    void releaseId(int i)
    {
        ids.reset(static_cast<size_t>(i));
    }
};

} // namespace utils

} // namespace appsk
