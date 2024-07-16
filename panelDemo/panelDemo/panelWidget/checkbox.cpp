#include "checkbox.h"
#include "ui_checkbox.h"
#include<QMouseEvent>
#include<QMenu>
int CheckBox::sm_widgetCount=-1;
CheckBox::CheckBox(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::CheckBox)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("LCDDateTime"));
    PanelWidgetBase::setText(tr("CheckBox")+QString::number(sm_widgetCount));
    ui->groupBox->setTitle(getText());
}

void CheckBox::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}



CheckBox::~CheckBox()
{
    delete ui;
}

void CheckBox::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Appearance"));
    editor->editStr(tr("Textname"),m_textname);
    editor->insertSplitLine(tr("General"));
    editor->editStr(tr("Display Only"),"1");
    editor->insertSplitLine(tr("Settings"));
    editor->editInt(tr("Checked Value"),m_checkedValue,1);
    editor->editInt(tr("UnChecked Value"),m_uncheckedValue,1);
    editor->insertSplitLine(tr("Symbol"));
    editor->editStr(tr("symbol"),"1");
}

void CheckBox::DisPlay(const int &displayValue)
{
    ui->checkBox->setEnabled(displayValue);
}

void CheckBox::Textnameshow(const QString &textname)
{
    ui->checkBox->setText(textname);
}


void CheckBox::mousePressEvent(QMouseEvent *event)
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
