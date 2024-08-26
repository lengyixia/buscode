QT       += core gui concurrent xml

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

INCLUDEPATH += $$PWD/utility
INCLUDEPATH += $$PWD/MC
INCLUDEPATH += $$PWD/a2l
INCLUDEPATH += $$PWD/a2l/ASAP2
INCLUDEPATH += $$PWD/a2l/ASAP2/Items
INCLUDEPATH += $$PWD/a2l/ASAP2/Nodes
INCLUDEPATH += $$PWD/a2l/DataModels

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    A2lWidget.cpp \
    DragableTreeWidget.cpp \
    EcuWidget.cpp \
    GlobalDefine.cpp \
    MC/CValueEditor.cpp \
    MC/CurveWindow.cpp \
    MC/MCWidget.cpp \
    MC/MGraphicsWindow.cpp \
    MC/MValueWindow.cpp \
    MC/McSubWidget.cpp \
    MC/McViewBase.cpp \
    MemoryWidget.cpp \
    ParameterWidget.cpp \
    a2l/ASAP2/Items/addr_epk.cpp \
    a2l/ASAP2/Items/alignment_byte.cpp \
    a2l/ASAP2/Items/alignment_float32_ieee.cpp \
    a2l/ASAP2/Items/alignment_float64_ieee.cpp \
    a2l/ASAP2/Items/alignment_long.cpp \
    a2l/ASAP2/Items/alignment_word.cpp \
    a2l/ASAP2/Items/annotation_label.cpp \
    a2l/ASAP2/Items/annotation_origin.cpp \
    a2l/ASAP2/Items/array_size.cpp \
    a2l/ASAP2/Items/axis_pts_ref.cpp \
    a2l/ASAP2/Items/axis_pts_x.cpp \
    a2l/ASAP2/Items/axis_pts_y.cpp \
    a2l/ASAP2/Items/bit_mask.cpp \
    a2l/ASAP2/Items/byte_order.cpp \
    a2l/ASAP2/Items/calibration_handle_text.cpp \
    a2l/ASAP2/Items/coeffs.cpp \
    a2l/ASAP2/Items/coeffs_linear.cpp \
    a2l/ASAP2/Items/compu_tab_ref.cpp \
    a2l/ASAP2/Items/cpu_type.cpp \
    a2l/ASAP2/Items/customer.cpp \
    a2l/ASAP2/Items/customer_no.cpp \
    a2l/ASAP2/Items/data_size.cpp \
    a2l/ASAP2/Items/default_value.cpp \
    a2l/ASAP2/Items/default_value_numeric.cpp \
    a2l/ASAP2/Items/deposit.cpp \
    a2l/ASAP2/Items/display_identifier.cpp \
    a2l/ASAP2/Items/ecu.cpp \
    a2l/ASAP2/Items/ecu_address.cpp \
    a2l/ASAP2/Items/ecu_address_extension.cpp \
    a2l/ASAP2/Items/epk.cpp \
    a2l/ASAP2/Items/extended_limits.cpp \
    a2l/ASAP2/Items/fix_axis_par.cpp \
    a2l/ASAP2/Items/fix_axis_par_dist.cpp \
    a2l/ASAP2/Items/fnc_values.cpp \
    a2l/ASAP2/Items/format.cpp \
    a2l/ASAP2/Items/formula_inv.cpp \
    a2l/ASAP2/Items/function_version.cpp \
    a2l/ASAP2/Items/item.cpp \
    a2l/ASAP2/Items/matrix_dim.cpp \
    a2l/ASAP2/Items/max_refresh.cpp \
    a2l/ASAP2/Items/no_axis_pts_x.cpp \
    a2l/ASAP2/Items/no_axis_pts_y.cpp \
    a2l/ASAP2/Items/number.cpp \
    a2l/ASAP2/Items/phone_no.cpp \
    a2l/ASAP2/Items/project_no.cpp \
    a2l/ASAP2/Items/read_only.cpp \
    a2l/ASAP2/Items/ref_unit.cpp \
    a2l/ASAP2/Items/root.cpp \
    a2l/ASAP2/Items/s_rec_layout.cpp \
    a2l/ASAP2/Items/si_exponents.cpp \
    a2l/ASAP2/Items/src_addr_x.cpp \
    a2l/ASAP2/Items/src_addr_y.cpp \
    a2l/ASAP2/Items/static_record_layout.cpp \
    a2l/ASAP2/Items/status_string_ref.cpp \
    a2l/ASAP2/Items/supplier.cpp \
    a2l/ASAP2/Items/system_constant.cpp \
    a2l/ASAP2/Items/unit_conversion.cpp \
    a2l/ASAP2/Items/user.cpp \
    a2l/ASAP2/Items/version.cpp \
    a2l/ASAP2/Nodes/a2lfile.cpp \
    a2l/ASAP2/Nodes/a2ml.cpp \
    a2l/ASAP2/Nodes/annotation.cpp \
    a2l/ASAP2/Nodes/annotation_text.cpp \
    a2l/ASAP2/Nodes/axis_descr.cpp \
    a2l/ASAP2/Nodes/axis_pts.cpp \
    a2l/ASAP2/Nodes/calibration_handle.cpp \
    a2l/ASAP2/Nodes/calibration_method.cpp \
    a2l/ASAP2/Nodes/characteristic.cpp \
    a2l/ASAP2/Nodes/compu_method.cpp \
    a2l/ASAP2/Nodes/compu_tab.cpp \
    a2l/ASAP2/Nodes/compu_vtab.cpp \
    a2l/ASAP2/Nodes/compu_vtab_range.cpp \
    a2l/ASAP2/Nodes/dbfile.cpp \
    a2l/ASAP2/Nodes/def_characteristic.cpp \
    a2l/ASAP2/Nodes/fix_axis_par_list.cpp \
    a2l/ASAP2/Nodes/formula.cpp \
    a2l/ASAP2/Nodes/function.cpp \
    a2l/ASAP2/Nodes/function_list.cpp \
    a2l/ASAP2/Nodes/group.cpp \
    a2l/ASAP2/Nodes/header.cpp \
    a2l/ASAP2/Nodes/if_data.cpp \
    a2l/ASAP2/Nodes/in_measurement.cpp \
    a2l/ASAP2/Nodes/loc_measurement.cpp \
    a2l/ASAP2/Nodes/measurement.cpp \
    a2l/ASAP2/Nodes/memory_layout.cpp \
    a2l/ASAP2/Nodes/memory_segment.cpp \
    a2l/ASAP2/Nodes/mod_common.cpp \
    a2l/ASAP2/Nodes/mod_par.cpp \
    a2l/ASAP2/Nodes/module.cpp \
    a2l/ASAP2/Nodes/out_measurement.cpp \
    a2l/ASAP2/Nodes/project.cpp \
    a2l/ASAP2/Nodes/record_layout.cpp \
    a2l/ASAP2/Nodes/ref_characteristic.cpp \
    a2l/ASAP2/Nodes/ref_measurement.cpp \
    a2l/ASAP2/Nodes/sub_function.cpp \
    a2l/ASAP2/Nodes/sub_group.cpp \
    a2l/ASAP2/Nodes/unit.cpp \
    a2l/ASAP2/a2lgrammar.cpp \
    a2l/ASAP2/lexer.cpp \
    a2l/ASAP2/node.cpp \
    a2l/DataModels/a2ltreemodel.cpp \
    main.cpp \
    MainWindow.cpp \
    utility/lasaLog.cpp

HEADERS += \
    A2lWidget.h \
    DragableTreeWidget.h \
    EcuWidget.h \
    GlobalDefine.h \
    MC/CValueEditor.h \
    MC/CurveWindow.h \
    MC/MCWidget.h \
    MC/MGraphicsWindow.h \
    MC/MValueWindow.h \
    MC/McSubWidget.h \
    MainWindow.h \
    MC/McViewBase.h \
    MemoryWidget.h \
    ParameterWidget.h \
    a2l/ASAP2/Items/addr_epk.h \
    a2l/ASAP2/Items/alignment_byte.h \
    a2l/ASAP2/Items/alignment_float32_ieee.h \
    a2l/ASAP2/Items/alignment_float64_ieee.h \
    a2l/ASAP2/Items/alignment_long.h \
    a2l/ASAP2/Items/alignment_word.h \
    a2l/ASAP2/Items/annotation_label.h \
    a2l/ASAP2/Items/annotation_origin.h \
    a2l/ASAP2/Items/array_size.h \
    a2l/ASAP2/Items/axis_pts_ref.h \
    a2l/ASAP2/Items/axis_pts_x.h \
    a2l/ASAP2/Items/axis_pts_y.h \
    a2l/ASAP2/Items/bit_mask.h \
    a2l/ASAP2/Items/byte_order.h \
    a2l/ASAP2/Items/calibration_handle_text.h \
    a2l/ASAP2/Items/coeffs.h \
    a2l/ASAP2/Items/coeffs_linear.h \
    a2l/ASAP2/Items/compu_tab_ref.h \
    a2l/ASAP2/Items/cpu_type.h \
    a2l/ASAP2/Items/customer.h \
    a2l/ASAP2/Items/customer_no.h \
    a2l/ASAP2/Items/data_size.h \
    a2l/ASAP2/Items/default_value.h \
    a2l/ASAP2/Items/default_value_numeric.h \
    a2l/ASAP2/Items/deposit.h \
    a2l/ASAP2/Items/display_identifier.h \
    a2l/ASAP2/Items/ecu.h \
    a2l/ASAP2/Items/ecu_address.h \
    a2l/ASAP2/Items/ecu_address_extension.h \
    a2l/ASAP2/Items/epk.h \
    a2l/ASAP2/Items/extended_limits.h \
    a2l/ASAP2/Items/fix_axis_par.h \
    a2l/ASAP2/Items/fix_axis_par_dist.h \
    a2l/ASAP2/Items/fnc_values.h \
    a2l/ASAP2/Items/format.h \
    a2l/ASAP2/Items/formula_inv.h \
    a2l/ASAP2/Items/function_version.h \
    a2l/ASAP2/Items/item.h \
    a2l/ASAP2/Items/matrix_dim.h \
    a2l/ASAP2/Items/max_refresh.h \
    a2l/ASAP2/Items/no_axis_pts_x.h \
    a2l/ASAP2/Items/no_axis_pts_y.h \
    a2l/ASAP2/Items/number.h \
    a2l/ASAP2/Items/phone_no.h \
    a2l/ASAP2/Items/project_no.h \
    a2l/ASAP2/Items/read_only.h \
    a2l/ASAP2/Items/ref_unit.h \
    a2l/ASAP2/Items/root.h \
    a2l/ASAP2/Items/s_rec_layout.h \
    a2l/ASAP2/Items/si_exponents.h \
    a2l/ASAP2/Items/src_addr_x.h \
    a2l/ASAP2/Items/src_addr_y.h \
    a2l/ASAP2/Items/static_record_layout.h \
    a2l/ASAP2/Items/status_string_ref.h \
    a2l/ASAP2/Items/supplier.h \
    a2l/ASAP2/Items/system_constant.h \
    a2l/ASAP2/Items/unit_conversion.h \
    a2l/ASAP2/Items/user.h \
    a2l/ASAP2/Items/version.h \
    a2l/ASAP2/Nodes/a2lfile.h \
    a2l/ASAP2/Nodes/a2ml.h \
    a2l/ASAP2/Nodes/annotation.h \
    a2l/ASAP2/Nodes/annotation_text.h \
    a2l/ASAP2/Nodes/axis_descr.h \
    a2l/ASAP2/Nodes/axis_pts.h \
    a2l/ASAP2/Nodes/calibration_handle.h \
    a2l/ASAP2/Nodes/calibration_method.h \
    a2l/ASAP2/Nodes/characteristic.h \
    a2l/ASAP2/Nodes/compu_method.h \
    a2l/ASAP2/Nodes/compu_tab.h \
    a2l/ASAP2/Nodes/compu_vtab.h \
    a2l/ASAP2/Nodes/compu_vtab_range.h \
    a2l/ASAP2/Nodes/dbfile.h \
    a2l/ASAP2/Nodes/def_characteristic.h \
    a2l/ASAP2/Nodes/fix_axis_par_list.h \
    a2l/ASAP2/Nodes/formula.h \
    a2l/ASAP2/Nodes/function.h \
    a2l/ASAP2/Nodes/function_list.h \
    a2l/ASAP2/Nodes/group.h \
    a2l/ASAP2/Nodes/header.h \
    a2l/ASAP2/Nodes/if_data.h \
    a2l/ASAP2/Nodes/in_measurement.h \
    a2l/ASAP2/Nodes/loc_measurement.h \
    a2l/ASAP2/Nodes/measurement.h \
    a2l/ASAP2/Nodes/memory_layout.h \
    a2l/ASAP2/Nodes/memory_segment.h \
    a2l/ASAP2/Nodes/mod_common.h \
    a2l/ASAP2/Nodes/mod_par.h \
    a2l/ASAP2/Nodes/module.h \
    a2l/ASAP2/Nodes/out_measurement.h \
    a2l/ASAP2/Nodes/project.h \
    a2l/ASAP2/Nodes/record_layout.h \
    a2l/ASAP2/Nodes/ref_characteristic.h \
    a2l/ASAP2/Nodes/ref_measurement.h \
    a2l/ASAP2/Nodes/sub_function.h \
    a2l/ASAP2/Nodes/sub_group.h \
    a2l/ASAP2/Nodes/unit.h \
    a2l/ASAP2/a2lgrammar.h \
    a2l/ASAP2/basefactory.h \
    a2l/ASAP2/lexer.h \
    a2l/ASAP2/node.h \
    a2l/DataModels/a2ltreemodel.h \
    utility/lasaLog.h

FORMS += \
    A2lWidget.ui \
    EcuWidget.ui \
    MC/CValueEditor.ui \
    MC/CurveWindow.ui \
    MC/MCWidget.ui \
    MC/MGraphicsWindow.ui \
    MC/MValueWindow.ui \
    MainWindow.ui \
    MemoryWidget.ui \
    ParameterWidget.ui

TRANSLATIONS += \
    DYCaliTool_zh_CN.ts

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    Icon.qrc
