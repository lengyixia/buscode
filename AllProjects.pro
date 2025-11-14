TEMPLATE = subdirs
SUBDIRS += AutosarArxmlParser \
           DyDoip \
           EthernetArxmlParser \
           DySomeip \
           # libpythonqt \   //第三方库手动编译
           # libqScintilla \  //第三方库手动编译
           # libqxtbase \  //第三方库手动编译
           # qtcsv \  //第三方库手动编译
           libqtdbc \
           libqtfibex \
           libqtldf \
           wizbusDbManager \
           DySomeip \
           wizbuslib\
           iEngine_Pro\   #进程
           dbcBrowser\
           BusInsight_Pro\
           LDF_Browser\
           UdsEcuSimulation\

CONFIG += resources_big
CONFIG += ordered



