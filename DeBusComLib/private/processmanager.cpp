#include "processmanager.h"
#include <string>

#include <stdio.h>
#include <thread>
#include <iostream>
#include <vector>

using namespace std;


#if defined(__WIN32__)
const char* DevManagerName = "iEngine_Pro.exe";
const char* CSCalcUdsKeyExeName = "UdsCalcKeyFromSeed_CS.exe";
#include <windows.h>
#include <tlhelp32.h>

std::wstring Utf8ToWchar(const std::string& utf8Str) {
    int len = MultiByteToWideChar(CP_UTF8, 0, utf8Str.c_str(), -1, NULL, 0);
    if (len == 0) {
        return L"";
    }
    std::vector<WCHAR> buffer(len);
    MultiByteToWideChar(CP_UTF8, 0, utf8Str.c_str(), -1, &buffer[0], len);
    return std::wstring(buffer.data());
}

bool launch_DeBusManager(const char *iEnginePath,bool asService)
{
    bool hasStart = false;
    HANDLE hToolHelp32Snapshot;
    hToolHelp32Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 pe = {};
    pe.dwSize= sizeof(PROCESSENTRY32);
    BOOL  isSuccess = Process32First(hToolHelp32Snapshot, &pe);
    while (isSuccess)
    {
        size_t len = WideCharToMultiByte(CP_ACP, 0, pe.szExeFile, wcslen(pe.szExeFile), NULL, 0, NULL, NULL);
        char *des = (char *)malloc(sizeof(char) * (len + 1));
        WideCharToMultiByte(CP_ACP, 0, pe.szExeFile, wcslen(pe.szExeFile), des, len, NULL, NULL);
        des[len] = '\0';
        if (!strcmp(des, DevManagerName))
        {
            hasStart = true;
            free(des);
            break;
        }
        free(des);
        isSuccess = Process32Next(hToolHelp32Snapshot, &pe);
    }
    CloseHandle(hToolHelp32Snapshot);
    cout<<(hasStart?"iEngine is running!":"iEngine is not running")<<endl;
    STARTUPINFO si = {};
    si.cb=sizeof(STARTUPINFO);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOW;
    PROCESS_INFORMATION pi={};
    std::string processName(iEnginePath);
    si.dwFlags = STARTF_USESHOWWINDOW;	// 指定wShowWindow成员有效
    si.wShowWindow = TRUE;			// 此成员设为TRUE的话则显示新建进程的主窗口，
    std::wstring wstr=Utf8ToWchar(processName);
    if(wstr.empty()) //字符转化失败
        return false;
    DWORD dwCreateFlags = 0;
    // 仅在子进程是控制台程序时用CREATE_NEW_PROCESS_GROUP，否则禁用
    // 优先用CREATE_BREAKAWAY_FROM_JOB替代，更适配无控制台场景
    dwCreateFlags = DETACHED_PROCESS          // 脱离控制台
                    | CREATE_BREAKAWAY_FROM_JOB // 彻底脱离LabVIEW的作业对象
                    | CREATE_UNICODE_ENVIRONMENT // 避免编码冲突
                    | CREATE_NO_WINDOW;         // 禁用控制台窗口（替代冲突的CREATE_NEW_PROCESS_GROUP）
    if(!asService)
    {
        bool ret=::CreateProcess(wstr.c_str(),
                                   NULL,
                                   NULL,
                                   NULL,
                                   false,
                                   dwCreateFlags,
                                   NULL,
                                   NULL,
                                   &si,
                                   &pi
                                   );
        if(!hasStart)//之前没启动过
            std::this_thread::sleep_for(std::chrono::milliseconds(2500));
        if(ret)
        {
            if(pi.hThread != NULL && pi.hThread != INVALID_HANDLE_VALUE)
            {
                CloseHandle(pi.hThread);
                pi.hThread=nullptr;
            }
            if (pi.hProcess != NULL && pi.hProcess != INVALID_HANDLE_VALUE)
            {
                CloseHandle(pi.hProcess);
                pi.hProcess=nullptr;
            }
        }
        return ret;
    }
    else{
        //参数前必须有个空格
        std::wstring argv=L" -hide";
        bool ret=::CreateProcess(wstr.c_str(),
                                   const_cast<LPWSTR>(argv.c_str()),
                                   NULL,
                                   NULL,
                                   false,
                                   dwCreateFlags,
                                   NULL,
                                   NULL,
                                   &si,
                                   &pi
                                   );
        if(!hasStart)//之前没启动过
            std::this_thread::sleep_for(std::chrono::milliseconds(2500));
        if(ret)
        {
            if(pi.hThread != NULL && pi.hThread != INVALID_HANDLE_VALUE)
            {
                CloseHandle(pi.hThread);
                pi.hThread=nullptr;
            }
            if (pi.hProcess != NULL && pi.hProcess != INVALID_HANDLE_VALUE)
            {
                CloseHandle(pi.hProcess);
                pi.hProcess=nullptr;
            }
        }
        return ret;
    }
}

#elif defined(__linux__)
#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
const char* DevManagerName="iEngine_Pro";
bool checkIengineRun()
{
    DIR           *dir;
    struct dirent *entry;
    char           path[512];
    char           comm[256];
    FILE          *fp;

    // 打开/proc目录
    dir = opendir("/proc");
    if (dir == NULL) {
        perror("opendir failed");
        return false;
    }

    // 遍历目录项
    while ((entry = readdir(dir)) != NULL) {
        // 检查目录项名称是否为数字（进程ID）
        if (entry->d_type == DT_DIR && strtol(entry->d_name, NULL, 10) > 0) {
            // 构建comm文件的路径
            snprintf(path, sizeof(path), "/proc/%s/comm", entry->d_name);

            // 打开comm文件
            fp = fopen(path, "r");
            if (fp == NULL) {
                continue;
            }

            // 读取comm文件的内容（进程名称）
            if (fgets(comm, sizeof(comm), fp) != NULL) {
                // 移除换行符并打印进程名称
                comm[strcspn(comm, "\n")] = 0;
                // printf("PID: %s, Comm: %s\n", entry->d_name, comm);
                if(string(comm)==string(DevManagerName))
                {
                  fclose(fp);
                    return true;
                }
            }

            // 关闭comm文件
            fclose(fp);
        }
    }

    // 关闭/proc目录
    closedir(dir);
    return false;
}

bool launch_DeBusManager(const char *iEnginePath,bool asService) {

    // if(checkIengineRun())
    //     return true;

    pid_t pid = fork();
    switch(pid)
    {
    case -1:
        perror("fork failed");
        return false;
        break;
    case 0:
    {
        string para=asService?"-hide":"";
        //这是在子进程中，调用execlp切换为ps进程
        int ret=execl(iEnginePath,DevManagerName,para.c_str(),NULL);
        if(ret==-1)
            exit(-1);
        break;
    }
    default:
        //这是在父进程中，休眠1500毫秒，等待子进程启动
        std::this_thread::sleep_for(std::chrono::milliseconds(2500));
        // pid = wait(&stat);
        // printf("Child has finished: PID = %d\n", pid);
        // //检查子进程的退出状态
        // if(WIFEXITED(stat))
        //     printf("Child exited with code %d\n", WEXITSTATUS(stat));
        // else
        //     printf("Child terminated abnormally\n");
        // printf("Parent, ps Done\n");
        // break;

    }

    return true;
}
#endif

bool launch_CSCalcKeyServer(const char *exePath, int port, const char *dllPath)
{
    bool hasStart = false;
    HANDLE hToolHelp32Snapshot;
    hToolHelp32Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 pe = {};
    pe.dwSize= sizeof(PROCESSENTRY32);
    BOOL  isSuccess = Process32First(hToolHelp32Snapshot, &pe);
    while (isSuccess)
    {
        size_t len = WideCharToMultiByte(CP_ACP, 0, pe.szExeFile, wcslen(pe.szExeFile), NULL, 0, NULL, NULL);
        char *des = (char *)malloc(sizeof(char) * (len + 1));
        WideCharToMultiByte(CP_ACP, 0, pe.szExeFile, wcslen(pe.szExeFile), des, len, NULL, NULL);
        des[len] = '\0';
        if (!strcmp(des, CSCalcUdsKeyExeName))
        {
            hasStart = true;
            free(des);
            break;
        }
        free(des);
        isSuccess = Process32Next(hToolHelp32Snapshot, &pe);
    }
    CloseHandle(hToolHelp32Snapshot);
    if(!hasStart)
    {
        cout<<"CSCalcUdsKeyServer is not running"<<endl;
        STARTUPINFO si = {};
        si.cb=sizeof(STARTUPINFO);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_SHOW;
        PROCESS_INFORMATION pi={};
        std::string processName(CSCalcUdsKeyExeName);
        si.dwFlags = STARTF_USESHOWWINDOW;	// 指定wShowWindow成员有效
        si.wShowWindow = TRUE;			// 此成员设为TRUE的话则显示新建进程的主窗口，
        std::wstring wstr=Utf8ToWchar(processName);
        if(wstr.empty()) //字符转化失败
            return false;
        DWORD dwCreateFlags = 0;
        // 仅在子进程是控制台程序时用CREATE_NEW_PROCESS_GROUP，否则禁用
        // 优先用CREATE_BREAKAWAY_FROM_JOB替代，更适配无控制台场景
        dwCreateFlags = DETACHED_PROCESS          // 脱离控制台
                        | CREATE_BREAKAWAY_FROM_JOB // 彻底脱离LabVIEW的作业对象
                        | CREATE_UNICODE_ENVIRONMENT // 避免编码冲突
                        | CREATE_NO_WINDOW;         // 禁用控制台窗口（替代冲突的CREATE_NEW_PROCESS_GROUP）
        //参数前必须有个空格
        std::wstring argv=L" ";
        argv.append(std::to_wstring(port));
        argv.append(L" ");
        wstr += std::wstring(dllPath, dllPath + strlen(dllPath));
        bool ret=::CreateProcess(wstr.c_str(),
                                   const_cast<LPWSTR>(argv.c_str()),
                                   NULL,
                                   NULL,
                                   false,
                                   dwCreateFlags,
                                   NULL,
                                   NULL,
                                   &si,
                                   &pi
                                   );
        if(ret)
        {
            if(pi.hThread != NULL && pi.hThread != INVALID_HANDLE_VALUE)
            {
                CloseHandle(pi.hThread);
                pi.hThread=nullptr;
            }
            if (pi.hProcess != NULL && pi.hProcess != INVALID_HANDLE_VALUE)
            {
                CloseHandle(pi.hProcess);
                pi.hProcess=nullptr;
            }


        }
        return ret;
    }
    else
    {

    }

}
