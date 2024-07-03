#include "radiobutton.h"
#include "ui_radiobutton.h"
int RadioButton::sm_widgetCount=-1;
RadioButton::RadioButton(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::RadioButton)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("RaioButton"));
    PanelWidgetBase::setText(tr("RadioButton")+QString::number(sm_widgetCount));
    ui->groupBox->setTitle(getText());
}

void RadioButton::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

RadioButton::~RadioButton()
{
    delete ui;
}

void RadioButton::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);


}


void RadioButton::mousePressEvent(QMouseEvent *event)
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

