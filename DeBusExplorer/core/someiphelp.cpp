#include "someiphelp.h"
#include <QHostAddress>
#include <QString>
#include "ethernetarxmlfile.h"
#include "projectobject.h"

QString ipToString(const uint8_t* ip, uint8_t ipLen)
{
    if (ipLen == 4)
    {
        quint32 addr = (ip[0] << 24) | (ip[1] << 16) | (ip[2] << 8) | ip[3];
        return QHostAddress(addr).toString();
    }
    else if (ipLen == 16)
    {
        Q_IPV6ADDR addr;
        memcpy(addr.c, ip, 16);
        return QHostAddress(addr).toString();
    }

    return "Unsupported IP length";
}

QString hexToString(const uint8_t* data, size_t length)
{
    QString result;
    result.reserve(length * 5);

    for (size_t i = 0; i < length; ++i)
    {
        result.append(QString("%1 ").arg(data[i], 2, 16, QChar('0')).toUpper());
    }
    if (!result.isEmpty())
    {
        result.chop(1);
    }
    return result;
}

QString vectorToHexString(const std::vector<char> &data)
{
    QString hexString;
    for (char c : data)
    {
        hexString.append(QString("%1").arg(static_cast<uchar>(c), 2, 16, QChar('0')).toUpper());
    }
    return hexString;
}

std::vector<char> hexStringToVector(const QString &hexString)
{
    std::vector<char> result;

    // 确保十六进制字符串长度为偶数
    if (hexString.length() % 2 != 0)
    {
        return result;
    }

    // 处理每两个字符（一个字节）
    for (int i = 0; i < hexString.length(); i += 2) {
        bool ok;
        char byte = static_cast<char>(hexString.mid(i, 2).toUShort(&ok, 16));
        if (!ok) {
            return std::vector<char>(); // 转换失败时返回空向量
        }
        result.push_back(byte);
    }

    return result;
}

void swapEndian(std::vector<char> &data)
{
    std::reverse(data.begin(), data.end());
}

SomeIpRawData::SomeIpRawData(const PEthRawData &ethRawData)
    : m_pethRawData(ethRawData)
{
    absoluteTime=impl.calAbsoluteTime(m_pethRawData->timeStamp);
    relativeTime=impl.calRelativeTime(ipToString(m_pethRawData->data,m_pethRawData->dataLeng),absoluteTime);
}

QString SomeIpRawData::getRemoteIpStr()
{
    return ipToString(m_pethRawData->remoteIp,m_pethRawData->ipLen);
}

QString SomeIpRawData::getHexDataStr()
{
    return hexToString(m_pethRawData->data,m_pethRawData->dataLeng);
}

QString someIpMsgTypeConvertToStr(SomeIpMsgType type)
{
    switch (type)
    {
        case REQUEST:                  return "REQUEST";
        case REQUEST_NO_RETURN:        return "REQUEST_NO_RETURN";
        case NOTIFYCATION:             return "NOTIFYCATION";  // 保留原拼写（建议修正为 NOTIFICATION）
        case REUQEST_ACK:              return "REUQEST_ACK";   // 保留原拼写（建议修正为 REQUEST_ACK）
        case REQUEST_NO_RETURN_ACK:    return "REQUEST_NO_RETURN_ACK";
        case NOTIFYCATION_ACK:         return "NOTIFYCATION_ACK";
        case RESPONSE:                 return "RESPONSE";
        case ERROR_SM:                 return "ERROR_SM";
        case RESPONSE_ACK:             return "RESPONSE_ACK";
        case ERROR_ACK:                return "ERROR_ACK";
        case TP_REQUEST:               return "TP_REQUEST";
        case TP_REQUEST_NORETURN:      return "TP_REQUEST_NORETURN";  // 建议修正为 TP_REQUEST_NO_RETURN
        case TP_NOTIFYCATION:          return "TP_NOTIFYCATION";
        case TP_RESSPONSE:             return "TP_RESSPONSE";  // 建议修正为 TP_RESPONSE
        case TP_ERROR:                 return "TP_ERROR";
        default:
            return "UNKNOWN(" + QString::number(type) + ")";
     }
}

QString uint32ToIpString(uint32_t ip)
{
   // 提取 4 个字节（高字节到低字节对应 IP 的四段）
   uint8_t byte1 = (ip >> 24) & 0xFF;  // 第一段（最高位字节）
   uint8_t byte2 = (ip >> 16) & 0xFF;  // 第二段
   uint8_t byte3 = (ip >> 8) & 0xFF;   // 第三段
   uint8_t byte4 = ip & 0xFF;          // 第四段（最低位字节）

   // 用 QString::arg 拼接为 "x.x.x.x" 格式
   return QString("%1.%2.%3.%4")
       .arg(static_cast<int>(byte1))
       .arg(static_cast<int>(byte2))
       .arg(static_cast<int>(byte3))
       .arg(static_cast<int>(byte4));
}

QString someIpReturnCodeConvertToStr(SomeIpReturnCode code)
{
    switch (code) {
        case SomeIpReturnCode::E_OK:
            return "OK";
        case SomeIpReturnCode::E_NOT_OK:
            return "NOT_OK";
        case SomeIpReturnCode::E_UNKNOWN_SERVICE:
            return "UNKNOWN_SERVICE";
        case SomeIpReturnCode::E_UNKNOWN_METHOD:
            return "UNKNOWN_METHOD";
        case SomeIpReturnCode::E_NOT_READY:
            return "NOT_READY";
        case SomeIpReturnCode::E_NOT_REACHABLE:
            return "NOT_REACHABLE";
        case SomeIpReturnCode::E_TIMEOUT:
            return "TIMEOUT";
        case SomeIpReturnCode::E_WRONG_PROTOCOL_VERSION:
            return "WRONG_PROTOCOL_VERSION";
        case SomeIpReturnCode::E_WRONG_INTERFACE_VERSION:
            return "WRONG_INTERFACE_VERSION";
        case SomeIpReturnCode::E_MALFORMED_MESSAGE:
            return "MALFORMED_MESSAGE";
        case SomeIpReturnCode::E_WRONG_MESSAGE_TYPE:
            return "WRONG_MESSAGE_TYPE";
        case SomeIpReturnCode::E_E2E_REPEATED:
            return "E2E_REPEATED";
        case SomeIpReturnCode::E_E2E_WRONG_SEQUENCE:
            return "E2E_WRONG_SEQUENCE";
        case SomeIpReturnCode::E_E2E:
            return "E2E";
        case SomeIpReturnCode::E_E2E_NOT_AVALIABLE:
            return "E2E_NOT_AVALIABLE";
        case SomeIpReturnCode::E_E2E_NO_NEW_DATA:
            return "E2E_NO_NEW_DATA";
        default:
            return "UNKNOWN_ERROR";
    }
}

bool getSomeipPropertyDescription(const std::shared_ptr<Cpp> cppStruct, std::tuple<bool, long long, unsigned long long, QMap<int, QString> > &description)
{
    auto compuMethod=cppStruct->computhed;
    auto dataConstrs=cppStruct->dataConstrs;
    auto minValue=dataConstrs->lowerLimit;
    auto maxValue=dataConstrs->upperLimit;
    if(compuMethod->category==Linear_Type||compuMethod->category==Identical_Type)
    {
        description={false,minValue,maxValue,QMap<int, QString>()};
        return true;
    }
    else if(compuMethod->category==TextTable_Type)
    {
        QMap<int,QString> textMap;
        for(int i=minValue;i<=maxValue;i++)
        {
            QString valueText=compuMethod->table->getTextFromValue(i).data();
            if(valueText.isEmpty())
                continue;
            textMap.insert(i,valueText);
        }
        description={true,minValue,maxValue,textMap};
        return true;
    }
    return false;
}

// double getVariantValue(ValueVariant variant)
// {
//     switch (variant.index())
//     {
//     case 0:
//         return std::get<bool>(variant);
//     case 1:
//         return std::get<uint8_t>(variant);
//     case 2:
//         return std::get<int8_t>(variant);
//     case 3:
//         return std::get<uint16_t>(variant);
//     case 4:
//         return std::get<int16_t>(variant);
//     case 5:
//         return std::get<uint32_t>(variant);
//     case 6:
//         return std::get<int32_t>(variant);
//     case 7:
//         return std::get<uint64_t>(variant);
//     case 8:
//         return std::get<int64_t>(variant);
//     case 9:
//         return std::get<float>(variant);
//     case 10:
//         return std::get<double>(variant);
//     default:
//         return 0;
//     }
// }

QString getVector2StName(std::shared_ptr<Cpp> cpp)
{
    auto temCpp{cpp->elementTemplate};
    auto temCppCategory{temCpp->categry};
    QMap<DataType, QString> typeMap{{type_bool, "bool"}, {type_uint8_t, "uint8"}, {type_int8_t, "int8"},
                                {type_uint16_t, "uint16"}, {type_int16_t, "int16"}, {type_uint32_t, "uint32"},
                                {type_int32_t, "int32"}, {type_uint64_t, "uint64"}, {type_int64_t, "int64"},
                                {type_float, "float"}, {type_double, "double"}};
    switch (temCppCategory)
    {
    case TYPE_REFERENCE:
    {
        auto type{temCpp->type};
        return typeMap.contains(type) ? typeMap[type] : "unknow";
        break;
    }
    case VECTOR:
    case STRUCTURE:
    case ARRAY:
    case STRING:
    {
        return temCpp->shortName.data();
        break;
    }
    default:
        break;
    }
    return "unknow";
}

QString byteArrayToHexString(const QByteArray &data)
{
    QString hexString;
    for (char c : data)
    {
        quint8 byte = static_cast<quint8>(c);
        hexString.append(QString("%1").arg(byte, 2, 16, QChar('0')).toUpper());
    }
    return hexString;
}

QByteArray hexStringToByteArray(const QString &hexString)
{
    QByteArray result;

    // 确保十六进制字符串长度为偶数
    if (hexString.length() % 2 != 0)
    {
        return result;
    }

    // 处理每两个字符（一个字节）
    for (int i = 0; i < hexString.length(); i += 2) {
        bool ok;
        char byte = static_cast<char>(hexString.mid(i, 2).toUShort(&ok, 16));
        if (!ok) {
            return QByteArray(); // 转换失败时返回空向量
        }
        result.push_back(byte);
    }

    return result;
}

QString getTypeString(std::shared_ptr<Cpp> cppstruct)
{
    auto dataType{cppstruct->type};
    QMap<DataType, QString> tmpMap{{type_bool, "bool"}, {type_int8_t, "int8"}, {type_uint8_t, "uint8"},
                                   {type_int16_t, "int16"}, {type_uint16_t, "uint16"}, {type_int32_t, "int32"},
                                   {type_uint32_t, "uint32"}, {type_int64_t, "int64"}, {type_uint64_t, "uint64"},
                                   {type_float, "float"}, {type_double, "double"}};
    if (tmpMap.contains(dataType))
        return "(" + tmpMap[dataType] + ")";
    return "(unknow)";
}
