
TARGET = dbc_browser
TEMPLATE = app

include(src/dbcBrowser.pri)
include(../common.pri)

LIBS += -L$$lib_out_dir \
        -llibqtdbc      \
        -llibqxtbase    \

INCLUDEPATH += $$PWD/../libqtdbc/inc
INCLUDEPATH += $$PWD/../libqxtbase

#使用DEPLOY编译后拷贝文件
contains(CONFIG,build_for_deploy){
# 调用父项目的命令模板，用 eval 解析函数调用，传入子项目的参数（执行拷贝）
COPY_SRC=$$DESTDIR_TARGET
COPY_DST=$$DEST_COPY_DIR
eval(COPY_CMD = $$COPY_TEMPLATE($$COPY_SRC, $$COPY_DST))
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
QMAKE_POST_LINK += $$COPY_CMD
}
