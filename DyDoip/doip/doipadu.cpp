#include "doipadu.h"
#include <sstream>
#include <iomanip>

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

IpAddressType DOIPAdu::validIPAddress(const string &queryIP) {
    int n = queryIP.size();
    int index = 0;
    while (index < n && queryIP[index] != '.' && queryIP[index] != ':') index++;
    if (index == n) return Neither;
    int cnt = 0;
    if (queryIP[index] == '.') {
        // check IPv4
        index = 0;
        int left = index;
        while (index < n) {
            while (index < n && queryIP[index] != '.') index++;
            string t = queryIP.substr(left, index - left);
            if (cnt > 4 || t.empty() || (t.size() > 1 && t[0] == '0') || t.size() > 3) return Neither;
            for (char c: t) {
                if (c < '0' || c > '9') return Neither;
            }
            int val = stoi(t);
            if (val < 0 || val > 255) return Neither;
            cnt++;
            left = index + 1;
            index++;
        }
        if (cnt == 4 && index == n + 1) return IpIsV4;
    } else {
        // check IPv6
        index = 0;
        int left = index;
        while (index < n) {
            while (index < n && queryIP[index] != ':') index++;
            string t = queryIP.substr(left, index - left);
            if (cnt > 8 || t.empty() || t.size() > 4) return Neither;
            for (char c: t) {
                if (!(c >= '0' && c <= '9') && !(c >= 'a' && c <= 'f') && !(c >= 'A' && c <= 'F')) return Neither;
            }
            cnt++;
            left = index + 1;
            index++;
        }
        if (cnt == 8 && index == n + 1) return IpIsV6;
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
