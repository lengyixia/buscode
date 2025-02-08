#include "processmanager.h"
#include <string>

#include <stdio.h>
#include <thread>

using namespace std;
const char* iEngineName="iEngine_Pro.exe";

#if defined(__WIN32__)
#include <windows.h>
#include <tlhelp32.h>
bool launch_iEngine(const char *iEnginePath,bool asService) {
    bool res = false;
    HANDLE hToolHelp32Snapshot;
    hToolHelp32Snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 pe = { sizeof(PROCESSENTRY32) };
    BOOL  isSuccess = Process32First(hToolHelp32Snapshot, &pe);
    while (isSuccess)
    {
        size_t len = WideCharToMultiByte(CP_ACP, 0, pe.szExeFile, wcslen(pe.szExeFile), NULL, 0, NULL, NULL);
        char *des = (char *)malloc(sizeof(char) * (len + 1));
        WideCharToMultiByte(CP_ACP, 0, pe.szExeFile, wcslen(pe.szExeFile), des, len, NULL, NULL);
        des[len] = '\0';
        if (!strcmp(des, iEngineName))
        {
            res = true;
            free(des);
            break;
        }
        free(des);
        isSuccess = Process32Next(hToolHelp32Snapshot, &pe);
    }
    CloseHandle(hToolHelp32Snapshot);
    if (!res) {
        STARTUPINFO si = { sizeof(si) };
        PROCESS_INFORMATION pi;
        std::string processName(iEnginePath);
        si.dwFlags = STARTF_USESHOWWINDOW;	// 指定wShowWindow成员有效
        si.wShowWindow = TRUE;			// 此成员设为TRUE的话则显示新建进程的主窗口，
        std::wstring wstr(processName.begin(),processName.end());       
        if(!asService)
        {
            bool ret=::CreateProcess(wstr.c_str(),
                                     NULL,
                                     NULL,
                                     NULL,
                                     false,
                                     DETACHED_PROCESS,
                                     NULL,
                                     NULL,
                                     &si,
                                     &pi
                                     );
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            return ret;
        }
        else{
            std::wstring argv=L"-hide";
            wstr=wstr+L" "+argv;
            bool ret=::CreateProcess(NULL,
                                     const_cast<LPWSTR>(wstr.c_str()),
                                     NULL,
                                     NULL,
                                     false,
                                     DETACHED_PROCESS,
                                     NULL,
                                     NULL,
                                     &si,
                                     &pi
                                     );

            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            return ret;
        }
    }
    return res;
}

#elif defined(__linux__)
bool launch_iEngine(const char *iEnginePath,bool asService) {

    return true;
}
#endif
