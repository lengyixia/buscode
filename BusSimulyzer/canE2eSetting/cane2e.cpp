#include "cane2e.h"
#include "ui_cane2e.h"
#include "projectobject.h"

#include "SDev_Common.h"
#include "SDev_DeviceSetting.h"
#include "periodicmsgreceiver.h"

//sdk测试会经常用这个类做测试（jyq）
CanE2e::CanE2e(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CanE2e)
{
    ui->setupUi(this);
    this->setWindowTitle(tr("E2E Settings"));
    ui->radioButton->setChecked(true);
    setWindowFlags(windowFlags() | Qt::Drawer);

}

CanE2e::~CanE2e()
{
    delete ui;
}

void CanE2e::updateLineEditValue(QLineEdit *lineEdit, quint16 value)
{
    QString hexValue = QString("0x%1").arg(value, 4, 16, QChar('0'));
    lineEdit->setText(hexValue);
}

void CanE2e::on_buttonBox_accepted()
{
    QString polyStr = ui->polyLineEdit->text();
    QString initStr = ui->initLineEdit->text();
    QString xoroutStr = ui->xoroutLineEdit->text();

    quint16 poly = 0x1021;
    quint16 init = 0xFFFF;
    quint16 xorout = 0x0000;

    QRegularExpression re("^(0x)?[0-9A-Fa-f]{1,4}$");
    if(re.match(polyStr).hasMatch()) poly = polyStr.toUShort(nullptr,16);
    if(re.match(initStr).hasMatch()) init = initStr.toUShort(nullptr,16);
    if(re.match(xoroutStr).hasMatch()) xorout = xoroutStr.toUShort(nullptr,16);

    updateLineEditValue(ui->polyLineEdit, poly);
    updateLineEditValue(ui->initLineEdit, init);
    updateLineEditValue(ui->xoroutLineEdit, xorout);

    AppSingleton<ProjectObject>::instance().e2ePram.poly = poly;
    AppSingleton<ProjectObject>::instance().e2ePram.init = init;
    AppSingleton<ProjectObject>::instance().e2ePram.xorout = xorout;
    AppSingleton<ProjectObject>::instance().e2ePram.Endian = ui->radioButton->isChecked()? 1:2;
}


