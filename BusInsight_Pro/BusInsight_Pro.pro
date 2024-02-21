QT += core gui xml printsupport
QT += network
QT += xlsx

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
#DEFINES += QT_DEPRECATED_WARNINGS


FORMS += \
    Log2CsvConvertor/log2csv.ui \
    carConfig/carconfigdialog.ui \
    carConfig/carconfigwindow.ui \
    configurepage/databasepage.ui \
    configurepage/interfacepage.ui \
    configurepage/mappingpage.ui \
    devicesetting/deviceconfig.ui \
    devicesetting/msgsenderdialog.ui \
    mainwindow.ui \
    monitorpage/graphicpage/graphicvaluechangedialog.ui \
    monitorpage/logviewwindow/logviewwidget.ui \
    monitorpage/statistics/canstatisticswidget.ui \
    monitorpage/statistics/linstatisticswidget.ui \
    monitorpage/tracepage/tracepage.ui \
    monitorpage/tracepage/tracesettingdialog.ui \
    nodeconfiguration/can/ecu/canconfigurationwidget.ui \
    nodeconfiguration/can/panel/canpanelwidget.ui \
    nodeconfiguration/can/panel/panelsignalform.ui \
    nodeconfiguration/flexray/ecu/fxrconfigurationwidget.ui \
    nodeconfiguration/hexeditdialog.ui \
    nodeconfiguration/lin/ecu/linconfigurationwidget.ui \
    nodeconfiguration/lin/schedule/linscheduledialog.ui \
    onboardapplication/sscreenconfigdialog.ui \
    onboardapplication/sscreenitemdialog.ui \
    onboardapplication/sscreenmntitemdialog.ui \
    script/pythonConsoleWindow.ui \
    script/pythonIDE.ui \
    simplecontrols/appinputdialog.ui \
    simplecontrols/appmessagebox.ui \
    simplecontrols/dbobjselectdialog.ui \
    simplecontrols/timecurve.ui \
    simulationpage/replaywidget/replaycanwidget.ui \
    uds/diagnosticsettingdialog.ui \
    uds/diagnosticwindow.ui \
    uds/udstestdialog.ui \
    upgrade/ChangeLogDialog.ui \
    upgrade/Downloader.ui \
    upgrade/updateDialog.ui

HEADERS += \
    aboutdialog/aboutdialog.h \
    app_version.h \
    Log2CsvConvertor/log2csv.h \
    Log2CsvConvertor/logparser.h \
    Log2CsvConvertor/logtocsvconvertor.h \
    appconfig.h \
    appsingleton.h \
    canbittiming.h \
    carConfig/carconfigdialog.h \
    carConfig/carconfigwindow.h \
    configurepage/databasepage.h \
    configurepage/interfacepage.h \
    configurepage/mappingpage.h \
    conversion.h \
    core/busdataframe.h \
    core/channel.h \
    core/connobject.h \
    core/databasemanager.h \
    core/projectobject.h \
    core/recvhandle.h \
    core/recvthread.h \
    core/replaythread.h \
    core/settingsmanager.h \
    customaction.h \
    devicesetting/deviceconfig.h \
    devicesetting/msgsenderdialog.h \
    devicesetting/tprogressdialog.h \
    framedata.h \
    globalconstants.h \
    iconfig.h \
    iproject.h \
    logformat.h \
    monitorpage/graphicpage/graphicwidget.h \
    monitorpage/logviewwindow/logviewthread.h \
    monitorpage/logviewwindow/logviewwidget.h \
    mainwindow.h \
    monitorpage/datawindow/datawindow.h \
    monitorpage/graphicpage/indexallocater.h \
    monitorpage/statistics/canstatisticswidget.h \
    monitorpage/statistics/linstatisticswidget.h \
    monitorpage/tracepage/blflogwritter.h \
    monitorpage/tracepage/tracefilterdata.h \
    monitorpage/tracepage/tracefoldmodel.h \
    monitorpage/tracepage/traceitem.h \
    monitorpage/tracepage/tracemodel.h \
    monitorpage/tracepage/tracepage.h \
    monitorpage/tracepage/traceproxymodel.h \
    monitorpage/tracepage/tracesettingdialog.h \
    msgfilter.h \
    mybutton.h \
    nodeconfiguration/can/ecu/canconfigurationwidget.h \
    nodeconfiguration/can/ecu/canmsgdelegate.h \
    nodeconfiguration/can/ecu/canmsgmodel.h \
    nodeconfiguration/can/ecu/cansigdelegate.h \
    nodeconfiguration/can/ecu/cansigmodel.h \
    nodeconfiguration/can/panel/canpanelwidget.h \
    nodeconfiguration/can/panel/doubleslider.h \
    nodeconfiguration/can/panel/panelsignalform.h \
    nodeconfiguration/flexray/ecu/fxrconfigurationwidget.h \
    nodeconfiguration/flexray/ecu/fxrmsgdelegate.h \
    nodeconfiguration/flexray/ecu/fxrmsgmodel.h \
    nodeconfiguration/flexray/ecu/fxrsigdelegate.h \
    nodeconfiguration/flexray/ecu/fxrsigmodel.h \
    nodeconfiguration/hexeditdialog.h \
    nodeconfiguration/hexitemmodel.h \
    nodeconfiguration/hextableview.h \
    nodeconfiguration/hierarchicalheaderview.h \
    nodeconfiguration/lin/ecu/linconfigurationwidget.h \
    nodeconfiguration/lin/ecu/linmsgdelegate.h \
    nodeconfiguration/lin/ecu/linmsgmodel.h \
    nodeconfiguration/lin/ecu/linsigdelegate.h \
    nodeconfiguration/lin/ecu/linsigmodel.h \
    nodeconfiguration/lin/schedule/linscheduledialog.h \
    onboardapplication/sscreenconfigdialog.h \
    onboardapplication/sscreenitemdialog.h \
    onboardapplication/sscreenmntitemdialog.h \
    periodicmessage/canperiodicmessage.h \
    periodicmessage/fxrperiodicmessage.h \
    periodicmessage/linperiodicmessage.h \
    periodicmessage/lintransmitter.h \
    periodicmessage/sendcanmsgtask.h \
    project.h \
    projectManager/projecthelp/projectloadhelper.h \
    projectManager/projecthelp/projectsavehelper.h \
    projectManager/projectmanager.h \
    projectManager/xmodule.h \
    script/bscore.h \
    script/eventThread.h \
    script/jedi.h \
    script/pycontainer.h \
    script/pythonCodeTextedit.h \
    script/pythonConsoleWindow.h \
    script/pythonIDE.h \
    script/scriptConstants.h \
    simplecontrols/appinputdialog.h \
    simplecontrols/appmessagebox.h \
    simplecontrols/databaseloadrow.h \
    simplecontrols/dbobjselectdialog.h \
    simplecontrols/filtertreewidget.h \
    simplecontrols/mappingloadrow.h \
    simplecontrols/netwrokdisplaytree.h \
    simplecontrols/sizesigscrollarea.h \
    simplecontrols/timecurve.h \
    simplecontrols/tristatebutton.h \
    simulationpage/addnode.h \
    simulationpage/busnode.h \
    simulationpage/sendmsgwidget/sendfxrmsgwidget.h \
    simulationpage/simulationnode/canpredefinednode.h \
    simulationpage/simulationnode/fxrpredefinednode.h \
    simulationpage/simulationnode/linpredefinednode.h \
    simulationpage/rootnode.h \
    simulationpage/nodedisplaywidget.h \
    simulationpage/replaywidget/replaycanwidget.h \
    simulationpage/replaywidget/replayinfo.h \
    simulationpage/sendmsgwidget/sendcanmsgwidget.h \
    simulationpage/sendmsgwidget/sendlinmsgwidget.h \
    simulationpage/simulationarea.h \
    simulationpage/simulationnode/linschedulenode.h \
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
    uds/prot_iso17987.h \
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
    upgrade/ChangeLogDialog.h \
    upgrade/downloader.h \
    upgrade/qSimpleUpdater.h \
    upgrade/updatedialog.h \
    upgrade/updater.h \
    xbase/ecuresource.h \
    xbase/ecutypes.h \
    xbase/xcanmessage.h \
    xbase/xcanpacket.h \
    xbase/xdbelements.h \
    xbase/xdecoder.h \
    xbase/xmessage.h \
    xbase/xnetwork.h \
    xbase/xsimulator.h \
    xblock/saveconfiginterface.h \
    xblock/xblock.h \
    xbusframe.h \
    xtrigger.h


SOURCES += \
    aboutdialog/aboutdialog.cpp \
    Log2CsvConvertor/log2csv.cpp \
    Log2CsvConvertor/logparser.cpp \
    Log2CsvConvertor/logtocsvconvertor.cpp \
    appconfig.cpp \
    canbittiming.cpp \
    carConfig/carconfigdialog.cpp \
    carConfig/carconfigwindow.cpp \
    configurepage/databasepage.cpp \
    configurepage/interfacepage.cpp \
    configurepage/mappingpage.cpp \
    conversion.cpp \
    core/busdataframe.cpp \
    core/connobject.cpp \
    core/databasemanager.cpp \
    core/projectobject.cpp \
    core/recvhandle.cpp \
    core/recvthread.cpp \
    core/replaythread.cpp \
    core/settingsmanager.cpp \
    customaction.cpp \
    devicesetting/deviceconfig.cpp \
    devicesetting/msgsenderdialog.cpp \
    globalconstants.cpp \
    iconfig.cpp \
    iproject.cpp \
#    logwriter.cpp \
    monitorpage/graphicpage/graphicwidget.cpp \
    monitorpage/logviewwindow/logviewthread.cpp \
    monitorpage/logviewwindow/logviewwidget.cpp \
    main.cpp \
    mainwindow.cpp \
    monitorpage/datawindow/datawindow.cpp \
    monitorpage/graphicpage/indexallocater.cpp \
    monitorpage/statistics/canstatisticswidget.cpp \
    monitorpage/statistics/linstatisticswidget.cpp \
    monitorpage/tracepage/blflogwritter.cpp \
    monitorpage/tracepage/tracefoldmodel.cpp \
    monitorpage/tracepage/traceitem.cpp \
    monitorpage/tracepage/tracemodel.cpp \
    monitorpage/tracepage/tracepage.cpp \
    monitorpage/tracepage/traceproxymodel.cpp \
    monitorpage/tracepage/tracesettingdialog.cpp \
    msgfilter.cpp \
    mybutton.cpp \
    nodeconfiguration/can/ecu/canconfigurationwidget.cpp \
    nodeconfiguration/can/ecu/canmsgdelegate.cpp \
    nodeconfiguration/can/ecu/canmsgmodel.cpp \
    nodeconfiguration/can/ecu/cansigdelegate.cpp \
    nodeconfiguration/can/ecu/cansigmodel.cpp \
    nodeconfiguration/can/panel/canpanelwidget.cpp \
    nodeconfiguration/can/panel/doubleslider.cpp \
    nodeconfiguration/can/panel/panelsignalform.cpp \
    nodeconfiguration/flexray/ecu/fxrconfigurationwidget.cpp \
    nodeconfiguration/flexray/ecu/fxrmsgdelegate.cpp \
    nodeconfiguration/flexray/ecu/fxrmsgmodel.cpp \
    nodeconfiguration/flexray/ecu/fxrsigdelegate.cpp \
    nodeconfiguration/flexray/ecu/fxrsigmodel.cpp \
    nodeconfiguration/hexeditdialog.cpp \
    nodeconfiguration/hexitemmodel.cpp \
    nodeconfiguration/hextableview.cpp \
    nodeconfiguration/hierarchicalheaderview.cpp \
    nodeconfiguration/lin/ecu/linconfigurationwidget.cpp \
    nodeconfiguration/lin/ecu/linmsgdelegate.cpp \
    nodeconfiguration/lin/ecu/linmsgmodel.cpp \
    nodeconfiguration/lin/ecu/linsigdelegate.cpp \
    nodeconfiguration/lin/ecu/linsigmodel.cpp \
    nodeconfiguration/lin/schedule/linscheduledialog.cpp \
    onboardapplication/sscreenconfigdialog.cpp \
    onboardapplication/sscreenitemdialog.cpp \
    onboardapplication/sscreenmntitemdialog.cpp \
    periodicmessage/canperiodicmessage.cpp \
    periodicmessage/fxrperiodicmessage.cpp \
    periodicmessage/linperiodicmessage.cpp \
    periodicmessage/lintransmitter.cpp \
    periodicmessage/sendcanmsgtask.cpp \
    project.cpp \
    projectManager/projecthelp/projectloadhelper.cpp \
    projectManager/projecthelp/projectsavehelper.cpp \
    projectManager/projectmanager.cpp \
    projectManager/xmodule.cpp \
    script/bscore.cpp \
    script/eventThread.cpp \
    script/jedi.cpp \
    script/pycontainer.cpp \
    script/pythonCodeTextedit.cpp \
    script/pythonConsoleWindow.cpp \
    script/pythonIDE.cpp \
    simplecontrols/appinputdialog.cpp \
    simplecontrols/appmessagebox.cpp \
    simplecontrols/databaseloadrow.cpp \
    simplecontrols/dbobjselectdialog.cpp \
    simplecontrols/filtertreewidget.cpp \
    simplecontrols/mappingloadrow.cpp \
    simplecontrols/netwrokdisplaytree.cpp \
    simplecontrols/sizesigscrollarea.cpp \
    simplecontrols/timecurve.cpp \
    simulationpage/addnode.cpp \
    simulationpage/busnode.cpp \
    simulationpage/sendmsgwidget/sendfxrmsgwidget.cpp \
    simulationpage/simulationnode/canpredefinednode.cpp \
    simulationpage/simulationnode/fxrpredefinednode.cpp \
    simulationpage/simulationnode/linpredefinednode.cpp \
    simulationpage/rootnode.cpp \
    simulationpage/nodedisplaywidget.cpp \
    simulationpage/replaywidget/replaycanwidget.cpp \
    simulationpage/sendmsgwidget/sendcanmsgwidget.cpp \
    simulationpage/sendmsgwidget/sendlinmsgwidget.cpp \
    simulationpage/simulationarea.cpp \
    simulationpage/simulationnode/linschedulenode.cpp \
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
    uds/prot_iso17987.cpp \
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
    upgrade/ChangeLogDialog.cpp \
    upgrade/downloader.cpp \
    upgrade/qSimpleUpdater.cpp \
    upgrade/updatedialog.cpp \
    upgrade/updater.cpp \
    xbase/ecuresource.cpp \
    xbase/xcanmessage.cpp \
    xbase/xcanpacket.cpp \
    xbase/xdbelements.cpp \
    xbase/xdecoder.cpp \
    xbase/xmessage.cpp \
    xbase/xnetwork.cpp \
    xbase/xsimulator.cpp \
    xblock/saveconfiginterface.cpp \
    xblock/xblock.cpp \
    xbusframe.cpp \
    xcmdframe.cpp \
    xcommdefine.cpp \
    xtrigger.cpp

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
INCLUDEPATH += $$PWD/core
INCLUDEPATH += $$PWD/simplecontrols
INCLUDEPATH += $$PWD/configurepage
INCLUDEPATH += $$PWD/monitorpage
INCLUDEPATH += $$PWD/monitorpage/tracepage
INCLUDEPATH += $$PWD/monitorpage/graphicpage
INCLUDEPATH += $$PWD/monitorpage/datawindow
INCLUDEPATH += $$PWD/monitorpage/statistics
INCLUDEPATH += $$PWD/simulationpage
INCLUDEPATH += $$PWD/simulationpage/sendmsgwidget
INCLUDEPATH += $$PWD/simulationpage/replaywidget
INCLUDEPATH += $$PWD/simulationpage/simulationnode
INCLUDEPATH += $$PWD/simulationpage/lin
INCLUDEPATH += $$PWD/monitorpage/logviewwindow
INCLUDEPATH += $$PWD/nodeconfiguration
INCLUDEPATH += $$PWD/nodeconfiguration/can/ecu
INCLUDEPATH += $$PWD/nodeconfiguration/can/panel
INCLUDEPATH += $$PWD/nodeconfiguration/lin/ecu
INCLUDEPATH += $$PWD/nodeconfiguration/lin/schedule
INCLUDEPATH += $$PWD/nodeconfiguration/flexray/ecu
INCLUDEPATH += $$PWD/periodicmessage
INCLUDEPATH += $$PWD/uds
INCLUDEPATH += $$PWD/projectManager
INCLUDEPATH += $$PWD/projectManager/projecthelp
INCLUDEPATH += $$PWD/devicesetting
INCLUDEPATH += $$PWD/script
INCLUDEPATH += $$PWD/xbase
INCLUDEPATH += $$PWD/carConfig
INCLUDEPATH += $$PWD/onboardapplication
INCLUDEPATH += $$PWD/Log2CsvConvertor
INCLUDEPATH += $$PWD/aboutdialog
INCLUDEPATH += $$PWD/upgrade
INCLUDEPATH += $$PWD/script
INCLUDEPATH += $$PWD/include/binlog
INCLUDEPATH += $$PWD/libqcustomplot

#pythonqt
INCLUDEPATH += $$PWD/libpythonqt/src
INCLUDEPATH += $$PWD/libpythonqt/src/gui

#include($$PWD/libspx/libspx.pri)
#include($$PWD/libqxtbase/libqxtbase.pri)
#include($$PWD/libbinlog/libbinlog.pri)
#include($$PWD/libqtdbc/libqtdbc.pri)
#include($$PWD/libqtldf/libqtldf.pri)
include($$PWD/libqcustomplot/libqcustomplot.pri)
#include($$PWD/qtcsv/qtcsv.pri)
# include($$PWD/libpythonqt/build/common.prf)
include($$PWD/libpythonqt/build/python.prf)
include($$PWD/libpythonqt/libpythonqt.pri)
include($$PWD/utils/utils.pri)
#include($$PWD/libqtfibex/libQtFibex.pri)
#include($$PWD/libqScintilla/libqScintilla.pri)
#include($$PWD/libmaterial/libmaterial.pri)


#动态库头文件
INCLUDEPATH += $$PWD/../libqScintilla
INCLUDEPATH += $$PWD/../libqtdbc/inc
INCLUDEPATH += $$PWD/../libqScintilla/src/Qsci
INCLUDEPATH += $$PWD/../libqtfibex/inc
INCLUDEPATH += $$PWD/../libqtldf/inc
INCLUDEPATH += $$PWD/../libqxtbase
INCLUDEPATH += $$PWD/../qtcsv/include/qtcsv
INCLUDEPATH += $$PWD/../wizbuslib/publicheader

DEPENDPATH += $$PWD/../libqScintilla/src/Qsci

include($$PWD/../common.pri)

LIBS += -L$$lib_out_dir \
        -llibqtdbc      \
        -llibqtfibex    \
        -llibQtLdf      \
        -llibqxtbase    \
        -llibqScintilla \
        -lqtcsv         \
        -lwizbus_lib    \


LIBS += -L$$PWD/lib     \
        -lbinlog        \
        -llibpythonqt   \

INCLUDEPATH += $$(BOOST)

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resource.qrc

DISTFILES += \
    resource/SapaPyLib_Jedi/SapaPyLib.py \
    resource/SapaPyLib_Jedi/sapa_jedi.py \
    script/src/src.pri

TRANSLATIONS += \
    resource/busCN.ts \
    resource/busEN.ts

RC_FILE = app.rc
