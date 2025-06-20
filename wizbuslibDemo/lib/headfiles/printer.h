#pragma once

//__declspec(dllexport) void printArea(const std::string& shape, double area);

#ifdef __cplusplus
extern "C"
{
#endif

__declspec(dllexport) void printArea(const char* shape, double area);

#ifdef __cplusplus
}
#endif
