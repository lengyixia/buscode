#include "clock.h"
#include "ui_clock.h"
#include<QMouseEvent>
#include<QMenu>
int Clock::sm_widgetCount=-1;
Clock::Clock(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::Clock)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("LCDDateTime"));
    PanelWidgetBase::setText(tr("time")+QString::number(sm_widgetCount));
    ui->groupBox->setTitle(getText());
}

void Clock::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

Clock::~Clock()
{
    delete ui;
}

void Clock::addPropToEditor(PanelPropertyEditorDialog *editor)
{
   PanelWidgetBase::addPropToEditor(editor);
   editor->insertSplitLine(tr("Mode"));
   editor->editStr(tr("Time"),"display");

}

void Clock::timeshow(const QString &time)
{

    ui->lcdNumber->display(time);

}

void Clock::mousePressEvent(QMouseEvent *event)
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

