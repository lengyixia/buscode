TEMPLATE = subdirs
DEFINES += QT_MESSAGELOGCONTEXT
SUBDIRS += arxmlLib \
           DyDoip \
           libArxml \

wizbuslib\
libqxtbase\
libqtldf\
libqtfibex\
libqtdbc\
qtcsv\
iEngine_Pro\
libqScintilla\

# BusInsight_Pro

EXAMPLE_PATH += $$PWD/wizbuslib/
EXAMPLE_PATH += $$PWD/libqxtbase/
EXAMPLE_PATH += $$PWD/libqtldf/
EXAMPLE_PATH += $$PWD/libqtfibex/
EXAMPLE_PATH += $$PWD/libqtdbc/
EXAMPLE_PATH += $$PWD/libqScintilla/
EXAMPLE_PATH += $$PWD/qtcsv/
EXAMPLE_PATH += $$PWD/iEngine_Pro/

CONFIG += c++17
CONFIG += resources_big
