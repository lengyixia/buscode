TEMPLATE = subdirs
SUBDIRS += AutosarArxmlParser \
           DyDoip \
           EthernetArxmlParser \
           DySomeip \
           # libpythonqt \
           # libqScintilla \  //第三方库手动编译
           # libqxtbase \  //第三方库手动编译
           # libqxtbase \  //第三方库手动编译
           # libqtdbc \
           # libqtfibex \
           # libqtldf \
           # wizbusDbManager \
           # libqxtbase \
           # DySomeip \
           # wizbuslib\
           # iEngine_Pro\   #进程
           # dbcBrowser\
           # BusInsight_Pro\
           # LDF_Browser\
           # UdsEcuSimulation\

AutosarArxmlParser.CONFIG += buildfordeploy
CONFIG += c++17
CONFIG += resources_big
CONFIG += ordered

##定义拷贝文件函数模板
defineTest(copy_file_template) {
    src = $$1  # 子项目传递的源文件路径
    dest = $$2  # 子项目传递的目标路径
    win32 {
        # Windows 拷贝命令（/Y 表示覆盖）
        return("copy /Y $$quote($$src) $$quote($$dest)")
    }
    unix {
        # Linux/macOS 拷贝命令（-f 表示强制覆盖）
        return("cp -f $$src $$dest")
    }
}

release {
win32{
message(!!!!!!!!build to deploy!)
    DEST_COPY_DIR = $$PWD/../make-out/SimulyzerRelease
    ##在链接开始前先创建目标目录
    QMAKE_PRE_LINK += mkdir $$quote($$DEST_COPY_DIR) 2>nul &
    for(subdir, SUBDIRS) {
        # 1. 为每个子项目设置目标文件拷贝目录
        message(@@@@@@@@@@@@@@$$subdir)
        $${subdir}.CONFIG += buildfordeploy
        $${subdir}.DEST_COPY_DIR = $$DEST_COPY_DIR
        #传递拷贝模板
        $${subdir}.COPY_TEMPLATE = $$copy_file_template

    #     # 2. 为每个子项目设置 release 模式的输出目录
    #     $${subdir}.release_DESTDIR = $$RELEASE_OUTPUT

    #     # 3. 传递公共编译宏（所有子项目共享）
    #     $${subdir}.DEFINES += PROJECT_VERSION=1.0.0

    #     # 4. 传递公共头文件路径
    #     $${subdir}.INCLUDEPATH += $$PWD/common/include
    }
}
unix{
 #待补充
}
}


