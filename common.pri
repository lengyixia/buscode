
install_dir =
out_dir =

#greaterThan(QT_MAJOR_VERSION,5):QT += core5compat
msvc*: {
    QMAKE_CFLAGS *= /utf-8
    QMAKE_CXXFLAGS *= /utf-8
    DEFINES+= _WINSOCKAPI_
}

#避免同时生成debug和release目录
CONFIG -= debug_and_release

cpubit=x64
COPYCMD = copy
COPYCMDOP = /y
MKDIROP =
win32{
    contains(QT_ARCH,i386) {
        cpubit=x86
        out_dir = $$PWD/../make-out/Qt$${QT_VERSION}$${cpubit}
        msvc*:{

            out_dir = $$PWD/../make-out/msvc_$${cpubit}
        }
    }else {
        out_dir = $$PWD/../make-out/Qt$${QT_VERSION}$${cpubit}
        msvc*:{
            out_dir = $$PWD/../make-out/msvc_$${cpubit}
        }
        }
}
unix{
    CONFIG += plugin
    ARCH=desktop
    COPYCMD=cp
    COPYCMDOP = -f
    MKDIROP = -p
    contains(QT_ARCH,arm|arm64){
        ARCH=arm
    }
    contains(QT_ARCH,i386) {
        cpubit=x86
        out_dir = /home/guang/LinuxQtPrograme/make-out/$${ARCH}/Qt$${QT_VERSION}$${cpubit}
    }else {       
        out_dir = /home/guang/LinuxQtPrograme/make-out/$${ARCH}/Qt$${QT_VERSION}$${cpubit}
        }

}

fin_out_dir =
CONFIG(debug, debug|release) {
    fin_out_dir = $$out_dir/debug/bin
} else {
    fin_out_dir = $$out_dir/release/bin
}

lib_out_dir = $$fin_out_dir
# CONFIG(debug, debug|release) {
#     lib_out_dir = $$out_dir/debug/lib
# } else {
#     lib_out_dir = $$out_dir/release/lib
# }

dirver_out_dir = $$fin_out_dir
# CONFIG(debug, debug|release) {
#     dirver_out_dir = $$out_dir/debug/driver
# } else {
#     dirver_out_dir = $$out_dir/release/driver
# }

mid_out_dir = $$out_dir/mid

TARGETEXTNAME =
TARGETPRIFIX =
contains(TEMPLATE, app ) {
win32{
TARGETEXTNAME = .exe
}
DESTDIR = $$fin_out_dir
}else {
win32{
TARGETEXTNAME= .dll
}else{
TARGETEXTNAME= .so
TARGETPRIFIX = lib
}
DESTDIR =  $$lib_out_dir
}

#mahg 添加：
#在编译器在代码中获取生成物的名称：用于获取动态库自身的路径
DEFINES += BUILD_OUTPUT_NAME=\\\"$${TARGET}$${TARGETEXTNAME}\\\"
OUTPUT_NAME=\\\"$${TARGET}$${TARGETEXTNAME}\\\"
message(DEFS:$${DEFINES})

APP_LIB_PATH           =  $$lib_out_dir
APP_DRIVER_PATH        =  $$dirver_out_dir

##区分debug和release
build_type =
!contains(DEFINES,MIX_DEBUG_RELEASE){
   CONFIG(debug, debug|release) {
       build_type = debug
   } else {
       build_type = release
   }
}else{
   build_type = mixed
}

OBJECTS_DIR = $$mid_out_dir/$$TARGET/$$build_type
MOC_DIR     = $$mid_out_dir/$$TARGET/$$build_type
RCC_DIR     =  $$mid_out_dir/$$TARGET/$$build_type
UI_DIR      =  $$mid_out_dir/$$TARGET/$$build_type

message(middir:$$UI_DIR)

contains(QT_ARCH,arm64) {
#shezhi  bushu de lujing
    contains(TEMPLATE, app ) {
        target.path = /home/DyPrograme
    }else {
           contains(DEFINES, SCY_DRIVER ) {
                target.path = /home/wizbus/driver/
            }else {
                target.path = /home/wizbus/lib/
            }
    }
    INSTALLS += target
}

message("app out path:"$$fin_out_dir)
message("lib out path:"$$APP_LIB_PATH)
message("dirver out path:"$$APP_DRIVER_PATH)
message("intall target path:"$$target.path)

##定义拷贝文件函数模板
defineTest(copy_file_to_deploy) {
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

DEST_COPY_DIR = $$PWD/../make-out/SimulyzerRelease/$${cpubit}
unix{
    DEST_COPY_DIR=/home/guang/LinuxQtPrograme/make-out/SimulyzerRelease/$${ARCH}/Qt$${QT_VERSION}$${cpubit}/
}

CONFIG(release, debug|release){
##在链接开始前先创建目标目录
QMAKE_PRE_LINK += mkdir $${MKDIROP} $$quote($$DEST_COPY_DIR) 2>nul &
message(DEST_COPY_DIR:$$DEST_COPY_DIR)
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
FILENAME=$${TARGETPRIFIX}$${TARGET}$${TARGETEXTNAME}
message(FILENAME:$$FILENAME)
FILEFULLPATH=$${fin_out_dir}/$${FILENAME}
DESTFILEFULLPATH=$${DEST_COPY_DIR}/$${FILENAME}
message(destfilename:$$FILENAME)
win32{
FILEFULLPATH = $$replace(FILEFULLPATH, /, \\)
DEST_COPY_DIR = $$replace(DEST_COPY_DIR, /, \\)
}

MSPACER =
contains(DEFINES,MAKESYMBLEINFO){
#编译release时保留符号表再剥离符号文件到独立的文件
CONFIG += force_debug_info
QMAKE_STRIP = echo
# 3. 配置编译/链接参数：生成完整调试符号（GCC/Clang/MinGW）
# 编译选项：-g/ -ggdb 生成完整调试符号，-O2 保留 Release 优化（可改为 -O0 调试用）
QMAKE_CXXFLAGS_RELEASE += -g -ggdb -O2
QMAKE_CFLAGS_RELEASE += -g -ggdb -O2  # 有 C 代码需加
# 链接选项：必须加 -g，否则链接时会丢弃编译生成的符号
QMAKE_LFLAGS_RELEASE += -g -ggdb

MSPACER = &&
#剥离调试信息为单独的文件
QMAKE_POST_LINK += $$quote(objcopy --only-keep-debug $${FILEFULLPATH} $${DEST_COPY_DIR}/$${TARGET}$${MAJOR_VERSION}_$${MINOR_VERSION}_$${RELEASE_VERSION}.debug)
#剥离调试信息
QMAKE_POST_LINK += $$quote(&& objcopy --strip-debug \"$${FILEFULLPATH}\")
#强制刷新缓存
QMAKE_POST_LINK += $$quote(&& ping -n 2 127.0.0.1 > nul)
}

QMAKE_POST_LINK += $$quote($${MSPACER} $${COPYCMD} $${COPYCMDOP} \"$${FILEFULLPATH}\" \"$${DEST_COPY_DIR}\");
}
