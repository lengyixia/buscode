
install_dir =
out_dir =

#greaterThan(QT_MAJOR_VERSION,5):QT += core5compat
msvc*: {
    QMAKE_CFLAGS *= /utf-8
    QMAKE_CXXFLAGS *= /utf-8
    DEFINES+= _WINSOCKAPI_
}

cpubit=x64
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
    QMAKE_CXXFLAGS += -g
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

CONFIG(release, debug|release){
##在链接开始前先创建目标目录
QMAKE_PRE_LINK += mkdir $$quote($$DEST_COPY_DIR) 2>nul &
message(DEST_COPY_DIR:$$DEST_COPY_DIR)
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
FILENAME=$${TARGET}$${TARGETEXTNAME}
FILEFULLPATH=$${fin_out_dir}/$${FILENAME}
DESTFILEFULLPATH=$${DEST_COPY_DIR}/$${FILENAME}
message(destfilename:$$FILENAME)
FILEFULLPATH = $$replace(FILEFULLPATH, /, \\)
DEST_COPY_DIR = $$replace(DEST_COPY_DIR, /, \\)
QMAKE_POST_LINK += $$quote(copy /y \"$${FILEFULLPATH}\" \"$${DEST_COPY_DIR}\");
}
