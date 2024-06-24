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
        if(mp_editor==nullptr)
        {
            mp_editor=new PanelPropertyEditorDialog(this);
            addPropToEditor();
            mp_editor->setAttribute(Qt::WA_DeleteOnClose);
        }
        QMenu menu;
        menu.addAction(tr("Configure"),[&](){
            mp_editor->move(QCursor::pos());
            mp_editor->resize(300,400);
            mp_editor->exec();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
        event->accept();
        return;
    }
    else
    {
        PanelWidgetBase::mousePressEvent(event);
    }
}
