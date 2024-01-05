
QT += concurrent
QT += core xml network

HEADERS +=                    \
  $$PWD/src/PythonQt.h                  \
  $$PWD/src/PythonQtStdDecorators.h     \
  $$PWD/src/PythonQtClassInfo.h         \
  $$PWD/src/PythonQtImporter.h          \
  $$PWD/src/PythonQtObjectPtr.h         \
  $$PWD/src/PythonQtProperty.h          \
  $$PWD/src/PythonQtSignal.h            \
  $$PWD/src/PythonQtSlot.h              \
  $$PWD/src/PythonQtSlotDecorator.h     \
  $$PWD/src/PythonQtStdIn.h             \
  $$PWD/src/PythonQtStdOut.h            \
  $$PWD/src/PythonQtMisc.h              \
  $$PWD/src/PythonQtMethodInfo.h        \
  $$PWD/src/PythonQtImportFileInterface.h \
  $$PWD/src/PythonQtConversion.h        \
  $$PWD/src/PythonQtSignalReceiver.h    \
  $$PWD/src/PythonQtInstanceWrapper.h   \
  $$PWD/src/PythonQtClassWrapper.h \
  $$PWD/src/PythonQtCppWrapperFactory.h \
  $$PWD/src/PythonQtQFileImporter.h     \
  $$PWD/src/PythonQtQFileImporter.h     \
  $$PWD/src/PythonQtVariants.h          \
  $$PWD/src/gui/PythonQtScriptingConsole.h    \
  $$PWD/src/PythonQtSystem.h \
  $$PWD/src/PythonQtUtils.h \
  $$PWD/src/PythonQtBoolResult.h \
  $$PWD/src/PythonQtThreadSupport.h \


SOURCES +=                    \
  $$PWD/src/PythonQtStdDecorators.cpp   \

LIB_NAME = libpythonqt
message(LIB_NAME:$$LIB_NAME)

LIBS += -L$$PWD -l$$LIB_NAME

INCLUDEPATH += $$PWD
LIBS += -L$$PWD -lpython3 -lpython38
