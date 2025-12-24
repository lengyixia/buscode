#include "CellEditorDialog.h"
#include "ui_CellEditorDialog.h"

CellEditorDialog::CellEditorDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CellEditorDialog)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags()&(~Qt::WindowContextHelpButtonHint));
}

CellEditorDialog::~CellEditorDialog()
{
    delete ui;
}

void CellEditorDialog::clearContent()
{
    ui->textEdit_cellEditor->clear();
}

void CellEditorDialog::setContent(const QString &cellContent)
{
    ui->textEdit_cellEditor->clear();
    ui->textEdit_cellEditor->setText(cellContent);
}

QString CellEditorDialog::getContent() const
{
    return ui->textEdit_cellEditor->toPlainText();
}
