#include "widget.h"
#include "ui_widget.h"

#include "SomeIpDefine.h"
#include "dysomeip.h"
#include "arxmldefine.h"
#include <QDebug>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    HANDLE arxmlHandle;
    creatArxmlParser(&arxmlHandle, "d:\\devTool\\ArxmlFile\\UXCA-QNX-always\\UXCA-QNX-always\\1.arxml");
    while(1)
    {
        static QByteArray rawData = "\x00\x00\x00\x3c\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00";
        static FieldValue fieldValue;
        fieldValue.value = rawData.data();
        fieldValue.len = rawData.size();
        ElementValue eleValue;
        setServiceValueVectorSize(arxmlHandle, "CarConfigurationManagerService.CarConfigurationChangeEvent", 20);
        int ret1 = getElementValueFromRaw(arxmlHandle, "CarConfigurationManagerService.CarConfigurationChangeEvent[2].ParameterValue", &fieldValue, &eleValue);
        qDebug() << "getElementValueFromRaw" << ret1;
        eleValue.setValue(10);
        qDebug() << "getElementValueFromRaw" << ret1;
        setElementValueToRaw(arxmlHandle, "CarConfigurationManagerService.CarConfigurationChangeEvent[2].ParameterValue", fieldValue.value, fieldValue.len, eleValue);
        qDebug() << fieldValue.len;
    }
}

Widget::~Widget()
{
    delete ui;
}

