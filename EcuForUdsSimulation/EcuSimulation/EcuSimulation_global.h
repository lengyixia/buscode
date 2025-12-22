#pragma once
#include <cstdint>
#if defined(_WIN32)
#  if defined(ECUSIMULATION_LIBRARY)
#    define ECUSIMULATION_EXPORT __declspec(dllexport)
#  else
#    define ECUSIMULATION_EXPORT __declspec(dllimport)
#  endif
#else
#  define ECUSIMULATION_EXPORT
#endif
