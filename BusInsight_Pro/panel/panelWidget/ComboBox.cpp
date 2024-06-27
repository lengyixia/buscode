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
    PanelWidgetBase::setModuleName(tr("ComboBox"));
    PanelWidgetBase::setText(tr("Gear")+QString::number(cm_widgetCount));
    ui->groupBox->setTitle(getText());
    ui->comboBox->addItem("First gear");
    ui->comboBox->addItem("Second gear");
    ui->comboBox->addItem("Third gear");
    ui->comboBox->addItem("Fourth gear");
    ui->comboBox->addItem("Fifth gear");
//    connect(ui->comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&ComboBox::onComboBoxIndexChanged);
}

void ComboBox::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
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
    editor->insertSplitLine(tr("Gear"));
    QStringList gearValues = {
            "Value1", // 一档的值
            "Value2", // 二档的值
            "Value3", // 三档的值
            "Value4", // 四档的值
            "Value5"  // 五档的值
        };
        QStringList gearNames = {
            tr("First gear"),
            tr("Second gear"),
            tr("Third gear"),
            tr("Fourth gear"),
            tr("Fifth gear")
        };
        for (int i = 0; i < gearNames.size(); ++i) {
            editor->editStr(gearNames.at(i), gearValues.at(i));
        }
}


void ComboBox::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&]()
        {
            auto editor=new PanelPropertyEditorDialog(this);
            connect(editor, &PanelPropertyEditorDialog::openPanelSiganelSelect,
                    static_cast<PanelWidgetBase*>(this), &PanelWidgetBase::openPanelSiganelSelect);
            addPropToEditor(editor);
            editor->move(QCursor::pos());
            editor->resize(300,600);
            editor->show();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }

    PanelWidgetBase::mousePressEvent(event);
}


