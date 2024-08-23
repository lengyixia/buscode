#include "CValueEditor.h"
#include "ui_CValueEditor.h"

CValueEditor::CValueEditor(QWidget *parent) :
    McViewBase(parent),
    ui(new Ui::CValueEditor)
{
    ui->setupUi(this);
}

CValueEditor::~CValueEditor()
{
    delete ui;
}
