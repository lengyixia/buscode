#include "AnalogGauge.h"
#include "ui_AnalogGauge.h"
AnalogGauge::AnalogGauge(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::AnalogGauge)
{
    ui->setupUi(this);
    ui->widget->setValue(50);
    ui->widget->setRange(20,60);
}

AnalogGauge::~AnalogGauge()
{
    delete ui;
}

void AnalogGauge::mousePressEvent(QMouseEvent *event)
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
