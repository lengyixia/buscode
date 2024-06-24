#include"ComboBox.h"
#include"ui_ComboBox.h"
#include"lasaLog.h"
#include<QMouseEvent>
#include<QMenu>
#include<QComboBox>
int ComboBox::cm_widgetCount=-1;
QString currentindex;
ComboBox::ComboBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::ComboBox)
{
    ui->setupUi(this);
    ++cm_widgetCount;
    PanelWidgetBase::setModuleName(tr("ComboBox")+QString::number(cm_widgetCount));
    PanelWidgetBase::setText(tr("档位"));
    ui->label_top->setText(getText());
    ui->comboBox->addItem("一档");
    ui->comboBox->addItem("二档");
    ui->comboBox->addItem("三档");
    ui->comboBox->addItem("四档");
    connect(ui->comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&ComboBox::onComboBoxIndexChanged);
}

void ComboBox::setText(const QString &text)
{
    ui->label_top->setText(text);
    PanelWidgetBase::setText(text);
}

ComboBox::~ComboBox()
{
    sabug<<"~ComboBox()";
    delete ui;
}

void ComboBox::addPropToEditor()
{
    PanelWidgetBase::addPropToEditor();
    mp_editor->addStr(tr("Gear"),index);
}

void ComboBox::onComboBoxIndexChanged()
{
   currentindex=ui->comboBox->currentText();
   if(currentindex=="一档")
       index="0x01";
   else if(currentindex=="二档")
       index="0x02";
   else if(currentindex=="三档")
       index="0x03";
   else if(currentindex=="四档")
       index="0x04";
mp_editor->addStr(tr("Gear"),index);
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


