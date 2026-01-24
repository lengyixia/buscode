#pragma once

#if defined(WIN32)
#include <windows.h>
typedef HMODULE  MODULE_HANDLE;
typedef DWORD LDERRCODE;
#endif

#if defined(__linux__)
typedef void *  MODULE_HANDLE;
typedef char* LDERRCODE;
#include <dlfcn.h>
#endif

namespace StlDllLoad {
class AbstractFunction
{
public:
    using Adress = void(*)();
    AbstractFunction(MODULE_HANDLE moduleHandel, const char *funcName)
        : m_moduleHandle(moduleHandel)
        , m_funcName{funcName}
    {}
    ~AbstractFunction()
    {

    }

    void resolveFunction()
    {
        if(m_funcName) {
            getProcAdress(m_funcName);
        }
    }

    const char *name() const {return m_funcName;}
    Adress adress() const {return m_funcAdress;}

protected:
    Adress m_funcAdress{nullptr};


private:
    void getProcAdress(const char *name)
    {
        if (m_moduleHandle != nullptr) {
#ifdef __WIN32__
            auto p = reinterpret_cast<void *>(GetProcAddress(m_moduleHandle, name));
#elif __linux__
            auto p = reinterpret_cast<void *>(dlsym(m_moduleHandle, name));
#endif
            m_funcAdress = reinterpret_cast<Adress>(p);
        }
    }    
    MODULE_HANDLE m_moduleHandle{nullptr};
    const char *m_funcName;
};

template<typename ReturnType, typename... Args>
class StlFunction : public AbstractFunction
{
public:

    using FunctionPointer =  ReturnType(*)(Args...);

    StlFunction(MODULE_HANDLE module, const char *funcName)
        : AbstractFunction{module, funcName}
    {}
    ReturnType operator()(Args... arguments)
    {
        if(m_funcAdress)
            return reinterpret_cast<FunctionPointer>(m_funcAdress)(arguments...);
        else
        {
            resolveFunction();
            return reinterpret_cast<FunctionPointer>(m_funcAdress)(arguments...);
        }
    }
};

}

namespace StlDllLoadByPath
{
class AbstractFunction
{
public:
    using Adress = void(*)();
    AbstractFunction(const char *moduleName, const char *funcName)
        : m_moduleName(moduleName)
        , m_funcName{funcName}
    {}

    ~AbstractFunction()
    {
        if (m_moduleHandle) {
#ifdef _WIN32
            FreeLibrary(m_moduleHandle);
#else
            dlclose (m_moduleHandle);
#endif
        }
    }

    void resolveFunction()
    {
        if(m_funcName) {
            getProcAdress(m_funcName);
        }
    }

    const char *name() const {return m_funcName;}
    Adress adress() const {return m_funcAdress;}

protected:
    Adress m_funcAdress{nullptr};


private:
    void getProcAdress(const char *name)
    {
#ifdef _WIN32
        m_moduleHandle = LoadLibraryA(m_moduleName);
#else
       m_moduleHandle=dlopen(m_moduleName, RTLD_NOW|RTLD_GLOBAL);
#endif
        if (m_moduleHandle != nullptr) {
#ifdef _WIN32
            auto p = reinterpret_cast<void *>(GetProcAddress(m_moduleHandle, name));
#else
            auto p = reinterpret_cast<void *>(dlsym(m_moduleHandle, name));
#endif
            m_funcAdress = reinterpret_cast<Adress>(p);
        }

    }

    const char *m_moduleName;
    const char *m_funcName;
    MODULE_HANDLE m_moduleHandle{nullptr};
};

template<typename ReturnType, typename... Args>
class StlFunction : public AbstractFunction
{
public:

    using FunctionPointer =  ReturnType(*)(Args...);

    StlFunction(const char *moduleName, const char *funcName)
        : AbstractFunction{moduleName, funcName}
    {}

    ReturnType operator()(Args... arguments)
    {
        if(m_funcAdress)
            return reinterpret_cast<FunctionPointer>(m_funcAdress)(arguments...);
        else
        {
            resolveFunction();
            return reinterpret_cast<FunctionPointer>(m_funcAdress)(arguments...);
        }
    }
};
}

