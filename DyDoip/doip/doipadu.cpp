#include "doipadu.h"
#include <sstream>
#include <iomanip>
#include <cstring>

/// @date: 2023.08.30 change by name
/// @brief:

DOIPAdu::DOIPAdu()
{

}

void DOIPAdu::doip_header_set_version()
{
    header->version     = DOIP_GENERIC_HEADER_VERSION;
    header->version_xor = (DOIP_GENERIC_HEADER_VERSION ^ 0xFF);
}

bool DOIPAdu::doip_header_is_version_invalid()
{
    return (header->version ^ 0xFF) != header->version_xor;
}

ByteArray DOIPAdu::buildDoIPHeader(UINT8 version, UINT8 inverseVersion, UINT16 msgType, UINT32 msgLen)
{
    ByteArray header;
    streamArrayBigEndian(header,version);
    streamArrayBigEndian(header,inverseVersion);
    streamArrayBigEndian(header,msgType);
    streamArrayBigEndian(header,msgLen);
    return header;
}

bool checkV6(const string &s){
    auto sz=s.size();
    if(sz<2)
        return false;
    if(s[sz-1]==':'&&s[sz-2]!=':') //以一个冒号结尾
        return false;
    int ch_cnt = 0;
    bool hasDouble=false;
    int numberof=0;
    int segmengOfNumber=0; //字符段出现的次数
    for(size_t i=0; i<sz; ++i){
        if(s[i]==':'){
            if(ch_cnt>4) return false; //连续出现5个非冒号字符
            else
                if(ch_cnt>0) //数字后面的第一个冒号
                {
                    numberof++;
                    ch_cnt=0;
                }else //冒号后面紧跟冒号
                {
                    if(i==0)//字符串以冒号开始
                    {
                        ch_cnt = 0;
                        continue;
                    }
                    if(!hasDouble)
                    {
                        hasDouble=true;
                        ch_cnt = 0;
                    }
                    else
                        return false;
                }
            //出现非法字符
        } else if(!(  s[i]<='9' && s[i]>='0'
                     ||s[i]<='F' && s[i]>='A'
                     ||s[i]<='f' && s[i]>='a'
                     )){
            return false;
        }
        else
        {
            if(0==ch_cnt)
            {
                segmengOfNumber++;
                numberof++;
            }
            ch_cnt++;
        }
    }

    //字符段出现8次或者出现了双冒号
    if(segmengOfNumber==8||hasDouble)
        return true;
    return false;
}

bool checkV4(string &s){
    int k=0;        //记录每个segment起始位置
    int pCnt=0;     //记录'.'的个数
    s.push_back('.');   //方便atoi使用
    for(int i=0; i<s.size(); ++i){
        if(s[i] == '.'){
            s[i] = '\0';    //方便atoi使用
            if( s[k]=='\0'                                //连续..或第一个为.的情况
                || (s[k]=='0' && strlen(&s[k])>1)         //以0开头的情况
                || !(atoi(&s[k])<=255 && atoi(&s[k])>=0)) //不符合区间范围
            {
                return false;
            }
            k = i+1;
            ++pCnt;
        } else if(!(s[i]>='0' && s[i]<='9')) {            //包含非 0-9或'.' 的情况
            return false;
        }
    }

    if(pCnt != 3+1) return false;     //'.'不是3段,最后一个1是自己加的

    return true;
}

IpAddressType DOIPAdu::validIPAddress(const string &queryIP) {
    int n = queryIP.size();
    int index = 0;
    while (index < n && queryIP[index] != '.' && queryIP[index] != ':') index++;
    if (index == n) return Neither;
    if (queryIP[index] == '.') {
        auto testip(queryIP);
        return checkV4(testip)?IpIsV4:Neither;
    } else {
        // check IPv6
        return checkV6(queryIP)?IpIsV6:Neither;
    }
    return Neither;
}

void coutVectorData(const std::vector<char> &data, const std::string &head)
{
    std::stringstream ss;
    for(size_t i=0;i<data.size();i++)
        ss<<' '<<std::hex<<std::setfill('0')<<std::setw(2)<<(unsigned int)(unsigned char)data.at(i);
    std::cout<<head<<ss.str()<<std::endl;
}
