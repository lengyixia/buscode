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
    dbdisplaydialog/dbdisplaydialog.ui \
    devicesetting/deviceconfig.ui \
    devicesetting/msgsenderdialog.ui \
    diagnose/diagnosewindow.ui \
    diagnose/serviceType/customsevice.ui \
    diagnose/serviceType/service_10.ui \
    diagnose/serviceType/service_11.ui \
    diagnose/serviceType/service_12.ui \
    diagnose/serviceType/service_13.ui \
    diagnose/serviceType/service_14.ui \
    diagnose/serviceType/service_15.ui \
    diagnose/serviceType/service_16.ui \
    diagnose/serviceType/service_17.ui \
    diagnose/serviceType/service_18.ui \
    diagnose/serviceType/service_19.ui \
    diagnose/serviceType/service_20.ui \
    diagnose/serviceType/service_21.ui \
    diagnose/serviceType/service_22.ui \
    diagnose/serviceType/service_23.ui \
    diagnose/serviceType/service_24.ui \
    diagnose/serviceType/service_25.ui \
    diagnose/serviceType/service_26.ui \
    diagnose/serviceType/service_27.ui \
    diagnose/serviceType/service_28.ui \
    diagnose/serviceType/service_30.ui \
    diagnose/serviceType/service_31.ui \
    diagnose/serviceType/service_34.ui \
    diagnose/serviceType/service_7.ui \
    diagnose/serviceType/service_8.ui \
    diagnose/serviceType/service_9.ui \
    diagnose/serviceType/service_delay.ui \
    diagnose/serviceType/service_diagsessionctrl.ui \
    diagnose/serviceType/service_ecureset.ui \
    diagnose/serviceType/service_scrtyaccess.ui \
    diagnose/servicegroupsetting.ui \
    diagnose/servicemnu.ui \
    mainwindow.ui \
    monitorpage/graphicpage/graphicvaluechangedialog.ui \
    monitorpage/logviewwindow/logviewwidget.ui \
    monitorpage/statistics/canstatisticswidget.ui \
    monitorpage/statistics/linstatisticswidget.ui \
    monitorpage/tracepage/tracepage.ui \
    monitorpage/tracepage/tracesettingdialog.ui \
    nodeconfiguration/can/ecu/canconfigurationwidget.ui \
    nodeconfiguration/flexray/ecu/fxrconfigurationwidget.ui \
    nodeconfiguration/panelsignalform.ui \
    nodeconfiguration/hexeditdialog.ui \
    nodeconfiguration/lin/ecu/linconfigurationwidget.ui \
    nodeconfiguration/lin/schedule/linscheduledialog.ui \
    nodeconfiguration/panelwidget.ui \
    script/pythonConsoleWindow.ui \
    script/pythonIDE.ui \
    simplecontrols/appinputdialog.ui \
    simplecontrols/appmessagebox.ui \
    simplecontrols/dbobjselectdialog.ui \
    simplecontrols/timecurve.ui \
    simulationpage/replaywidget/replaycanwidget.ui \
    upgrade/ChangeLogDialog.ui \
    upgrade/Downloader.ui \
    upgrade/updateDialog.ui

HEADERS += \
    Log2CsvConvertor/logparser.h \
    aboutdialog/aboutdialog.h \
    app_version.h \
    Log2CsvConvertor/log2csv.h \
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
    dbdisplaydialog/dbdisplaydialog.h \
    dbdisplaydialog/nodedisplaydialog.h \
    dbdisplaydialog/signaldisplaydialog.h \
    devicesetting/deviceconfig.h \
    devicesetting/fxrparameterinfo.h \
    devicesetting/msgsenderdialog.h \
    devicesetting/tprogressdialog.h \
    diagnose/ServiceInfo.h \
    diagnose/diagnosewindow.h \
    diagnose/myservicedisplaywidget.h \
    diagnose/serviceType/customsevice.h \
    diagnose/serviceType/service_10.h \
    diagnose/serviceType/service_11.h \
    diagnose/serviceType/service_12.h \
    diagnose/serviceType/service_13.h \
    diagnose/serviceType/service_14.h \
    diagnose/serviceType/service_15.h \
    diagnose/serviceType/service_16.h \
    diagnose/serviceType/service_17.h \
    diagnose/serviceType/service_18.h \
    diagnose/serviceType/service_19.h \
    diagnose/serviceType/service_20.h \
    diagnose/serviceType/service_21.h \
    diagnose/serviceType/service_22.h \
    diagnose/serviceType/service_23.h \
    diagnose/serviceType/service_24.h \
    diagnose/serviceType/service_25.h \
    diagnose/serviceType/service_26.h \
    diagnose/serviceType/service_27.h \
    diagnose/serviceType/service_28.h \
    diagnose/serviceType/service_30.h \
    diagnose/serviceType/service_31.h \
    diagnose/serviceType/service_34.h \
    diagnose/serviceType/service_7.h \
    diagnose/serviceType/service_8.h \
    diagnose/serviceType/service_9.h \
    diagnose/serviceType/service_delay.h \
    diagnose/serviceType/service_diagsessionctrl.h \
    diagnose/serviceType/service_ecureset.h \
    diagnose/serviceType/service_scrtyaccess.h \
    diagnose/serviceType/servicebase.h \
    diagnose/servicegroupmodel.h \
    diagnose/servicegroupsetting.h \
    diagnose/servicemnu.h \
    framedata.h \
    globalconstants.h \
    iconfig.h \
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
    nodeconfiguration/flexray/ecu/fxrconfigurationwidget.h \
    nodeconfiguration/flexray/ecu/fxrmsgdelegate.h \
    nodeconfiguration/flexray/ecu/fxrmsgmodel.h \
    nodeconfiguration/flexray/ecu/fxrsigdelegate.h \
    nodeconfiguration/flexray/ecu/fxrsigmodel.h \
    nodeconfiguration/doubleslider.h \
    nodeconfiguration/flexray/panel/fxrpanelwidget.h \
    nodeconfiguration/panelsignalform.h \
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
    nodeconfiguration/panelwidget.h \
    periodicmessage/canperiodicmessage.h \
    periodicmessage/fxrperiodicmessage.h \
    periodicmessage/linperiodicmessage.h \
    periodicmessage/lintransmitter.h \
    periodicmessage/sendcanmsgtask.h \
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
    upgrade/ChangeLogDialog.h \
    upgrade/downloader.h \
    upgrade/qSimpleUpdater.h \
    upgrade/updatedialog.h \
    upgrade/updater.h \
    xbase/ecuresource.h \
    xbase/ecutypes.h \
    xblock/saveconfiginterface.h


SOURCES += \
    Log2CsvConvertor/logparser.cpp \
    aboutdialog/aboutdialog.cpp \
    Log2CsvConvertor/log2csv.cpp \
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
    dbdisplaydialog/dbdisplaydialog.cpp \
    dbdisplaydialog/nodedisplaydialog.cpp \
    dbdisplaydialog/signaldisplaydialog.cpp \
    devicesetting/deviceconfig.cpp \
    devicesetting/fxrparameterinfo.cpp \
    devicesetting/msgsenderdialog.cpp \
    diagnose/ServiceInfo.cpp \
    diagnose/diagnosewindow.cpp \
    diagnose/myservicedisplaywidget.cpp \
    diagnose/serviceType/customsevice.cpp \
    diagnose/serviceType/service_10.cpp \
    diagnose/serviceType/service_11.cpp \
    diagnose/serviceType/service_12.cpp \
    diagnose/serviceType/service_13.cpp \
    diagnose/serviceType/service_14.cpp \
    diagnose/serviceType/service_15.cpp \
    diagnose/serviceType/service_16.cpp \
    diagnose/serviceType/service_17.cpp \
    diagnose/serviceType/service_18.cpp \
    diagnose/serviceType/service_19.cpp \
    diagnose/serviceType/service_20.cpp \
    diagnose/serviceType/service_21.cpp \
    diagnose/serviceType/service_22.cpp \
    diagnose/serviceType/service_23.cpp \
    diagnose/serviceType/service_24.cpp \
    diagnose/serviceType/service_25.cpp \
    diagnose/serviceType/service_26.cpp \
    diagnose/serviceType/service_27.cpp \
    diagnose/serviceType/service_28.cpp \
    diagnose/serviceType/service_30.cpp \
    diagnose/serviceType/service_31.cpp \
    diagnose/serviceType/service_34.cpp \
    diagnose/serviceType/service_7.cpp \
    diagnose/serviceType/service_8.cpp \
    diagnose/serviceType/service_9.cpp \
    diagnose/serviceType/service_delay.cpp \
    diagnose/serviceType/service_diagsessionctrl.cpp \
    diagnose/serviceType/service_ecureset.cpp \
    diagnose/serviceType/service_scrtyaccess.cpp \
    diagnose/serviceType/servicebase.cpp \
    diagnose/servicegroupmodel.cpp \
    diagnose/servicegroupsetting.cpp \
    diagnose/servicemnu.cpp \
    globalconstants.cpp \
    iconfig.cpp \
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
    nodeconfiguration/flexray/ecu/fxrconfigurationwidget.cpp \
    nodeconfiguration/flexray/ecu/fxrmsgdelegate.cpp \
    nodeconfiguration/flexray/ecu/fxrmsgmodel.cpp \
    nodeconfiguration/flexray/ecu/fxrsigdelegate.cpp \
    nodeconfiguration/flexray/ecu/fxrsigmodel.cpp \
    nodeconfiguration/doubleslider.cpp \
    nodeconfiguration/flexray/panel/fxrpanelwidget.cpp \
    nodeconfiguration/panelsignalform.cpp \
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
    nodeconfiguration/panelwidget.cpp \
    periodicmessage/canperiodicmessage.cpp \
    periodicmessage/fxrperiodicmessage.cpp \
    periodicmessage/linperiodicmessage.cpp \
    periodicmessage/lintransmitter.cpp \
    periodicmessage/sendcanmsgtask.cpp \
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
    upgrade/ChangeLogDialog.cpp \
    upgrade/downloader.cpp \
    upgrade/qSimpleUpdater.cpp \
    upgrade/updatedialog.cpp \
    upgrade/updater.cpp \
    xbase/ecuresource.cpp \
    xblock/saveconfiginterface.cpp \
    xcommdefine.cpp

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
INCLUDEPATH += $$PWD/core
INCLUDEPATH += $$PWD/dbdisplaydialog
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
INCLUDEPATH += $$PWD/nodeconfiguration/flexray/panel
INCLUDEPATH += $$PWD/periodicmessage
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
INCLUDEPATH += $$PWD/diagnose

#pythonqt
INCLUDEPATH += $$PWD/libpythonqt/src
INCLUDEPATH += $$PWD/libpythonqt/src/gui

include($$PWD/libqcustomplot/libqcustomplot.pri)

include($$PWD/libpythonqt/build/python.prf)
include($$PWD/libpythonqt/libpythonqt.pri)
include($$PWD/utils/utils.pri)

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
