#include"ComboBox.h"
#include"ui_ComboBox.h"
#include"lasaLog.h"
#include<QMouseEvent>
#include<QMenu>
ComboBox::ComboBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::ComboBox)
{
    ui->setupUi(this);
}

ComboBox::~ComboBox()
{
    sabug<<"~ComboBox()";
    delete ui;
}

void ComboBox::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::RightButton)
    {
        mp_editor=new PanelPropertyEditorDialog(this);
        addPropToEditor();
    }

    PanelWidgetBase::mousePressEvent(event);
}
