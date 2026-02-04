#include <iostream>
#include <Windows.h>
#include "std_dllapi.h"
#include <thread>
#define SPDLOG_WCHAR_FILENAMES
#include <log.h>
#include <string.h>
#include <tchar.h>
#include <locale>
#include <codecvt>
#include "utils.h"
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <iomanip>

using namespace std;

#define LOG_FILE_SIZE       (64*1024*1024)
#define LOG_FILE_NUMBER     16

enum VKeyGenResultEx
    {
      KGRE_Ok = 0,
      KGRE_BufferToSmall = 1,
      KGRE_SecurityLevelInvalid = 2,
      KGRE_VariantInvalid = 3,
      KGRE_UnspecifiedError = 4,


      KGRE_GET_SEED_FROM_MAP_FAIL = 5,
      KGRE_FUNCTION_NOTFOUND = 6
    };

struct tagCalSeedInfo
{
    uint32_t iSeedArrSize;
    uint8_t seed[64];
    uint32_t iSecurityLevel;
    char ipVariant[128];
    char opt[128];
    char dllPath[512];
    char reserved[1024];
};

struct tagCalKeyResult
{
    VKeyGenResultEx calRet;
    uint32_t realkeySize;
    uint8_t key[64];
};

    typedef Function<VKeyGenResultEx,const uint8_t*,unsigned int,const unsigned int,
    const char*,uint8_t*,unsigned int,unsigned int&> dllFuncEx;
typedef Function<VKeyGenResultEx,const uint8_t*,unsigned int,const unsigned int,
                 const char*,const char*,uint8_t*,unsigned int,unsigned int&> dllFuncExOpt;

    typedef Function<uint8_t/*返回值：生成的密钥字节数*/,const uint8_t*,int/*种子长度*/,
                uint8_t*,int/*密钥缓存区长度*/> dllFunc;

void calKey(tagCalSeedInfo* info,tagCalKeyResult& key){
    SPDLOG_DEBUG("start cal key,seedsize = {},seed={},level={},varient={},opt={}", info->iSeedArrSize,
             spdlog::to_hex(info->seed,info->seed+info->iSeedArrSize),
             info->iSecurityLevel,std::string(info->ipVariant),std::string(info->opt)
             );
    const char* funcNameex="GenerateKeyEx";
    dllFuncEx funcex(info->dllPath,funcNameex);
    funcex.resolveFunction();
    VKeyGenResultEx ret;

    if(funcex.adress())
    {
        ret = funcex(info->seed,info->iSeedArrSize,
                                   info->iSecurityLevel,info->ipVariant,key.key,64,key.realkeySize);
        key.calRet=ret;
    }
    else{
        const char* funcName="GenerateKey";
        dllFunc func(info->dllPath,funcName);
        func.resolveFunction();
        if(func.adress())
        {
            int len=func(info->seed,info->iSeedArrSize,
                           key.key,sizeof(key.key));
            if(len<0)
            {
                key.realkeySize=0;
                key.calRet=KGRE_UnspecifiedError;
                ret=KGRE_UnspecifiedError;
            }
            else
            {
                key.realkeySize=len;
                key.calRet=KGRE_Ok;
                ret=KGRE_Ok;
            }
        }
        else
        {
            const char* funcName="GenerateKeyExOpt";
            dllFuncExOpt funcopt(info->dllPath,funcName);
            funcopt.resolveFunction();
            if(funcopt.adress())
            {
                ret = funcopt(info->seed,
                              info->iSeedArrSize,
                              info->iSecurityLevel,
                              info->ipVariant,
                              info->opt,
                              key.key,
                              64,
                              key.realkeySize);
                key.calRet=ret;
            }
            else
            {
                SPDLOG_DEBUG("Cal key fail,Function find fail!");
                key.calRet=KGRE_FUNCTION_NOTFOUND;
                return;
            }

        }
    }
    SPDLOG_DEBUG("cal key ret:ret = {},real key size={},key={}",
                 (int)ret,
                 key.realkeySize,
                 spdlog::to_hex(key.key,key.key+key.realkeySize));
}


bool readFromArgv(tagCalSeedInfo& seed)
{
    LPWSTR *szArgList;
    int argCount;

    szArgList = CommandLineToArgvW(GetCommandLine(), &argCount);
    if (szArgList == NULL)
    {
        SPDLOG_DEBUG("Read data from command line error");
        return false;
    }
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    for(int i = 0; i < argCount; i++)
    {
        SPDLOG_DEBUG("Command Line{} Data:{}",i,converter.to_bytes(std::wstring(szArgList[i])));
    }
    auto str=converter.to_bytes(std::wstring(szArgList[1]));
    std::vector<uint8_t> vec=sapa::utils::hexString2Vector(str);
    memcpy(&seed,vec.data(),sizeof(tagCalSeedInfo));
    LocalFree(szArgList);
    return true;
}
bool readInfoFromShanmAndCalKey(tagCalKeyResult& key)
{
    tagCalSeedInfo seed;
    if(!readFromArgv(seed))
    {
        key.calRet=KGRE_GET_SEED_FROM_MAP_FAIL;
        return false;
    }
    calKey(&seed,key);
    return true;
}

void sendKey(const tagCalKeyResult& key)
{
  std::vector<uint8_t> data((uint8_t*)&key,(uint8_t*)&key+sizeof(tagCalKeyResult));
  std::stringstream ss;
  for(size_t i=0;i<data.size();i++)
        ss<<std::hex<<std::setfill('0')<<std::setw(2)<<(unsigned int)(unsigned char)data.at(i);
  std::cout<<ss.str()<<std::endl;
}

static std::wstring getLogFilePath()
{
    TCHAR szFilePath[MAX_PATH + 1]={0};
    GetModuleFileName(NULL, szFilePath, MAX_PATH);
    (_tcsrchr(szFilePath, _T('\\')))[1] = 0; // 删除文件名，只获得路径字串

    std::wstring path(szFilePath);
    path.append(L"Log");
    int ret=_waccess(path.c_str(),6);
    if(ret<0)
        CreateDirectoryW(path.c_str(),nullptr);
    path.append(L"\\CalKey.log");
    return path;

}

void initSpdLog(int level){
    auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(getLogFilePath(), LOG_FILE_SIZE, LOG_FILE_NUMBER);
    file_sink->set_pattern("[%Y-%m-%d %H:%M:%S:%e] [%n] [%t] [%l] %v");
    file_sink->set_level(spdlog::level::debug);

    std::vector<spdlog::sink_ptr> sinks;
    sinks.push_back(file_sink);

    auto logger = std::make_shared<spdlog::logger>("multi_sink", begin( sinks ), end( sinks ));
    logger->set_level(spdlog::level::level_enum(level));
    spdlog::register_logger(logger);
    spdlog::set_default_logger(logger);
    spdlog::flush_every(std::chrono::seconds(3));
}

void shutDownSpd(){
    spdlog::drop_all();
    spdlog::shutdown();
}

int main()
{
    initSpdLog(0);
    SPDLOG_DEBUG("Cal key start");
    tagCalKeyResult key;
    memset(&key,0,sizeof(tagCalKeyResult));
    if(readInfoFromShanmAndCalKey(key))
       sendKey(key);
    SPDLOG_DEBUG("Cal key end");
    shutDownSpd();

    return 0;
}
