
QT += concurrent
QT += core xml network

#isEmpty(SKELETON_BUILD_TREE) {
#    sub_dir = $$_PRO_FILE_PWD_
#    sub_dir ~= s,^$$re_escape($$PWD),,
#    SKELETON_BUILD_TREE = $$clean_path($$OUT_PWD)
#    SKELETON_BUILD_TREE ~= s,$$re_escape($$sub_dir)$,,
#}

#SKELETON_APP_PATH = $$SKELETON_BUILD_TREE/bin
#DESTDIR = SKELETON_APP_PATH

#LIB_SRCPATH = $$PWD/src/

#message($$PWD/src/)
#PROJECT_LIBDIR = $$DESTDIR
#PROJECT_BINDIR = $$DESTDIR

#include ( $$LIB_SRCPATH/src.pri )
##message($$PROJECT_BINDIR)

##TEMPLATE += fakelib
##LIB_NAME = $$qtLibraryTarget(libpythonqt)
#LIB_NAME = libpythonqt
##TEMPLATE -= fakelib
#message(LIB_NAME:$$LIB_NAME)

#LIBS += -L$$PWD -l$$LIB_NAME

##!pythonqt-buildlib{
##    INCLUDEPATH += $$LIB_SRCPATH

##    #DEFINES += LOG4QT_IMPORTS
##    LIBS +=  -L$$PWD -l$$LIB_NAME
##}else{
#    CONFIG += qt
#    CONFIG -= flat

#    mingw:QMAKE_CXXFLAGS+=-Wa,-mbig-obj

#    !contains(DEFINES, PYTHONQT_STATIC) {
#        DEFINES += PYTHONQT_LIBRARY
#    }

#    DEFINES += PYTHONQT_CATCH_ALL_EXCEPTIONS

#    contains(QT_MAJOR_VERSION, 5) {
#      QT += widgets core-private
#    }

#    # Qt 5.4 adds this option, but this is not compatible with the Python API
#    QMAKE_CXXFLAGS_RELEASE -= -Zc:strictStrings

#    INCLUDEPATH += $$LIB_SRCPATH


#    include ( $$PWD/build/common.prf )
#    include ( $$PWD/build/python.prf )
#    TARGET = $$replace(TARGET, PythonXY, Python$${PYTHON_VERSION})
#    TARGET = $$replace(TARGET, QtXY, Qt$${QT_MAJOR_VERSION}$${QT_MINOR_VERSION})




#    include($${PYTHONQT_GENERATED_PATH}/com_trolltech_qt_core_builtin/com_trolltech_qt_core_builtin.pri)
#    include($${PYTHONQT_GENERATED_PATH}/com_trolltech_qt_gui_builtin/com_trolltech_qt_gui_builtin.pri)

#    unix {
#      CONFIG += create_pc create_prl no_install_prl
#      QMAKE_PKGCONFIG_NAME = $${TARGET}
#      QMAKE_PKGCONFIG_DESCRIPTION = Dynamic Python binding for the Qt framework
#      QMAKE_PKGCONFIG_PREFIX = $$INSTALLBASE
#      QMAKE_PKGCONFIG_LIBDIR = $$target.path
#      QMAKE_PKGCONFIG_INCDIR = $$headers.path
#      QMAKE_PKGCONFIG_INCDIR += $$PREFIX/include/PythonQt5
#      QMAKE_PKGCONFIG_VERSION = $$VERSION
#    }

#    unix: target.path = /lib
#    win32: target.path = /

#    headers.files = $${HEADERS} $$PWD/PythonQtPythonInclude.h
#    headers.path = /include

#    INSTALLS += target headers

##}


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
#  $$PWD/src/PythonQt.cpp                \
#  $$PWD/src/PythonQtClassInfo.cpp       \
#  $$PWD/src/PythonQtImporter.cpp        \
#  $$PWD/src/PythonQtObjectPtr.cpp       \
#  $$PWD/src/PythonQtProperty.cpp        \
#  $$PWD/src/PythonQtStdIn.cpp           \
#  $$PWD/src/PythonQtStdOut.cpp          \
#  $$PWD/src/PythonQtSignal.cpp          \
#  $$PWD/src/PythonQtSlot.cpp            \
#  $$PWD/src/PythonQtSlotDecorator.cpp   \
#  $$PWD/src/PythonQtMisc.cpp            \
#  $$PWD/src/PythonQtMethodInfo.cpp      \
#  $$PWD/src/PythonQtConversion.cpp      \
#  $$PWD/src/PythonQtSignalReceiver.cpp  \
#  $$PWD/src/PythonQtInstanceWrapper.cpp \
#  $$PWD/src/PythonQtQFileImporter.cpp   \
#  $$PWD/src/PythonQtClassWrapper.cpp    \
#  $$PWD/src/PythonQtBoolResult.cpp      \
#  $$PWD/src/gui/PythonQtScriptingConsole.cpp \
#  $$PWD/src/PythonQtThreadSupport.cpp \

LIB_NAME = libpythonqt
#TEMPLATE -= fakelib
message(LIB_NAME:$$LIB_NAME)

LIBS += -L$$PWD -l$$LIB_NAME

INCLUDEPATH += $$PWD
LIBS += -L$$PWD -lpython3 -lpython38
