TEMPLATE = app
QT += core gui xml printsupport concurrent multimedia multimediawidgets
QT += network
QT += xlsx

TARGET = "DeBusExplorer"

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

#版本控制
MAJOR_VERSION = 2
MINOR_VERSION = 0
RELEASE_VERSION = 22d
DEFINES += APP_VERSION_MAJOR=$${MAJOR_VERSION}
DEFINES += APP_VERSION_MINOR=$${MINOR_VERSION}
DEFINES += APP_VERSION_RELEASE=$${RELEASE_VERSION}

#V2.0.14:优化SDK中一个结构体频繁拷贝问题，改为用智能指针传递
#        优化设备配置界面，现在显示设备名:真实通道名
#生成一个临时文件，给用到version的文件调用，防止版本改变时，文件没及时重新编译
#V2.0.15 修复一个加载CAN的ARXML数据库，添加ECU时，应该显示为CAN-FD帧，但是显示为CAN帧的问题
#V2.0.16 修复flexray设定界面切换channel会导致崩溃问题，修复iengine在设备插拔时会崩溃的问题
#V2.0.17 修复加载数据库并接收数据时，重新打开项目会导致崩溃问题，修复data window加载项目失败的问题
#V2.0.18 修复脚本界面发送CAN消息报错问题，修复诊断界面启动任务组，任务组中的任务没使能也会执行的问题
#V2.0.19 修复保存成ASC 的can日志多了一列，导致别的 软件无法解析问题
#V2.0.20d 在develop分支编译的，修复加载felxray arxml 会导致崩溃的问题
#V2.0.21D develop 分支合并到master，FC服务增加一个ipoption 参数输入框，SDK中诊断接口修复NRC 0x78和真实的response返回
#时间间隔极短，会导致response接收延迟的问题。UDSDownloadLib 完成多个文件连续下载调试
# @date: 2026.05.08 change by mahg
#V2.0.22D 合并腾飞修改的datawindow版本，第二列只显示帧-信号名。完善SDK中诊断发送和接收回复接口：下位机有时候接收的回复会在本身发送数据前面返回，导致处理错误。
#修复datawindow 删除最后一个信号会导致崩溃的bug
APP_VERSION=V$${MAJOR_VERSION}.$${MINOR_VERSION}.$${RELEASE_VERSION}
VERSION_HEADER = $$PWD/version_auto.h
system(echo //justtoupdateversion$${APP_VERSION}>$${VERSION_HEADER})

#-------------------------------
DEFINES += MAKESYMBLEINFO
# CONFIG += console
# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
#DEFINES += QT_DEPRECATED_WARNINGS


FORMS += \
    Log2CsvConvertor/log2csv.ui \
    PWMSetting/iopwm.ui \
    aboutdialog/languagesetdialog.ui \
    busyindicator/busyindicator.ui \
    canE2eSetting/cane2e.ui \
    carconfig/carconfigwindow.ui \
    configslotcountdialog.ui \
    configurepage/databasepage.ui \
    configurepage/mappingpage.ui \
    dbdisplaydialog/arxmlfiledialog.ui \
    dbdisplaydialog/configvectorsizedialog.ui \
    dbdisplaydialog/dbdisplaydialog.ui \
    dbdisplaydialog/servicepropertiesdialog.ui \
    devicesetting/deviceconfig.ui \
    devicesetting/ioconfigpage.ui \
    devicesetting/msgsenderdialog.ui \
    diagnose/diagnosewindow.ui \
    diagnose/serviceType/customsevice.ui \
    diagnose/serviceType/service_14.ui \
    diagnose/serviceType/Service_2e.ui \
    diagnose/serviceType/service_19.ui \
    diagnose/serviceType/service_22.ui \
    diagnose/serviceType/service_23.ui \
    diagnose/serviceType/service_24.ui \
    diagnose/serviceType/service_28.ui \
    diagnose/serviceType/service_2A.ui \
    diagnose/serviceType/service_2C.ui \
    diagnose/serviceType/service_2f.ui \
    diagnose/serviceType/Service_FC.ui \
    diagnose/serviceType/service_31.ui \
    diagnose/serviceType/service_34.ui \
    diagnose/serviceType/service_35.ui \
    diagnose/serviceType/service_36.ui \
    diagnose/serviceType/service_37.ui \
    diagnose/serviceType/service_3D.ui \
    diagnose/serviceType/service_3e.ui \
    diagnose/serviceType/service_83.ui \
    diagnose/serviceType/service_84.ui \
    diagnose/serviceType/service_85.ui \
    diagnose/serviceType/service_86.ui \
    diagnose/serviceType/service_87.ui \
    diagnose/serviceType/service_FB.ui \
    diagnose/serviceType/service_FD.ui \
    diagnose/serviceType/service_delay.ui \
    diagnose/serviceType/service_diagsessionctrl.ui \
    diagnose/serviceType/service_ecureset.ui \
    diagnose/serviceType/service_scrtyaccess.ui \
    diagnose/servicegroupsetting.ui \
    diagnose/servicemnu.ui \
    getselectslotsdialog.ui \
    mainwindow.ui \
    monitorpage/graphicpage/graphicvaluechangedialog.ui \
    monitorpage/logviewwindow/logviewwidget.ui \
    monitorpage/statistics/EthStatisticsWidget.ui \
    monitorpage/statistics/canstatisticswidget.ui \
    monitorpage/statistics/linstatisticswidget.ui \
    monitorpage/tracepage/tracepage.ui \
    monitorpage/tracepage/tracesettingdialog.ui \
    nodeconfiguration/can/ecu/canconfigurationwidget.ui \
    nodeconfiguration/ethernet/ecu/ethernetconfigurationwidget.ui \
    nodeconfiguration/flexray/ecu/fxrconfigurationwidget.ui \
    nodeconfiguration/panelsignalform.ui \
    nodeconfiguration/hexeditdialog.ui \
    nodeconfiguration/lin/ecu/linconfigurationwidget.ui \
    nodeconfiguration/lin/schedule/linscheduledialog.ui \
    panel/PanelPropertyEditorDialog.ui \
    panel/PanelWindow.ui \
    panel/panelWidget/AnalogGauge.ui \
    panel/panelWidget/Button.ui \
    panel/panelWidget/ComboBox.ui \
    panel/panelWidget/DisplayValue.ui \
    panel/panelWidget/Picture.ui \
    panel/panelWidget/ProgressBar.ui \
    panel/panelWidget/TextEditor.ui \
    panel/panelWidget/TrackBar.ui \
    panel/panelWidget/VerticalTrackBar.ui \
    panel/panelWidget/checkbox.ui \
    panel/panelWidget/clock.ui \
    panel/panelWidget/controlgroupbox.ui \
    panel/panelWidget/doublespinbox.ui \
    panel/panelWidget/groupbox.ui \
    panel/panelWidget/imageitem.ui \
    panel/panelWidget/lcd.ui \
    panel/panelWidget/ledbutton.ui \
    panel/panelWidget/radiobutton.ui \
    panel/panelWidget/thermometer.ui \
    requiredinstanceeventgroupiddialog.ui \
    script/HelpDialog.ui \
    script/pythonConsoleWindow.ui \
    script/pythonIDE.ui \
    script/systemVariables/SelectVariableDialog.ui \
    script/systemVariables/SysVarEditor.ui \
    script/systemVariables/SysVarTableDialog.ui \
    script/systemVariables/SystemVariableEditor.ui \
    script/systemVariables/SystemVariablesDialog.ui \
    shortcutconfigdialog.ui \
    simplecontrols/appinputdialog.ui \
    simplecontrols/appmessagebox.ui \
    simplecontrols/timecurve.ui \
    simulationpage/addecudialog.ui \
    simulationpage/fieldproperties.ui \
    simulationpage/instanceproperties.ui \
    simulationpage/replaywidget/replaycanwidget.ui \
    simulationpage/someipoffersubscriptinfo.ui \
    simulationpage/someipserverclientsettingwindow.ui \
    system/someipinterfacesettingdialog.ui \
    upgrade/ChangeLogDialog.ui \
    upgrade/Downloader.ui \
    upgrade/updateDialog.ui

HEADERS += \
    PWMSetting/iopwm.h \
    aboutdialog/aboutdialog.h \
    aboutdialog/languagesetdialog.h \
    app_version.h \
    Log2CsvConvertor/log2csv.h \
    Log2CsvConvertor/logtocsvconvertor.h \
    appconfig.h \
    appsingleton.h \
    busyindicator/QProgressIndicator.h \
    busyindicator/busyindicator.h \
    canE2eSetting/cane2e.h \
    canbittiming.h \
    carconfig/carconfigwindow.h \
    configslotcountdialog.h \
    configurepage/databasepage.h \
    configurepage/mappingpage.h \
    conversion.h \
    core/busdataframe.h \
    core/channel.h \
    core/databasemanager.h \
    core/devicelinkmanager.h \
    core/etharxmlserviceinfo.h \
    core/projectobject.h \
    core/pythonhandler.h \
    core/settingsmanager.h \
    core/someiphelp.h \
    core/someipmanager.h \
    customaction.h \
    dbdisplaydialog/NodeType.h \
    dbdisplaydialog/arxmlfiledialog.h \
    dbdisplaydialog/canmsgdisplaydialog.h \
    dbdisplaydialog/configvectorsizedialog.h \
    dbdisplaydialog/dbdisplaydialog.h \
    dbdisplaydialog/dbdisplaytreeitem.h \
    dbdisplaydialog/ethernetmsgdisplaydialog.h \
    dbdisplaydialog/fxrmsgdisplaydialog.h \
    dbdisplaydialog/linmsgdisplaydialog.h \
    dbdisplaydialog/nodedisplaydialog.h \
    dbdisplaydialog/panelsiganaldisplaydialog.h \
    dbdisplaydialog/samelevelselectionmodel.h \
    dbdisplaydialog/servicepropertiesdialog.h \
    dbdisplaydialog/signaldisplaydialog.h \
    devicesetting/deviceconfig.h \
    devicesetting/fxrparameterinfo.h \
    devicesetting/ioconfigpage.h \
    devicesetting/msgsenderdialog.h \
    devicesetting/tprogressdialog.h \
    diagnose/ServiceInfo.h \
    diagnose/cdddata.h \
    diagnose/checkdiagnosisnamecollision.h \
    diagnose/dealDllFile/std_dllapi.h \
    diagnose/diagnosewindow.h \
    diagnose/myservicedisplaywidget.h \
    diagnose/serviceType/customsevice.h \
    diagnose/serviceType/service_14.h \
    diagnose/serviceType/Service_2e.h \
    diagnose/serviceType/service_19.h \
    diagnose/serviceType/service_22.h \
    diagnose/serviceType/service_23.h \
    diagnose/serviceType/service_24.h \
    diagnose/serviceType/service_28.h \
    diagnose/serviceType/service_2A.h \
    diagnose/serviceType/service_2C.h \
    diagnose/serviceType/service_2f.h \
    diagnose/serviceType/Service_FC.h \
    diagnose/serviceType/service_31.h \
    diagnose/serviceType/service_34.h \
    diagnose/serviceType/service_35.h \
    diagnose/serviceType/service_36.h \
    diagnose/serviceType/service_37.h \
    diagnose/serviceType/service_3D.h \
    diagnose/serviceType/service_3e.h \
    diagnose/serviceType/service_83.h \
    diagnose/serviceType/service_84.h \
    diagnose/serviceType/service_85.h \
    diagnose/serviceType/service_86.h \
    diagnose/serviceType/service_87.h \
    diagnose/serviceType/service_FB.h \
    diagnose/serviceType/service_FD.h \
    diagnose/serviceType/service_delay.h \
    diagnose/serviceType/service_diagsessionctrl.h \
    diagnose/serviceType/service_ecureset.h \
    diagnose/serviceType/service_scrtyaccess.h \
    diagnose/serviceType/servicebase.h \
    diagnose/servicegroupmodel.h \
    diagnose/servicegroupsetting.h \
    diagnose/servicemnu.h \
    diagnose/srecfile.h \
    diagnose/udstracemodel.h \
    diagnose/utils.h \
    framedata.h \
    getselectslotsdialog.h \
    globalconstants.h \
    iconfig.h \
    logformat.h \
    logparser/blflogparser.h \
    monitorpage/graphicpage/graphicwidget.h \
    monitorpage/logviewwindow/logviewthread.h \
    monitorpage/logviewwindow/logviewwidget.h \
    mainwindow.h \
    monitorpage/datawindow/datawindow.h \
    monitorpage/graphicpage/indexallocater.h \
    monitorpage/statistics/EthStatisticsWidget.h \
    monitorpage/statistics/canstatisticswidget.h \
    monitorpage/statistics/linstatisticswidget.h \
    monitorpage/tracepage/DiagnosticParser.h \
    monitorpage/tracepage/blflogwritter.h \
    monitorpage/tracepage/someiptraceitem.h \
    monitorpage/tracepage/tracefilterdata.h \
    monitorpage/tracepage/tracefoldmodel.h \
    monitorpage/tracepage/traceitem.h \
    monitorpage/tracepage/tracemodel.h \
    monitorpage/tracepage/tracepage.h \
    monitorpage/tracepage/traceproxymodel.h \
    monitorpage/tracepage/tracesettingdialog.h \
    monitorpage/tracepage/tracesomeipmodel.h \
    msgfilter.h \
    mybutton.h \
    nodeconfiguration/can/ecu/canconfigurationwidget.h \
    nodeconfiguration/can/ecu/canmsgdelegate.h \
    nodeconfiguration/can/ecu/canmsgmodel.h \
    nodeconfiguration/can/ecu/cansigdelegate.h \
    nodeconfiguration/can/ecu/cansigmodel.h \
    nodeconfiguration/ethernet/ecu/ethernetconfigurationwidget.h \
    nodeconfiguration/ethernet/ecu/ethernetservicemodel.h \
    nodeconfiguration/flexray/ecu/fxrconfigurationwidget.h \
    nodeconfiguration/flexray/ecu/fxrmsgdelegate.h \
    nodeconfiguration/flexray/ecu/fxrmsgmodel.h \
    nodeconfiguration/flexray/ecu/fxrsigdelegate.h \
    nodeconfiguration/flexray/ecu/fxrsigmodel.h \
    nodeconfiguration/doubleslider.h \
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
    panel/DragableTreeWidget.h \
    panel/GlobalDefine.h \
    panel/PanelPropertyEditorDialog.h \
    panel/PanelView.h \
    panel/PanelWindow.h \
    panel/lasaLog.h \
    panel/panelWidget/AnalogGauge.h \
    panel/panelWidget/Button.h \
    panel/panelWidget/ComboBox.h \
    panel/panelWidget/DisplayValue.h \
    panel/panelWidget/Gauge.h \
    panel/panelWidget/MediaPlayer/histogramwidget.h \
    panel/panelWidget/MediaPlayer/player.h \
    panel/panelWidget/MediaPlayer/playercontrols.h \
    panel/panelWidget/MediaPlayer/playlistmodel.h \
    panel/panelWidget/MediaPlayer/videowidget.h \
    panel/panelWidget/PanelWidgetBase.h \
    panel/panelWidget/Picture.h \
    panel/panelWidget/ProgressBar.h \
    panel/panelWidget/TextEditor.h \
    panel/panelWidget/TrackBar.h \
    panel/panelWidget/TrackBarFlatUI.h \
    panel/panelWidget/TrackBarNavLabel.h \
    panel/panelWidget/TrackBarSliderTip.h \
    panel/panelWidget/VerticalTrackBar.h \
    panel/panelWidget/checkbox.h \
    panel/panelWidget/clock.h \
    panel/panelWidget/controlgroupbox.h \
    panel/panelWidget/doublespinbox.h \
    panel/panelWidget/groupbox.h \
    panel/panelWidget/imageitem.h \
    panel/panelWidget/lcd.h \
    panel/panelWidget/ledbutton.h \
    panel/panelWidget/radiobutton.h \
    panel/panelWidget/rulertemp.h \
    panel/panelWidget/thermometer.h \
    periodicmessage/canperiodicmessage.h \
    periodicmessage/ethernetperiodicmessage.h \
    periodicmessage/fxrperiodicmessage.h \
    periodicmessage/linperiodicmessage.h \
    periodicmessage/lintransmitter.h \
    periodicmessage/recv/allmsgrecver.h \
    periodicmessage/recv/periodicmsgreceiver.h \
    periodicmessage/sendcanmsgtask.h \
    projectManager/projecthelp/projectloadhelper.h \
    projectManager/projecthelp/projectsavehelper.h \
    projectManager/projecthelp/workwindowmanager.h \
    projectManager/projectmanager.h \
    projectManager/xmodule.h \
    pythonhandlercontrol.h \
    requiredinstanceeventgroupiddialog.h \
    script/HelpDialog.h \
    script/bscore.h \
    script/csvwriter.h \
    script/eventThread.h \
    script/jedi.h \
    script/pycontainer.h \
    script/pythonCodeTextedit.h \
    script/pythonConsoleWindow.h \
    script/pythonIDE.h \
    script/scriptConstants.h \
    script/systemVariables/DiscreteMappingModel.h \
    script/systemVariables/SelectVariableDialog.h \
    script/systemVariables/SysVar.h \
    script/systemVariables/SysVarEditor.h \
    script/systemVariables/SysVarTableDialog.h \
    script/systemVariables/SysVarsModel.h \
    shortcutconfigdialog.h \
    simplecontrols/appinputdialog.h \
    simplecontrols/appmessagebox.h \
    simplecontrols/databaseloadrow.h \
    simplecontrols/filtertreewidget.h \
    simplecontrols/mappingloadrow.h \
    simplecontrols/netwrokdisplaytree.h \
    simplecontrols/pulleyfilter.h \
    simplecontrols/sizesigscrollarea.h \
    simplecontrols/timecurve.h \
    simplecontrols/tristatebutton.h \
    simplecontrols/workmdisubwindow.h \
    simplecontrols/workwindowproxystyle.h \
    simulationpage/SomeipItemType.h \
    simulationpage/addecudialog.h \
    simulationpage/addnode.h \
    simulationpage/busnode.h \
    simulationpage/customtreeview.h \
    simulationpage/dragabletreeview.h \
    simulationpage/fielddelegate.h \
    simulationpage/fielditem.h \
    simulationpage/fieldmodel.h \
    simulationpage/fieldproperties.h \
    simulationpage/instanceproperties.h \
    simulationpage/methoddelegate.h \
    simulationpage/methoditem.h \
    simulationpage/methodmodel.h \
    simulationpage/replaywidget/replaythread.h \
    simulationpage/sendmsgwidget/sendethernetmsgwidget.h \
    simulationpage/sendmsgwidget/sendfxrmsgwidget.h \
    simulationpage/simulationnode/canpredefinednode.h \
    simulationpage/simulationnode/fxrpredefinednode.h \
    simulationpage/simulationnode/lincustomnode.h \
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
    simulationpage/someipoffersubscriptinfo.h \
    simulationpage/someipserverclientsettingwindow.h \
    simulationpage/someiptracemodel.h \
    simulationpage/virtualnode.h \
    system/someipinterfacesettingdialog.h \
    upgrade/ChangeLogDialog.h \
    upgrade/downloader.h \
    upgrade/qSimpleUpdater.h \
    upgrade/updatedialog.h \
    upgrade/updater.h \
    xbase/ecuresource.h \
    xbase/ecutypes.h \
    xblock/saveconfiginterface.h


SOURCES += \
    PWMSetting/iopwm.cpp \
    aboutdialog/aboutdialog.cpp \
    Log2CsvConvertor/log2csv.cpp \
    Log2CsvConvertor/logtocsvconvertor.cpp \
    aboutdialog/languagesetdialog.cpp \
    appconfig.cpp \
    busyindicator/QProgressIndicator.cpp \
    busyindicator/busyindicator.cpp \
    canE2eSetting/cane2e.cpp \
    canbittiming.cpp \
    carconfig/carconfigwindow.cpp \
    configslotcountdialog.cpp \
    configurepage/databasepage.cpp \
    configurepage/mappingpage.cpp \
    conversion.cpp \
    core/busdataframe.cpp \
    core/databasemanager.cpp \
    core/devicelinkmanager.cpp \
    core/etharxmlserviceinfo.cpp \
    core/projectobject.cpp \
    core/pythonhandler.cpp \
    core/settingsmanager.cpp \
    core/someiphelp.cpp \
    core/someipmanager.cpp \
    customaction.cpp \
    dbdisplaydialog/arxmlfiledialog.cpp \
    dbdisplaydialog/canmsgdisplaydialog.cpp \
    dbdisplaydialog/configvectorsizedialog.cpp \
    dbdisplaydialog/dbdisplaydialog.cpp \
    dbdisplaydialog/dbdisplaytreeitem.cpp \
    dbdisplaydialog/ethernetmsgdisplaydialog.cpp \
    dbdisplaydialog/fxrmsgdisplaydialog.cpp \
    dbdisplaydialog/linmsgdisplaydialog.cpp \
    dbdisplaydialog/nodedisplaydialog.cpp \
    dbdisplaydialog/panelsiganaldisplaydialog.cpp \
    dbdisplaydialog/samelevelselectionmodel.cpp \
    dbdisplaydialog/servicepropertiesdialog.cpp \
    dbdisplaydialog/signaldisplaydialog.cpp \
    devicesetting/deviceconfig.cpp \
    devicesetting/fxrparameterinfo.cpp \
    devicesetting/ioconfigpage.cpp \
    devicesetting/msgsenderdialog.cpp \
    diagnose/ServiceInfo.cpp \
    diagnose/cdddata.cpp \
    diagnose/checkdiagnosisnamecollision.cpp \
    diagnose/diagnosewindow.cpp \
#    diagnose/doip/doipadu.cpp \
#    diagnose/doip/prot_iso13400.cpp \
    diagnose/myservicedisplaywidget.cpp \
    diagnose/serviceType/customsevice.cpp \
    diagnose/serviceType/service_14.cpp \
    diagnose/serviceType/Service_2e.cpp \
    diagnose/serviceType/service_19.cpp \
    diagnose/serviceType/service_22.cpp \
    diagnose/serviceType/service_23.cpp \
    diagnose/serviceType/service_24.cpp \
    diagnose/serviceType/service_28.cpp \
    diagnose/serviceType/service_2A.cpp \
    diagnose/serviceType/service_2C.cpp \
    diagnose/serviceType/service_2f.cpp \
    diagnose/serviceType/service_31.cpp \
    diagnose/serviceType/service_34.cpp \
    diagnose/serviceType/service_35.cpp \
    diagnose/serviceType/service_36.cpp \
    diagnose/serviceType/service_37.cpp \
    diagnose/serviceType/service_3D.cpp \
    diagnose/serviceType/service_3e.cpp \
    diagnose/serviceType/service_83.cpp \
    diagnose/serviceType/service_84.cpp \
    diagnose/serviceType/service_85.cpp \
    diagnose/serviceType/service_86.cpp \
    diagnose/serviceType/service_87.cpp \
    diagnose/serviceType/service_FB.cpp \
    diagnose/serviceType/service_FC.cpp \
    diagnose/serviceType/service_FD.cpp \
    diagnose/serviceType/service_delay.cpp \
    diagnose/serviceType/service_diagsessionctrl.cpp \
    diagnose/serviceType/service_ecureset.cpp \
    diagnose/serviceType/service_scrtyaccess.cpp \
    diagnose/serviceType/servicebase.cpp \
    diagnose/servicegroupmodel.cpp \
    diagnose/servicegroupsetting.cpp \
    diagnose/servicemnu.cpp \
    diagnose/srecfile.cpp \
    diagnose/udstracemodel.cpp \
    diagnose/utils.cpp \
    getselectslotsdialog.cpp \
    globalconstants.cpp \
    iconfig.cpp \
    logparser/blflogparser.cpp \
    monitorpage/graphicpage/graphicwidget.cpp \
    monitorpage/logviewwindow/logviewthread.cpp \
    monitorpage/logviewwindow/logviewwidget.cpp \
    main.cpp \
    mainwindow.cpp \
    monitorpage/datawindow/datawindow.cpp \
    monitorpage/graphicpage/indexallocater.cpp \
    monitorpage/statistics/EthStatisticsWidget.cpp \
    monitorpage/statistics/canstatisticswidget.cpp \
    monitorpage/statistics/linstatisticswidget.cpp \
    monitorpage/tracepage/DiagnosticParser.cpp \
    monitorpage/tracepage/blflogwritter.cpp \
    monitorpage/tracepage/someiptraceitem.cpp \
    monitorpage/tracepage/tracefoldmodel.cpp \
    monitorpage/tracepage/traceitem.cpp \
    monitorpage/tracepage/tracemodel.cpp \
    monitorpage/tracepage/tracepage.cpp \
    monitorpage/tracepage/traceproxymodel.cpp \
    monitorpage/tracepage/tracesettingdialog.cpp \
    monitorpage/tracepage/tracesomeipmodel.cpp \
    msgfilter.cpp \
    mybutton.cpp \
    nodeconfiguration/can/ecu/canconfigurationwidget.cpp \
    nodeconfiguration/can/ecu/canmsgdelegate.cpp \
    nodeconfiguration/can/ecu/canmsgmodel.cpp \
    nodeconfiguration/can/ecu/cansigdelegate.cpp \
    nodeconfiguration/can/ecu/cansigmodel.cpp \
    nodeconfiguration/ethernet/ecu/ethernetconfigurationwidget.cpp \
    nodeconfiguration/ethernet/ecu/ethernetservicemodel.cpp \
    nodeconfiguration/flexray/ecu/fxrconfigurationwidget.cpp \
    nodeconfiguration/flexray/ecu/fxrmsgdelegate.cpp \
    nodeconfiguration/flexray/ecu/fxrmsgmodel.cpp \
    nodeconfiguration/flexray/ecu/fxrsigdelegate.cpp \
    nodeconfiguration/flexray/ecu/fxrsigmodel.cpp \
    nodeconfiguration/doubleslider.cpp \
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
    panel/DragableTreeWidget.cpp \
    panel/GlobalDefine.cpp \
    panel/PanelPropertyEditorDialog.cpp \
    panel/PanelView.cpp \
    panel/PanelWindow.cpp \
    panel/lasaLog.cpp \
    panel/panelWidget/AnalogGauge.cpp \
    panel/panelWidget/Button.cpp \
    panel/panelWidget/ComboBox.cpp \
    panel/panelWidget/DisplayValue.cpp \
    panel/panelWidget/Gauge.cpp \
    panel/panelWidget/MediaPlayer/histogramwidget.cpp \
    panel/panelWidget/MediaPlayer/player.cpp \
    panel/panelWidget/MediaPlayer/playercontrols.cpp \
    panel/panelWidget/MediaPlayer/playlistmodel.cpp \
    panel/panelWidget/MediaPlayer/videowidget.cpp \
    panel/panelWidget/PanelWidgetBase.cpp \
    panel/panelWidget/Picture.cpp \
    panel/panelWidget/ProgressBar.cpp \
    panel/panelWidget/TextEditor.cpp \
    panel/panelWidget/TrackBar.cpp \
    panel/panelWidget/TrackBarFlatUI.cpp \
    panel/panelWidget/TrackBarNavLabel.cpp \
    panel/panelWidget/TrackBarSliderTip.cpp \
    panel/panelWidget/VerticalTrackBar.cpp \
    panel/panelWidget/checkbox.cpp \
    panel/panelWidget/clock.cpp \
    panel/panelWidget/controlgroupbox.cpp \
    panel/panelWidget/doublespinbox.cpp \
    panel/panelWidget/groupbox.cpp \
    panel/panelWidget/imageitem.cpp \
    panel/panelWidget/lcd.cpp \
    panel/panelWidget/ledbutton.cpp \
    panel/panelWidget/radiobutton.cpp \
    panel/panelWidget/rulertemp.cpp \
    panel/panelWidget/thermometer.cpp \
    periodicmessage/canperiodicmessage.cpp \
    periodicmessage/ethernetperiodicmessage.cpp \
    periodicmessage/fxrperiodicmessage.cpp \
    periodicmessage/linperiodicmessage.cpp \
    periodicmessage/lintransmitter.cpp \
    periodicmessage/recv/allmsgrecver.cpp \
    periodicmessage/recv/periodicmsgreceiver.cpp \
    periodicmessage/sendcanmsgtask.cpp \
    projectManager/projecthelp/projectloadhelper.cpp \
    projectManager/projecthelp/projectsavehelper.cpp \
    projectManager/projecthelp/workwindowmanager.cpp \
    projectManager/projectmanager.cpp \
    projectManager/xmodule.cpp \
    pythonhandlercontrol.cpp \
    requiredinstanceeventgroupiddialog.cpp \
    script/HelpDialog.cpp \
    script/bscore.cpp \
    script/csvwriter.cpp \
    script/eventThread.cpp \
    script/jedi.cpp \
    script/pycontainer.cpp \
    script/pythonCodeTextedit.cpp \
    script/pythonConsoleWindow.cpp \
    script/pythonIDE.cpp \
    script/systemVariables/DiscreteMappingModel.cpp \
    script/systemVariables/SelectVariableDialog.cpp \
    script/systemVariables/SysVar.cpp \
    script/systemVariables/SysVarEditor.cpp \
    script/systemVariables/SysVarTableDialog.cpp \
    script/systemVariables/SysVarsModel.cpp \
    shortcutconfigdialog.cpp \
    simplecontrols/appinputdialog.cpp \
    simplecontrols/appmessagebox.cpp \
    simplecontrols/databaseloadrow.cpp \
    simplecontrols/filtertreewidget.cpp \
    simplecontrols/mappingloadrow.cpp \
    simplecontrols/netwrokdisplaytree.cpp \
    simplecontrols/pulleyfilter.cpp \
    simplecontrols/sizesigscrollarea.cpp \
    simplecontrols/timecurve.cpp \
    simplecontrols/workmdisubwindow.cpp \
    simplecontrols/workwindowproxystyle.cpp \
    simulationpage/SomeipItemType.cpp \
    simulationpage/addecudialog.cpp \
    simulationpage/addnode.cpp \
    simulationpage/busnode.cpp \
    simulationpage/customtreeview.cpp \
    simulationpage/dragabletreeview.cpp \
    simulationpage/fielddelegate.cpp \
    simulationpage/fielditem.cpp \
    simulationpage/fieldmodel.cpp \
    simulationpage/fieldproperties.cpp \
    simulationpage/instanceproperties.cpp \
    simulationpage/methoddelegate.cpp \
    simulationpage/methoditem.cpp \
    simulationpage/methodmodel.cpp \
    simulationpage/replaywidget/replaythread.cpp \
    simulationpage/sendmsgwidget/sendethernetmsgwidget.cpp \
    simulationpage/sendmsgwidget/sendfxrmsgwidget.cpp \
    simulationpage/simulationnode/canpredefinednode.cpp \
    simulationpage/simulationnode/fxrpredefinednode.cpp \
    simulationpage/simulationnode/lincustomnode.cpp \
    simulationpage/simulationnode/linpredefinednode.cpp \
    simulationpage/rootnode.cpp \
    simulationpage/nodedisplaywidget.cpp \
    simulationpage/replaywidget/replaycanwidget.cpp \
    simulationpage/sendmsgwidget/sendcanmsgwidget.cpp \
    simulationpage/sendmsgwidget/sendlinmsgwidget.cpp \
    simulationpage/simulationarea.cpp \
    simulationpage/simulationnode/linschedulenode.cpp \
    simulationpage/simulationpage.cpp \
    simulationpage/someipoffersubscriptinfo.cpp \
    simulationpage/someipserverclientsettingwindow.cpp \
    simulationpage/someiptracemodel.cpp \
    simulationpage/virtualnode.cpp \
    system/someipinterfacesettingdialog.cpp \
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
INCLUDEPATH += $$PWD/busyindicator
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
INCLUDEPATH += $$PWD/periodicmessage/recv
INCLUDEPATH += $$PWD/projectManager
INCLUDEPATH += $$PWD/projectManager/projecthelp
INCLUDEPATH += $$PWD/devicesetting
INCLUDEPATH += $$PWD/system
INCLUDEPATH += $$PWD/script
INCLUDEPATH += $$PWD/script/systemVariables

INCLUDEPATH += $$PWD/xbase
INCLUDEPATH += $$PWD/carconfig
INCLUDEPATH += $$PWD/onboardapplication
INCLUDEPATH += $$PWD/Log2CsvConvertor
INCLUDEPATH += $$PWD/logparser
INCLUDEPATH += $$PWD/aboutdialog
INCLUDEPATH += $$PWD/upgrade
INCLUDEPATH += $$PWD/script
INCLUDEPATH += $$PWD/include/binlog
INCLUDEPATH += $$PWD/libqcustomplot
INCLUDEPATH += $$PWD/diagnose
INCLUDEPATH += $$PWD/diagnose/serviceType
#INCLUDEPATH += $$PWD/diagnose/doip
INCLUDEPATH += $$PWD/panel
INCLUDEPATH += $$PWD/panel/panelWidget
INCLUDEPATH += $$PWD/panel/panelWidget/MediaPlayer

#pythonqt
INCLUDEPATH += $$PWD/include/pythonqt/PythonQt
INCLUDEPATH += $$PWD/include/pythonqt/PythonQtGui
INCLUDEPATH += $$PWD/libpythonqt/src/gui

include($$PWD/libqcustomplot/libqcustomplot.pri)
include($$PWD/utils/utils.pri)

#动态库头文件
INCLUDEPATH += $$PWD/../libqScintilla
INCLUDEPATH += $$PWD/../libqtdbc/inc
INCLUDEPATH += $$PWD/../libqScintilla/src/Qsci
INCLUDEPATH += $$PWD/../libqtfibex/inc
INCLUDEPATH += $$PWD/../libqtldf/inc
INCLUDEPATH += $$PWD/../libqxtbase
INCLUDEPATH += $$PWD/../qtcsv/include/qtcsv
INCLUDEPATH += $$PWD/../DeBusComLib/publicheader
INCLUDEPATH += $$PWD/../DeBusDoip
INCLUDEPATH += $$PWD/../EthernetArxmlParser
INCLUDEPATH += $$PWD/../DeBusSomeip/public
INCLUDEPATH += $$PWD/../DeBusSomeip/private
INCLUDEPATH += $$PWD/../AutosarArxmlParser
INCLUDEPATH += $$(XML2_INCLUDE)

include($$PWD/../common.pri)

LIBS += -L$$lib_out_dir \
        -llibqtdbc      \
        -llibqtfibex    \
        -llibQtLdf      \
        -llibqxtbase    \
        -llibqScintilla \
        -lqtcsv         \
        -lDeBusComLib    \
        -lDeBusDoip        \
        -lAutosarArxmlParser      \
        -lDeBusSomeip      \
        -lEthernetArxmlParser

PLAT= x86
contains(QT_ARCH, i386){
        message("32-bit")
        PLAT= x86
        PYTHON_PATH = $$(PYTHON32_PATH)
    } else {
        message("64-bit")
        PYTHON_PATH = $$(PYTHON64_PATH)
        PLAT= x64
    }

LIBS += -L$$PWD/lib/$${PLAT}     \
        -lbinlog        \
        -llibpythonqt \
        -llibMiniDrMingw

LIBS += -L$${PYTHON_PATH} \
        -lpython38

INCLUDEPATH += $$(BOOST)
INCLUDEPATH += $${PYTHON_PATH}/include

#message($$INCLUDEPATH)

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resource.qrc

TRANSLATIONS += \
    resource/busCN.ts \
    resource/busEN.ts

RC_FILE = app.rc

# 使用xcopy命令复制所有.py文件
TargetPy = $$PWD/resource/PyFiles
TargetPy = $$replace(TargetPy, /, \\)  # 将正斜杠转换为反斜杠
fin_out_dir = $$lib_out_dir/PyFileLibs
fin_out_dir = $$replace(fin_out_dir, /, \\)
# QMAKE_POST_LINK += mkdir -p $$shell_path($$fin_out_dir) || exit 0
message($$shell_path($${TargetPy}\\*.py))
message(fin_out_dir:$$fin_out_dir)
CONFIG(release, debug|release){
QMAKE_POST_LINK += $$quote(&& copy /y \"$${TargetPy}\\*py\" \"$${fin_out_dir}\");
}else{
QMAKE_POST_LINK += $$quote(copy /y \"$${TargetPy}\\*py\" \"$${fin_out_dir}\");
}

CONFIG(release, debug|release){

#编译后把目标文件名称改为
RENAMEFILENAME = "DeBus Explorer"
RENAMEFILEFULLPATH=$${DEST_COPY_DIR}/$${RENAMEFILENAME}$${TARGETEXTNAME}
mvsrcfile=$$replace(DESTFILEFULLPATH, /, \\)
mvtargetfile=$$replace(RENAMEFILEFULLPATH, /, \\)
QMAKE_POST_LINK += $$quote(&& move /Y \"$${mvsrcfile}\" \"$${mvtargetfile}\")


}

