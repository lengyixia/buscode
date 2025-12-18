#ifndef SPXLUTILS_H
#define SPXLUTILS_H

#include <string>
#include <vector>
#include <algorithm>    // std::remove_if
#include <chrono>

using namespace std::chrono;

namespace wizbus {

template<typename T, size_t N>
size_t ArraySize( T (&array)[N] )
{
    (void)array;
    return N;
}

template<typename T, int N>
T *ArrayBegin(T (&array)[N])
{
    return &array[0];
}

template<typename T, int N>
T *ArrayEnd(T (&array)[N])
{
    return &array[N-1];
}

template<typename T, int N>
const T *ArrayBeginConst(const T (&array)[N])
{
    return &array[0];
}

template<typename T, int N>
const T *ArrayEndConst(const T (&array)[N])
{
    return &array[N-1];
}


namespace utils {

std::vector<std::string> ulSplit(const char *phrase, std::string delimiter);
std::vector<uint8_t> hexString2Vector(const std::string &string);

void uint32ToUint8Vector(std::vector<uint8_t> &vec, uint32_t data);

uint64_t getTimeStampUs();
uint64_t getTimeStampMs();
std::string serializeTimePoint( const std::chrono::system_clock::time_point& time,
                                const std::string& format);

static inline std::vector<uint8_t> ux2ByteArray(uint64_t v, int len)
{
    std::vector<uint8_t> ba(len, 0);
    for (uint8_t j = 0; j < len; j++) {
        ba[j] = (v >> ((len-j-1)*8))&0xFF;
    }
    return ba;
}

}

}
#endif // SPXLUTILS_H
