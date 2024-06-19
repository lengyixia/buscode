#include "PanelPropertyEditorDialog.h"
#include "ui_PanelPropertyEditorDialog.h"

//extern enum class PanelProperty{
//    Text=0,
//    Width,
//    Height
//};
PanelPropertyEditorDialog::PanelPropertyEditorDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PanelPropertyEditorDialog)
{
    ui->setupUi(this);
}

PanelPropertyEditorDialog::~PanelPropertyEditorDialog()
{
    delete ui;
}

void PanelPropertyEditorDialog::setData(const QHash<QString, QVariant> &properties)
{

}
