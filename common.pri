
install_dir =
out_dir =

#greaterThan(QT_MAJOR_VERSION,5):QT += core5compat
msvc*: {
    QMAKE_CFLAGS *= /utf-8
    QMAKE_CXXFLAGS *= /utf-8
    DEFINES+= _WINSOCKAPI_
}

win32{
    contains(QT_ARCH,i386) {      
        out_dir = $$PWD/../make-out/Qt$${QT_VERSION}x86
        msvc*:{

            out_dir = $$PWD/../make-out/msvc_x86
        }
    }else {
        out_dir = $$PWD/../make-out/Qt$${QT_VERSION}x64
        msvc*:{
            out_dir = $$PWD/../make-out/msvc_x64
        }
        }
}
unix{
    CONFIG += plugin

    # contains(QT_ARCH,x86_64) {
    #     out_dir = $$PWD/../make-out-linux/x64
    # }else {
    #     out_dir = $$PWD/../make-out-linux/x86
    #     }
    ARCH=desktop
    contains(QT_ARCH,arm|arm64){
        ARCH=arm
    }
    contains(QT_ARCH,i386) {
        out_dir = /home/guang/make-out/$${ARCH}/Qt$${QT_VERSION}x86
    }else {       
        out_dir = /home/guang/make-out/$${ARCH}/Qt$${QT_VERSION}x64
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

contains(TEMPLATE, app ) {
DESTDIR = $$fin_out_dir
}else {
DESTDIR =  $$lib_out_dir
}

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
    contains(TEMPLATE, app ) {
        target.path = /home/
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

