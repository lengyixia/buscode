QT       += core gui xml
QT += network
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
INCLUDEPATH += $$PWD/core
INCLUDEPATH += $$PWD/simplecontrols
INCLUDEPATH += $$PWD/simplecontrols/panel
INCLUDEPATH += $$PWD/configurepage
INCLUDEPATH += $$PWD/monitorpage
INCLUDEPATH += $$PWD/simulationpage
INCLUDEPATH += $$PWD/simulationpage/can
INCLUDEPATH += $$PWD/nodeconfiguration
INCLUDEPATH += $$PWD/nodeconfiguration/can
INCLUDEPATH += $$PWD/uds
INCLUDEPATH += $$PWD/projectManager
INCLUDEPATH += $$PWD/devicesetting
INCLUDEPATH += $$PWD/libqtfibex
INCLUDEPATH += $$PWD/script
INCLUDEPATH += $$PWD/libqScintilla
INCLUDEPATH += $$PWD/libqScintilla/src/Qsci
INCLUDEPATH += $$PWD/libqtfibex/inc
INCLUDEPATH += $$PWD/libqtfibex/src
INCLUDEPATH += $$PWD/xbase
INCLUDEPATH += $$PWD/libqtdbc
INCLUDEPATH += $$PWD/libqtdbc/inc
INCLUDEPATH += $$PWD/libqtdbc/src
INCLUDEPATH += $$PWD/libqtldf/inc
INCLUDEPATH += $$PWD/libqtldf
INCLUDEPATH += $$PWD/libqScintilla
INCLUDEPATH += $$PWD/libqScintilla/src/Qsci

DEPENDPATH += $$PWD/libqScintilla/src/Qsci


INCLUDEPATH += $$PWD/libbinlog/include
DEPENDPATH += $$PWD/libbinlog/include

include($$PWD/libspx/libspx.pri)
include($$PWD/libqxtbase/libqxtbase.pri)
include($$PWD/libqtdbc/libqtdbc.pri)
include($$PWD/qtcsv/qtcsv.pri)
include($$PWD/pythonqt/build/common.prf)
include($$PWD/pythonqt/build/python.prf)
include($$PWD/libpythonqt/libpythonqt.pri)
include($$PWD/utils/utils.pri)
include($$PWD/QSimpleUpdater/QSimpleUpdater.pri)
include($$PWD/libqtfibex/libQtFibex.pri)
include($$PWD/libqtldf/libqtldf.pri)
include($$PWD/libqScintilla/libqScintilla.pri)

#include($$PWD/libqt)

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resource.qrc

DISTFILES += \
    ../libqScintilla/scintilla/include/License.txt \

FORMS += \
    configurepage/configurepage.ui \
    configurepage/databasepage.ui \
    configurepage/interfacepage.ui \
    configurepage/mappingpage.ui \
    devicesetting/deviceconfig.ui \
    devicesetting/msgsenderdialog.ui \
    diagnosispage.ui \
    mainwindow.ui \
    monitorpage/monitorpage.ui \
    nodeconfiguration/can/canconfigurationwidget.ui \
    script/pythonConsoleWindow.ui \
    script/pythonIDE.ui \
    simplecontrols/dbobjselectdialog.ui \
    simplecontrols/panel/paneldialog.ui \
    simplecontrols/panel/panelsignalform.ui \
    simulationpage/simulationpage.ui \
    uds/diagnosticsettingdialog.ui \
    uds/diagnosticwindow.ui \
    uds/udstestdialog.ui

HEADERS += \
    appconfig.h \
    appsingleton.h \
    canbittiming.h \
    configurepage/configurepage.h \
    configurepage/databasepage.h \
    configurepage/interfacepage.h \
    configurepage/mappingpage.h \
    core/canobject.h \
    core/canreceivethread.h \
    core/channel.h \
    core/connobject.h \
    core/databasemanager.h \
    core/periodicmessage.h \
    core/projectobject.h \
    devicesetting/deviceconfig.h \
    devicesetting/msgsenderdialog.h \
    devicesetting/tprogressdialog.h \
    diagnosispage.h \
    framedata.h \
    globalconstants.h \
    iconfig.h \
    iproject.h \
    logformat.h \
#    logwriter.h \
    mainwindow.h \
    monitorpage/monitorfilterdata.h \
    monitorpage/monitoritem.h \
    monitorpage/monitormodel.h \
    monitorpage/monitorpage.h \
    monitorpage/monitorproxymodel.h \
    msgfilter.h \
    nodeconfiguration/can/canconfigurationwidget.h \
    nodeconfiguration/can/canmsgdelegate.h \
    nodeconfiguration/can/canmsgmodel.h \
    nodeconfiguration/can/cansigmodel.h \
    nodeconfiguration/hierarchicalheaderview.h \
    nodeconfiguration/nodeconfigurationwindow.h \
    project.h \
    projectManager/projectmanager.h \
    projectManager/xnode.h \
    script/bscore.h \
    script/eventThread.h \
    script/jedi.h \
    script/pycontainer.cpp.YWKYCV \
    script/pycontainer.h \
    script/pythonCodeTextedit.h \
    script/pythonConsoleWindow.h \
    script/pythonIDE.h \
    script/scriptConstants.h \
    simplecontrols/databaseloadrow.h \
    simplecontrols/dbobjselectdialog.h \
    simplecontrols/filtertreewidget.h \
    simplecontrols/mappingloadrow.h \
    simplecontrols/netwrokdisplaytree.h \
    simplecontrols/panel/doubleslider.h \
    simplecontrols/panel/paneldialog.h \
    simplecontrols/panel/panelsignalform.h \
    simulationpage/addnode.h \
    simulationpage/busnode.h \
    simulationpage/can/cancustomnode.h \
    simulationpage/can/canpanelnode.h \
    simulationpage/can/canpredefinednode.h \
    simulationpage/can/canreplaynode.h \
    simulationpage/nodedisplaywidget.h \
    simulationpage/simulationarea.h \
    simulationpage/simulationpage.h \
    simulationpage/virtualnode.h \
    totalmessage.h \
    uds/ServiceTreeItem.h \
    uds/cdddata.h \
    uds/cddmenumodel.h \
    uds/cddmenutreeitem.h \
    uds/diagnosticsettingdialog.h \
    uds/diagnosticwindow.h \
    uds/doipadu.h \
    uds/isotpsetting.h \
    uds/prot_iso13400.h \
    uds/prot_iso15765.h \
    uds/prot_tplayer.h \
    uds/securityaccess.h \
    uds/securityaccess_global.h \
    uds/serviceinfo.h \
    uds/servicemodel.h \
    uds/settingsconfig.h \
    uds/srecfile.h \
    uds/udsaddservicemenu.h \
    uds/udsclient.h \
    uds/udssendthread.h \
    uds/udsservicefactory.h \
    uds/udsserviceobject.h \
    uds/udstestdialog.h \
    uds/udstracemodel.h \
    xbase/ecuresource.h \
    xbase/ecutypes.h \
    xbase/xcanmessage.h \
    xbase/xcanpacket.h \
    xbase/xdbelements.h \
    xbase/xdecoder.h \
    xbase/xmessage.h \
    xbase/xnetwork.h \
    xbase/xsimulator.h \
    xbusframe.h \
    xtrigger.h


SOURCES += \
    appconfig.cpp \
    canbittiming.cpp \
    configurepage/configurepage.cpp \
    configurepage/databasepage.cpp \
    configurepage/interfacepage.cpp \
    configurepage/mappingpage.cpp \
    core/canobject.cpp \
    core/canreceivethread.cpp \
    core/connobject.cpp \
    core/databasemanager.cpp \
    core/periodicmessage.cpp \
    core/projectobject.cpp \
    devicesetting/deviceconfig.cpp \
    devicesetting/msgsenderdialog.cpp \
    diagnosispage.cpp \
    globalconstants.cpp \
    iconfig.cpp \
    iproject.cpp \
#    logwriter.cpp \
    main.cpp \
    mainwindow.cpp \
    monitorpage/monitoritem.cpp \
    monitorpage/monitormodel.cpp \
    monitorpage/monitorpage.cpp \
    monitorpage/monitorproxymodel.cpp \
    msgfilter.cpp \
    nodeconfiguration/can/canconfigurationwidget.cpp \
    nodeconfiguration/can/canmsgdelegate.cpp \
    nodeconfiguration/can/canmsgmodel.cpp \
    nodeconfiguration/can/cansigmodel.cpp \
    nodeconfiguration/hierarchicalheaderview.cpp \
    nodeconfiguration/nodeconfigurationwindow.cpp \
    project.cpp \
    projectManager/projectmanager.cpp \
    projectManager/xnode.cpp \
    script/bscore.cpp \
    script/eventThread.cpp \
    script/jedi.cpp \
    script/pycontainer.cpp \
    script/pythonCodeTextedit.cpp \
    script/pythonConsoleWindow.cpp \
    script/pythonIDE.cpp \
    simplecontrols/databaseloadrow.cpp \
    simplecontrols/dbobjselectdialog.cpp \
    simplecontrols/filtertreewidget.cpp \
    simplecontrols/mappingloadrow.cpp \
    simplecontrols/netwrokdisplaytree.cpp \
    simplecontrols/panel/doubleslider.cpp \
    simplecontrols/panel/paneldialog.cpp \
    simplecontrols/panel/panelsignalform.cpp \
    simulationpage/addnode.cpp \
    simulationpage/busnode.cpp \
    simulationpage/can/cancustomnode.cpp \
    simulationpage/can/canpanelnode.cpp \
    simulationpage/can/canpredefinednode.cpp \
    simulationpage/can/canreplaynode.cpp \
    simulationpage/nodedisplaywidget.cpp \
    simulationpage/simulationarea.cpp \
    simulationpage/simulationpage.cpp \
    simulationpage/virtualnode.cpp \
    totalmessage.cpp \
    uds/ServiceTreeItem.cpp \
    uds/cdddata.cpp \
    uds/cddmenumodel.cpp \
    uds/cddmenutreeitem.cpp \
    uds/customizedslotfunctions.cpp \
    uds/diagnosticsaveandload.cpp \
    uds/diagnosticsettingdialog.cpp \
    uds/diagnosticwindow.cpp \
    uds/doipadu.cpp \
    uds/filludsservicewidget.cpp \
    uds/initdiagnosticwidgets.cpp \
    uds/isotpsetting.cpp \
    uds/prot_iso13400.cpp \
    uds/prot_iso15765.cpp \
    uds/prot_tplayer.cpp \
    uds/serviceinfo.cpp \
    uds/servicemodel.cpp \
    uds/settingsconfig.cpp \
    uds/srecfile.cpp \
    uds/udsaddservicemenu.cpp \
    uds/udsclient.cpp \
    uds/udssendthread.cpp \
    uds/udsservicefactory.cpp \
    uds/udsserviceobject.cpp \
    uds/udstestdialog.cpp \
    uds/udstracemodel.cpp \
    xbase/ecuresource.cpp \
    xbase/xcanmessage.cpp \
    xbase/xcanpacket.cpp \
    xbase/xdbelements.cpp \
    xbase/xdecoder.cpp \
    xbase/xmessage.cpp \
    xbase/xnetwork.cpp \
    xbase/xsimulator.cpp \
    xbusframe.cpp \
    xcmdframe.cpp \
    xcommdefine.cpp \
    xtrigger.cpp





