#include "imageitem.h"
#include "ui_imageitem.h"

ImageItem::ImageItem(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::ImageItem)
{
    ui->setupUi(this);
}

void ImageItem::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

ImageItem::~ImageItem()
{
    delete ui;
}



void ImageItem::imageshow(const QString &path)
{

}

void ImageItem::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Appearance"));
    editor->editStr(tr("Image"),"path");
}



void ImageItem::mousePressEvent(QMouseEvent *event)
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
