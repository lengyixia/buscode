#include "Picture.h"
#include "ui_Picture.h"
#include <QMouseEvent>
#include <QMenu>
Picture::Picture(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::Picture)
{
    ui->setupUi(this);

}

void Picture::setText(const QString &text)
{

}

Picture::~Picture()
{
    delete ui;
}

void Picture::addPropToEditor(PanelPropertyEditorDialog *editor)
{
  PanelWidgetBase::addPropToEditor(editor);
  editor->editStr(tr("Image"),"path");

}
void Picture::mousePressEvent(QMouseEvent *event)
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


