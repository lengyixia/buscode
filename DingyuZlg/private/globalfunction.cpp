#include "globalfunction.h"
#include <regex>

void Stringsplit(const std::string& str, const std::string& split, std::vector<std::string>& res)
{
    std::regex reg(split);        // 匹配split
    std::sregex_token_iterator pos(str.begin(), str.end(), reg, -1);
    decltype(pos) end;              // 自动推导类型
    for (; pos != end; ++pos)
    {
        res.push_back(pos->str());
    }
}

