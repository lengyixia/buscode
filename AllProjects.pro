TEMPLATE = subdirs
SUBDIRS += AutosarArxmlParser \
           DeBusDoip \
           EthernetArxmlParser \
           DeBusSomeip \
           # libpythonqt \   //第三方库手动编译
           # libqScintilla \  //第三方库手动编译
           # libqxtbase \  //第三方库手动编译
           # qtcsv \  //第三方库手动编译
           libqtdbc \
           libqtfibex \
           libqtldf \
           DeBusDbManager \
           DeBusComLib\

contains(QT_ARCH,x86_64){
SUBDIRS += iEngine_Pro\   #进程
           dbcBrowser\
           DeBusExplorer\
           LDF_Browser\
           UdsEcuSimulation\

}

CONFIG += resources_big
CONFIG += ordered



