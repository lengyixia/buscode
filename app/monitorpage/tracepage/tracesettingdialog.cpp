#include "tracesettingdialog.h"
#include "ui_tracesettingdialog.h"

TraceSettingDialog::TraceSettingDialog(int &fileNumbers,int &fileSize,int &lineNumber,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TraceSettingDialog),
    m_fileNumbers(fileNumbers),
    m_fileSize(fileSize),
    m_lineNumber(lineNumber)
{
    ui->setupUi(this);
    setWindowFlags((windowFlags() | Qt::Drawer) & ~Qt::WindowContextHelpButtonHint);

    ui->fileNumSpinBox->setValue(m_fileNumbers);
    ui->fileSizeSpinBox->setValue(m_fileSize);
    ui->lineNumSpinBox->setValue(m_lineNumber);
}

TraceSettingDialog::~TraceSettingDialog()
{
    delete ui;
}

void TraceSettingDialog::on_buttonBox_accepted()
{
    m_fileNumbers = ui->fileNumSpinBox->value();
    m_fileSize = ui->fileSizeSpinBox->value();
    m_lineNumber = ui->lineNumSpinBox->value();
    accept();
}

void TraceSettingDialog::on_buttonBox_rejected()
{
    reject();
}
