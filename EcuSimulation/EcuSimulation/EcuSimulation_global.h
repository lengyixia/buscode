#pragma once

#include <QtCore/qglobal.h>

#if defined(ECUSIMULATION_LIBRARY)
#  define ECUSIMULATION_EXPORT Q_DECL_EXPORT
#else
#  define ECUSIMULATION_EXPORT Q_DECL_IMPORT
#endif
