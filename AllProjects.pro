TEMPLATE = subdirs
SUBDIRS += AutosarArxmlParser \
           SDeviceDoip \
           EthernetArxmlParser \
           SDeviceSomeip \
           # libpythonqt \   //第三方库手动编译
           # libqScintilla \  //第三方库手动编译
           # libqxtbase \  //第三方库手动编译
           # qtcsv \  //第三方库手动编译
           libqtdbc \
           libqtfibex \
           libqtldf \
           SDeviceDbManager \
           SDeviceSomeip \
           SDeviceLib\

contains(QT_ARCH,x86_64){
SUBDIRS += SDeviceManager\   #进程
           dbcBrowser\
           BusSimulyzer\
           LDF_Browser\
           UdsEcuSimulation\

}

CONFIG += resources_big
CONFIG += ordered



