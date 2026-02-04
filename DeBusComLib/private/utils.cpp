#include "utils.h"

#include <string>
#include <vector>
#include <algorithm>    // std::remove_if
#include <chrono>
#include <iomanip>
#include <sstream>
#include <iostream>
#include <regex>

namespace DeBusDevice {
namespace utils {

std::vector<std::string> ulSplit(const char *phrase, std::string delimiter)
{
    std::vector<std::string> list;
    std::string s = std::string(phrase);
    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter)) != std::string::npos) {
        token = s.substr(0, pos);
        list.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    list.push_back(s);
    return list;
}

std::vector<uint8_t> hexString2Vector(const std::string &string)
{
    if(string.empty())
        return std::vector<uint8_t>();
    static uint8_t H[256], L[256];
    if (L[static_cast<int>('1')] == 0) {
        for (uint8_t i=0; i<10; i++)
        {
            H['0'+i] = (i<<4);
            L['0'+i] = i;
        }
        for (uint8_t i=0; i<6; i++)
        {
            H['a'+i] = H['A'+i] = ((10+i)<<4);
            L['a'+i] = L['A'+i] = (10+i);
        }
    }

    std::string str = string;
    str.erase(std::remove_if(str.begin(), str.end(), isspace), str.end());
    if (str.length() % 2) {
        std::cout<<"length :"<<str.length()<<std::endl;
        return std::vector<uint8_t>();
    }

    std::vector<uint8_t> result(str.size()>>1);
    for (int i = 0, n = str.size(); i < n-1; i += 2) {
        result[i>>1] = H[static_cast<uint8_t>(str[i])]+L[static_cast<uint8_t>(str[i+1])];
    }
    return result;
}

void uint32ToUint8Vector(std::vector<uint8_t> &vec, uint32_t data)
{
    vec.emplace_back((data >> 24) & 0xFF);
    vec.emplace_back((data >> 16) & 0xFF);
    vec.emplace_back((data >> 8) & 0xFF);
    vec.emplace_back(data & 0xFF);
}

uint64_t getTimeStampUs()
{
    std::chrono::time_point<std::chrono::system_clock, std::chrono::microseconds> tp =
            std::chrono::time_point_cast<std::chrono::microseconds>(std::chrono::system_clock::now());
    return static_cast<uint64_t>(tp.time_since_epoch().count());
}

uint64_t getTimeStampMs()
{
    std::chrono::time_point<std::chrono::system_clock, std::chrono::milliseconds> tp =
            std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now());
    return static_cast<uint64_t>(tp.time_since_epoch().count());
}

std::string serializeTimePoint(const std::chrono::system_clock::time_point& time,
                               const std::string& format)
{
    std::time_t tt = std::chrono::system_clock::to_time_t(time);
    //std::tm tm = *std::gmtime(&tt); //GMT (UTC)
    std::tm tm = *std::localtime(&tt); //Locale time-zone, usually UTC by default.
    std::stringstream ss;
    ss << std::put_time( &tm, format.c_str() );
    return ss.str();
}

std::string simplifyIPv6(const std::string& ipstr) {
    // 去除前导零并缩短连续的零段
    // 去除每个段的前导零
    std::regex leadingZerosRegex("(:|^)(0+)([0-9a-fA-F]+)");
    std::string simplified = std::regex_replace(ipstr, leadingZerosRegex, "$1$3");

    // 缩短连续的零段
    std::regex consecutiveZerosRegex("(:0)+:");
    simplified = std::regex_replace(simplified, consecutiveZerosRegex, "::");

    // 如果出现多个连续的零段，仅简化第一个
    size_t pos = simplified.find("::");
    if (pos != std::string::npos) {
        pos = simplified.find("::", pos + 2);
        while (pos != std::string::npos) {
            simplified.replace(pos, 2, ":0:");
            pos = simplified.find("::", pos + 3);
        }
    }

    return simplified;
}

} // namespace utils
}
