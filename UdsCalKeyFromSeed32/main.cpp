#include <iostream>
#include <Windows.h>
#include "std_dllapi.h"
#include <thread>
#define SPDLOG_WCHAR_FILENAMES
#include <log.h>
#include <string.h>
#include <tchar.h>

using namespace std;

#define LOG_FILE_SIZE       (64*1024*1024)
#define LOG_FILE_NUMBER     16
std::wstring CALKEY_SHARED_MEMERY_Seed(L"Local\\CalKeySharedMemorySeed");
std::wstring CALKEY_SHARED_MEMERY_Key(L"Local\\CalKeySharedMemoryKey");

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
    char dllPath[512];
};

struct tagCalKeyResult
{
    VKeyGenResultEx calRet;
    uint32_t realkeySize;
    uint8_t key[64];
};

    typedef Function<VKeyGenResultEx,const uint8_t*,unsigned int,const unsigned int,
    const char*,uint8_t*,unsigned int,unsigned int&> dllFuncEx;

    typedef Function<uint8_t,const uint8_t*,const uint8_t*,
                uint8_t*,uint8_t> dllFunc;

void calKey(tagCalSeedInfo* info,tagCalKeyResult& key){
    SPDLOG_DEBUG("start cal key,seedsize = {},seed={},level={},varient={}", info->iSeedArrSize,
             spdlog::to_hex(info->seed,info->seed+info->iSeedArrSize),
             info->iSecurityLevel,spdlog::to_hex(info->ipVariant,info->ipVariant+128)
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
        if(func.adress()){
            uint8_t result = func(info->seed,(const uint8_t*)info->ipVariant,
                                       key.key,(uint8_t)info->iSeedArrSize);
            key.calRet=KGRE_Ok;
            key.realkeySize=info->iSeedArrSize;
        }
        else
        {
          SPDLOG_DEBUG("Cal key fail,Function find fail!");
          key.calRet=KGRE_FUNCTION_NOTFOUND;
          return;
        }
    }
    SPDLOG_DEBUG("cal key ret:ret = {},real key size={},key={}", ret,key.realkeySize,
                 spdlog::to_hex(key.key,key.key+key.realkeySize));
}

bool readFromShm(tagCalSeedInfo& seed)
{
    HANDLE hMap = ::OpenFileMapping(FILE_MAP_ALL_ACCESS, 0, CALKEY_SHARED_MEMERY_Seed.c_str());
    if(nullptr==hMap)
    {
        std::cout<<"last 1 error:"<<GetLastError();
        SPDLOG_DEBUG("Cal key fail,Open seed mapping fail!");
        return false;
    }
    void* pMemBuffer = ::MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);

    if(pMemBuffer)
    {
        //从共享内存中读数据
        tagCalSeedInfo *mem=(tagCalSeedInfo*)pMemBuffer;
        memcpy(&seed,mem,sizeof(tagCalSeedInfo));
        UnmapViewOfFile(pMemBuffer);
        CloseHandle(hMap);
        return true;
    }
    else
    {
        std::cout<<"map 1 error:"<<GetLastError();
        SPDLOG_DEBUG("Cal key fail,mapping file fail!");
        CloseHandle(hMap);
        return false;
    }
}
bool readInfoFromShanmAndCalKey(tagCalKeyResult& key)
{
    tagCalSeedInfo seed;
    if(!readFromShm(seed))
    {
        key.calRet=KGRE_GET_SEED_FROM_MAP_FAIL;
        return false;
    }
    calKey(&seed,key);
    return true;
}

void sendKey(const tagCalKeyResult& key)
{
    HANDLE hMap = ::OpenFileMapping(PAGE_READWRITE, 0, (LPCWSTR)CALKEY_SHARED_MEMERY_Key.c_str());
    if(hMap==nullptr)
    {
        hMap = ::CreateFileMapping(INVALID_HANDLE_VALUE,
                                   NULL,
                                   PAGE_READWRITE,
                                   false,
                                   sizeof(tagCalKeyResult),
                                   CALKEY_SHARED_MEMERY_Key.c_str());
    }
    void* pMemBuffer = ::MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);
    if(pMemBuffer)
    {
        memcpy(pMemBuffer,&key,sizeof(key));

        tagCalSeedInfo seed;
        bool ret=false;

        do{
           ret=readFromShm(seed);
        }while(ret&&(seed.iSeedArrSize!=0xffff));

        UnmapViewOfFile(pMemBuffer);
        CloseHandle(hMap);
        return;
    }
    else
    {
      std::cout<<"map 2 error:"<<GetLastError();
      CloseHandle(hMap);
      return;
    }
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
    std::wcout<<"path:"<<path<<std::endl;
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
