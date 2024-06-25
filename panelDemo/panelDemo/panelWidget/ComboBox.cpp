#include"ComboBox.h"
#include"ui_ComboBox.h"
#include"lasaLog.h"
#include<QMouseEvent>
#include<QMenu>
#include<QComboBox>
int ComboBox::cm_widgetCount=-1;
//QString currentindex;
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
    ui->comboBox->addItem("五档");
//    connect(ui->comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&ComboBox::onComboBoxIndexChanged);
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

void ComboBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->addEnum(tr("grayLine"),(int)LineType::Gear);
    QStringList gearValues = {
            "Value1", // 一档的值
            "Value2", // 二档的值
            "Value3", // 三档的值
            "Value4", // 四档的值
            "Value5"  // 五档的值
        };
        QStringList gearNames = {
            tr("一档"),
            tr("二档"),
            tr("三档"),
            tr("四档"),
            tr("五档")
        };
        for (int i = 0; i < gearNames.size(); ++i) {
            editor->addStr(gearNames.at(i), gearValues.at(i));
        }
}

//void ComboBox::onComboBoxIndexChanged()
//{
//   currentindex=ui->comboBox->currentText();
//   if(currentindex=="一档")
//       index="0x01";
//   else if(currentindex=="二档")
//       index="0x02";
//   else if(currentindex=="三档")
//       index="0x03";
//   else if(currentindex=="四档")
//       index="0x04";
//   PanelPropertyEditorDialog editor(this);
//   addPropToEditor(&editor);
////mp_editor->addStr(tr("Gear"),index);

//}

void ComboBox::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&]()
        {
            PanelPropertyEditorDialog editor(this);
            addPropToEditor(&editor);
            editor.move(QCursor::pos());
            editor.resize(300,600);
            editor.exec();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }

    PanelWidgetBase::mousePressEvent(event);
}


