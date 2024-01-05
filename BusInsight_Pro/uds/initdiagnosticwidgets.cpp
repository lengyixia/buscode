#include "diagnosticwindow.h"
#include "ui_diagnosticwindow.h"

/// @date: 2023.08.30 change by name
/// @brief:

void DiagnosticWindow::enableServiceNameEditFunction()
{
    //service name signals and slot on every widget
    connect(ui->leGroupServiceName, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x10, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x11, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x27, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x28, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x3E, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x83, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x84, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x85, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x86, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x87, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);

    connect(ui->leServiceName0x22, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x23, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x24, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x2A, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x2C, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x2E, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x3D, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x14, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x19, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x2F, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x31, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x34, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x35, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x36, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0x37, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0xFF, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0xFE, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0xFD, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0xFC, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
    connect(ui->leServiceName0xFB, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleServiceNameChanged);
}


void DiagnosticWindow::newdiagnoseservice()
{

    handleLaunchService();
}
void DiagnosticWindow::initSuppressPosResConnections()
{
    //service name signals and slot on every widget
    connect(ui->ckSuppressPosRes0x10, &QCheckBox::toggled, this, &DiagnosticWindow::handleSuppressPosResChanged);
    connect(ui->ckSuppressPosRes0x11, &QCheckBox::toggled, this, &DiagnosticWindow::handleSuppressPosResChanged);
    connect(ui->ckSuppressPosRes0x27, &QCheckBox::toggled, this, &DiagnosticWindow::handleSuppressPosResChanged);
    connect(ui->ckSuppressPosRes0x28, &QCheckBox::toggled, this, &DiagnosticWindow::handleSuppressPosResChanged);
    connect(ui->ckSuppressPosRes0x3E, &QCheckBox::toggled, this, &DiagnosticWindow::handleSuppressPosResChanged);
    connect(ui->ckSuppressPosRes0x85, &QCheckBox::toggled, this, &DiagnosticWindow::handleSuppressPosResChanged);
    connect(ui->ckSuppressPosRes0x19, &QCheckBox::toggled, this, &DiagnosticWindow::handleSuppressPosResChanged);
    connect(ui->ckSuppressPosRes0x31, &QCheckBox::toggled, this, &DiagnosticWindow::handleSuppressPosResChanged);
    connect(ui->ckSuppressPosRes0xFC, &QCheckBox::toggled, this, &DiagnosticWindow::handleSuppressPosResChanged);
    connect(ui->ckSuppressPosRes0xFF, &QCheckBox::toggled, this, &DiagnosticWindow::handleSuppressPosResChanged);
}

void DiagnosticWindow::initRequestIdConnections()
{
    connect(ui->leReqId0x11, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x10, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x11, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x27, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x28, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x3E, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x83, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x84, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x85, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x86, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x87, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);

    connect(ui->leReqId0x22, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x23, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x24, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x2A, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x2C, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x2E, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x3D, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);

    connect(ui->leReqId0x14, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x19, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);

    connect(ui->leReqId0x2F, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);

    connect(ui->leReqId0x31, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);

    connect(ui->leReqId0x34, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x35, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x36, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0x37, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
    connect(ui->leReqId0xFF, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleRequestIdEditingFinished);
}

void DiagnosticWindow::initDTCStatusMaskConnections()
{
    //cbDTCStatusMaskBit0
    connect(ui->cbDTCStatusMaskBit0, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(0, checked);
    });

    connect(ui->cbDTCStatusMaskBit1, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(1, checked);
    });

    connect(ui->cbDTCStatusMaskBit2, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(2, checked);
    });

    connect(ui->cbDTCStatusMaskBit3, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(3, checked);
    });

    connect(ui->cbDTCStatusMaskBit4, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(4, checked);
    });

    connect(ui->cbDTCStatusMaskBit5, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(5, checked);
    });

    connect(ui->cbDTCStatusMaskBit6, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(6, checked);
    });

    connect(ui->cbDTCStatusMaskBit7, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(7, checked);
    });

    //cbDTCStatusMaskSeverityBit5
    connect(ui->cbDTCStatusMaskSeverityBit0, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(0, checked);
    });

    connect(ui->cbDTCStatusMaskSeverityBit1, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(1, checked);
    });

    connect(ui->cbDTCStatusMaskSeverityBit2, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(2, checked);
    });

    connect(ui->cbDTCStatusMaskSeverityBit3, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(3, checked);
    });

    connect(ui->cbDTCStatusMaskSeverityBit4, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(4, checked);
    });

    connect(ui->cbDTCStatusMaskSeverityBit5, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(5, checked);
    });

    connect(ui->cbDTCStatusMaskSeverityBit6, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(6, checked);
    });

    connect(ui->cbDTCStatusMaskSeverityBit7, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(7, checked);
    });

    // cbDTCStatusMaskBit4_0x17_0x19
    connect(ui->cbDTCStatusMaskBit0_0x17_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(0, checked);
    });

    connect(ui->cbDTCStatusMaskBit1_0x17_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(1, checked);
    });

    connect(ui->cbDTCStatusMaskBit2_0x17_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(2, checked);
    });

    connect(ui->cbDTCStatusMaskBit3_0x17_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(3, checked);
    });

    connect(ui->cbDTCStatusMaskBit4_0x17_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(4, checked);
    });

    connect(ui->cbDTCStatusMaskBit5_0x17_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(5, checked);
    });

    connect(ui->cbDTCStatusMaskBit6_0x17_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(6, checked);
    });

    connect(ui->cbDTCStatusMaskBit7_0x17_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(7, checked);
    });

    // cbDTCStatusMaskBit4_0x42_0x19
    connect(ui->cbDTCStatusMaskBit0_0x42_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(0, checked);
    });

    connect(ui->cbDTCStatusMaskBit1_0x42_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(1, checked);
    });

    connect(ui->cbDTCStatusMaskBit2_0x42_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(2, checked);
    });

    connect(ui->cbDTCStatusMaskBit3_0x42_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(3, checked);
    });

    connect(ui->cbDTCStatusMaskBit4_0x42_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(4, checked);
    });

    connect(ui->cbDTCStatusMaskBit5_0x42_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(5, checked);
    });

    connect(ui->cbDTCStatusMaskBit6_0x42_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(6, checked);
    });

    connect(ui->cbDTCStatusMaskBit7_0x42_0x19, &QCheckBox::toggled, [&](bool checked){
        handleReadDTCInformationMaskBits(7, checked);
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCStatusMask0x17_0x19, &QComboBox::currentIndexChanged, ui->cmbDTCStatusMask0x19, &QComboBox::setCurrentIndex);
    connect<void(QComboBox::*)(int)>(ui->cmbDTCStatusMask0x42_0x19, &QComboBox::currentIndexChanged, ui->cmbDTCStatusMask0x19, &QComboBox::setCurrentIndex);
    connect<void(QComboBox::*)(int)>(ui->cmbDTCStatusMaskSeverity0x19, &QComboBox::currentIndexChanged, ui->cmbDTCStatusMask0x19, &QComboBox::setCurrentIndex);
}

void DiagnosticWindow::initReadDTCInformationDTCStatusMaskBitsConnections()
{
    initDTCStatusMaskConnections();

    //cbDTCSeverityMaskBit
    connect(ui->cbDTCSeverityMaskBit0, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(0, checked);
    });

    connect(ui->cbDTCSeverityMaskBit1, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(1, checked);
    });

    connect(ui->cbDTCSeverityMaskBit2, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(2, checked);
    });

    connect(ui->cbDTCSeverityMaskBit3, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(3, checked);
    });

    connect(ui->cbDTCSeverityMaskBit4, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(4, checked);
    });

    connect(ui->cbDTCSeverityMaskBit5, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(5, checked);
    });

    connect(ui->cbDTCSeverityMaskBit6, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(6, checked);
    });

    connect(ui->cbDTCSeverityMaskBit7, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(7, checked);
    });

    //cbDTCSeverityMaskBit 42
    connect(ui->cbDTCSeverityMaskBit0_0x42, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(0, checked);
    });

    connect(ui->cbDTCSeverityMaskBit1_0x42, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(1, checked);
    });

    connect(ui->cbDTCSeverityMaskBit2_0x42, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(2, checked);
    });

    connect(ui->cbDTCSeverityMaskBit3_0x42, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(3, checked);
    });

    connect(ui->cbDTCSeverityMaskBit4_0x42, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(4, checked);
    });

    connect(ui->cbDTCSeverityMaskBit5_0x42, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(5, checked);
    });

    connect(ui->cbDTCSeverityMaskBit6_0x42, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(6, checked);
    });

    connect(ui->cbDTCSeverityMaskBit7_0x42, &QCheckBox::toggled, [=](bool checked){
        handleDTCSeverityMaskToggled(7, checked);
    });

    //severity mask
    connect<void(QComboBox::*)(int)>(ui->cmbDTCSeverityMask0x42_0x19, &QComboBox::currentIndexChanged, ui->cmbDTCSeverityMask0x19, &QComboBox::setCurrentIndex);

    //snapShotRecord
    connect<void(QComboBox::*)(int)>(ui->cmbDTCSnapShotRecord0x19, &QComboBox::currentIndexChanged, ui->cmbDTCSnapShotRecord0x18_0x19, &QComboBox::setCurrentIndex);
    connect<void(QComboBox::*)(int)>(ui->cmbDTCSnapShotRecord0x18_0x19, &QComboBox::currentIndexChanged, ui->cmbDTCSnapShotRecord0x19, &QComboBox::setCurrentIndex);

    //Memory Selection
    connect<void(QComboBox::*)(int)>(ui->cmbMemorySelection0x17_0x19, &QComboBox::currentIndexChanged, [&](int index){
        ui->cmbMemorySelection0x18_0x19->setCurrentIndex(index);
        ui->cmbMemorySelection0x19_0x19->setCurrentIndex(index);
    });

    connect<void(QComboBox::*)(int)>(ui->cmbMemorySelection0x18_0x19, &QComboBox::currentIndexChanged, [&](int index){
        ui->cmbMemorySelection0x17_0x19->setCurrentIndex(index);
        ui->cmbMemorySelection0x19_0x19->setCurrentIndex(index);
    });

    connect<void(QComboBox::*)(int)>(ui->cmbMemorySelection0x19_0x19, &QComboBox::currentIndexChanged, [&](int index){
        ui->cmbMemorySelection0x18_0x19->setCurrentIndex(index);
        ui->cmbMemorySelection0x17_0x19->setCurrentIndex(index);
    });

    //extendedDataRecord
    connect<void(QComboBox::*)(int)>(ui->cmbDTCExtendedDataRecord0x19, &QComboBox::currentIndexChanged, [&](int index){
        ui->cmbDTCExtendedDataRecord0x19_0x19->setCurrentIndex(index);
        ui->cmbDTCExtendedDataRecord0x02_0x19->setCurrentIndex(index);
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCExtendedDataRecord0x19_0x19, &QComboBox::currentIndexChanged, [&](int index){
        ui->cmbDTCExtendedDataRecord0x19->setCurrentIndex(index);
        ui->cmbDTCExtendedDataRecord0x02_0x19->setCurrentIndex(index);
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCExtendedDataRecord0x02_0x19, &QComboBox::currentIndexChanged, [&](int index){
        ui->cmbDTCExtendedDataRecord0x19->setCurrentIndex(index);
        ui->cmbDTCExtendedDataRecord0x19_0x19->setCurrentIndex(index);
    });

    //DTC Bytes
    initReadDTCInformationDTCBytesConnections();

    //FunctionalGroupIdentifier
    connect<void(QComboBox::*)(int)>(ui->cmbFunctionalGroupIdentifier0x42_0x19, &QComboBox::currentIndexChanged, ui->cmbFunctionalGroupIdentifier0x55_0x19, &QComboBox::setCurrentIndex);
    connect<void(QComboBox::*)(int)>(ui->cmbFunctionalGroupIdentifier0x55_0x19, &QComboBox::currentIndexChanged, ui->cmbFunctionalGroupIdentifier0x42_0x19, &QComboBox::setCurrentIndex);
}

void DiagnosticWindow::initLaunchServiceConnections()
{
    //service name signals and slot on every widget
    connect(ui->pbLaunchGroupServices, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x10, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x11, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x27, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x28, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x3E, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x83, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x84, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x85, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x86, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x87, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);

    connect(ui->pbLaunchService0x22, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x23, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x24, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x2A, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x2C, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x2E, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x3D, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);

    connect(ui->pbLaunchService0x14, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x19, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);

    connect(ui->pbLaunchService0x2F, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);

    connect(ui->pbLaunchService0x31, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);

    connect(ui->pbLaunchService0x34, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x35, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x36, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0x37, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);

    connect(ui->pbLaunchService0xFB, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0xFC, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0xFD, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
    connect(ui->pbLaunchService0xFE, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);

    connect(ui->pbLaunchService0xFF, &QPushButton::clicked, this, &DiagnosticWindow::handleLaunchService);
}

void DiagnosticWindow::initResponseIdConnections()
{
    connect(ui->leResponseId0x10, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x11, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x27, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x28, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x3E, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x83, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x84, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x85, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x86, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x87, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);

    connect(ui->leResponseId0x22, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x23, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x24, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x2A, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x2C, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x2E, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x3D, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);

    connect(ui->leResponseId0x14, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x19, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);

    connect(ui->leResponseId0x2F, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);

    connect(ui->leResponseId0x31, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);

    connect(ui->leResponseId0x34, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x35, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x36, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
    connect(ui->leResponseId0x37, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);

    connect(ui->leResponseId0xFF, &QLineEdit::editingFinished, this, &DiagnosticWindow::handleResponseIdEditingFinished);
}

void DiagnosticWindow::initReadDTCInformationDTCBytesConnections()
{
    //severity -> snapShotRecord -> extDataRecord
    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesHigh0x04_0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesHigh0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHigh0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHighExtDataRecord0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHighSeverity0x19->setCurrentIndex(index);
           handleDTCBytesChanged();
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesMedium0x04_0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesMedium0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMedium0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMediumExtDataRecord0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMediumSeverity0x19->setCurrentIndex(index);
           handleDTCBytesChanged();
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesLow0x04_0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesLow0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLow0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLowExtDataRecord0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLowSeverity0x19->setCurrentIndex(index);
           handleDTCBytesChanged();
    });

    //
    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesHigh0x18_0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesHigh0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHigh0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHighExtDataRecord0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHighSeverity0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesMedium0x18_0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesMedium0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMedium0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMediumExtDataRecord0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMediumSeverity0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesLow0x18_0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesLow0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLow0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLowExtDataRecord0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLowSeverity0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });

    //another

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesHigh0x19_0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesHigh0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHigh0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHighExtDataRecord0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHighSeverity0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesMedium0x19_0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesMedium0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMedium0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMediumExtDataRecord0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMediumSeverity0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesLow0x19_0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesLow0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLow0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLowExtDataRecord0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLowSeverity0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });

    //another

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesHighExtDataRecord0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesHigh0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHigh0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHigh0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHighSeverity0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesMediumExtDataRecord0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesMedium0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMedium0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMedium0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMediumSeverity0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesLowExtDataRecord0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesLow0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLow0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLow0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLowSeverity0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });


    //another

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesHighSeverity0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesHigh0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHigh0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHigh0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesHighExtDataRecord0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesMediumSeverity0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesMedium0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMedium0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMedium0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesMediumExtDataRecord0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });

    connect<void(QComboBox::*)(int)>(ui->cmbDTCBytesLowSeverity0x19, &QComboBox::currentIndexChanged, [&](int index){
           ui->cmbDTCBytesLow0x04_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLow0x18_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLow0x19_0x19->setCurrentIndex(index);
           ui->cmbDTCBytesLowExtDataRecord0x19->setCurrentIndex(index);
           //handleDTCBytesChanged();
    });
}

void DiagnosticWindow::initComboxSubFunctions()
{
    for (int i = 0; i <= 0xFF; i++) {
        QString base = QString("$%1:").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        ui->cmbDTCStatusMask0x19->addItem(base);
        ui->cmbDTCStatusMaskSeverity0x19->addItem(base);
        ui->cmbDTCStatusMask0x17_0x19->addItem(base);
        ui->cmbDTCStatusMask0x42_0x19->addItem(base);

        ui->cmbMemorySelection0x17_0x19->addItem(base);
        ui->cmbMemorySelection0x18_0x19->addItem(base);

        ui->cmbDTCBytesHighExtDataRecord0x19->addItem(base);
        ui->cmbDTCBytesMediumExtDataRecord0x19->addItem(base);
        ui->cmbDTCBytesLowExtDataRecord0x19->addItem(base);

        ui->cmbDTCBytesHigh0x04_0x19->addItem(base);
        ui->cmbDTCBytesMedium0x04_0x19->addItem(base);
        ui->cmbDTCBytesLow0x04_0x19->addItem(base);

        ui->cmbDTCBytesHighSeverity0x19->addItem(base);
        ui->cmbDTCBytesMediumSeverity0x19->addItem(base);
        ui->cmbDTCBytesLowSeverity0x19->addItem(base);

        ui->cmbDTCBytesHigh0x18_0x19->addItem(base);
        ui->cmbDTCBytesMedium0x18_0x19->addItem(base);
        ui->cmbDTCBytesLow0x18_0x19->addItem(base);

        ui->cmbDTCBytesHigh0x19_0x19->addItem(base);
        ui->cmbDTCBytesMedium0x19_0x19->addItem(base);
        ui->cmbDTCBytesLow0x19_0x19->addItem(base);

        ui->cmbMemorySelection0x19_0x19->addItem(base);

        ui->cmbDTCStoredDataRecordNumber0x19->addItem(base);

        ui->cmbDTCExtendedDataRecord0x19->addItem(base);
        ui->cmbDTCExtendedDataRecord0x19_0x19->addItem(base);
        ui->cmbDTCExtendedDataRecord0x02_0x19->addItem(base);

        ui->cmbDTCSnapShotRecord0x19->addItem(base);
        ui->cmbDTCSnapShotRecord0x18_0x19->addItem(base);

        ui->cmbFunctionalGroupIdentifier0x42_0x19->addItem(base);
        ui->cmbFunctionalGroupIdentifier0x55_0x19->addItem(base);

        ui->cmbDidNumberLower0x2C->addItem(QString("%1").arg(i, 2, 16, QLatin1Char('0')).toUpper());
        ui->cmbDTCSeverityMask0x42_0x19->addItem(QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper());
        ui->cmbDTCSeverityMask0x19->addItem(QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper());

        if (i >= 0x01 && i <= 0x7F) {
            QString str = "";
            QString base = QString("$%1: ").arg(i, 2, 16, QLatin1Char('0')).toUpper();
            QString sendKey = "sendKey";
            QString requestSeed = "requestSeed";
            QString ISOSAEReserved = "ISOSAEReserved";

            ui->cmbSubFunction0x3E->addItem(base);
            if (i <= 0x42) {
                if (i % 2 == 0) {
                    str = base + sendKey;
                } else {
                    str = base + requestSeed;
                }
            } else if (i > 0x42 && i <= 0x5E) {
                if (i % 2 == 0) {
                    str = base + ISOSAEReserved + " " + sendKey;
                } else {
                    str = base + ISOSAEReserved + " " + requestSeed;
                }

            } else {
                str = base;
            }
            ui->cmbAccessType0x27->addItem(str);

            // Security Access Function Block start
            if (0 == (i % 2)) {
                ui->cmbAccessTypeSendKey0xFC->addItem(str);
            } else {
                if (i != 0x7F) {
                    ui->cmbAccessTypeReqSeed0xFC->addItem(str);
                }
            }
            // Security Access Function Block end

            if (i == 0x03) {
                ui->cmbDTCSettingType0x85->addItem(base);
            }

            if (i > 0x03) {
                ui->cmbDTCSettingType0x85->addItem(base);
                ui->cmbIoControlParameter0x2F->addItem(base);
                ui->cmbRoutineControlType0x31->addItem(base);
                if (i >= 0x06) {
                    ui->cmbDiagSession0x10->addItem(base);
                    ui->cmbResetType0x11->addItem(base);
                    ui->cmbControlType0x28->addItem(base);
                }
            }

            if (i > 0x19) {
                if (i == 0x42) {
                    ui->cmbSubFunction0x19->addItem(base + " reportWWHOBDDTCByMaskRecord");
                } else if (i == 0x55) {
                    ui->cmbSubFunction0x19->addItem(base + " reportWWHOBDDTCWithPermanentStatus");
                } else {
                    ui->cmbSubFunction0x19->addItem(base);
                }
            }
        }

        // function block download
        QString base1 = "0x"+ QString("%1:").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        ui->cmbDataFormatIdentifier0xFD->addItem(base1);
        ui->cmbAddressAndLengthFormatIdentifier0xFD->addItem(base1);

    }
    ui->cmbAccessType0x27->setCurrentIndex(1);
}

void DiagnosticWindow::initPhyscialRequestAndFunctionalRequestRadioBox()
{
    connect(ui->rbPhysicalRequest0x10, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x11, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x27, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x28, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x3E, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x83, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x84, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x85, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x86, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x87, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);

    connect(ui->rbPhysicalRequest0x22, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x23, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x24, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x2A, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x2C, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x2E, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x3D, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x14, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x19, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x2F, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);

    connect(ui->rbPhysicalRequest0x31, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x34, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x35, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x36, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
    connect(ui->rbPhysicalRequest0x37, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);

    connect(ui->rbPhysicalRequest0xFF, &QRadioButton::toggled, this, &DiagnosticWindow::handleRequestTypeChanged);
}
