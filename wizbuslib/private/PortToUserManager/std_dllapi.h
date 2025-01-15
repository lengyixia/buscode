#pragma once

#include <windows.h>

namespace StlDllLoad {
class AbstractFunction
{
public:
    using Adress = void(*)();
    AbstractFunction(HMODULE moduleHandel, const char *funcName)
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
            auto p = reinterpret_cast<void *>(GetProcAddress(m_moduleHandle, name));
            m_funcAdress = reinterpret_cast<Adress>(p);
        }
    }    
    HMODULE m_moduleHandle{nullptr};
    const char *m_funcName;
};

template<typename ReturnType, typename... Args>
class Function : public AbstractFunction
{
public:

    using FunctionPointer =  ReturnType(*)(Args...);

    Function(HMODULE module, const char *funcName)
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

