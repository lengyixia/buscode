#include "Picture.h"
#include "ui_Picture.h"
#include <QMouseEvent>
#include <QMenu>
#include<QPixmap>
#include<QDebug>
#include <QGraphicsOpacityEffect>
int Picture::sm_widgetCount=-1;
Picture::Picture(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::Picture)
{
    ui->setupUi(this);
    ui->label->setScaledContents(true);//保证比例
    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("Picture"));
    PanelWidgetBase::setText(tr("Picture")+QString::number(sm_widgetCount));
    ui->groupBox->setTitle(getText());
}

void Picture::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

Picture::~Picture()
{
    delete ui;
//    delete ui->label->graphicsEffect();
}

void Picture::addPropToEditor(PanelPropertyEditorDialog *editor)
{
  PanelWidgetBase::addPropToEditor(editor);
  editor->insertSplitLine(tr("Appearance"));
  editor->editStr(tr("Image"),"path");
//  editor->editStr(tr("Transparency"),"degree");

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

void Picture::pictureshow(const QString &path)
{
    QPixmap pixmap(path);
    ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));
//    effect = new QGraphicsOpacityEffect(ui->label);
//    ui->label->setGraphicsEffect(effect);
}

//void Picture::transparencyshow(const double degree)
//{
//        qDebug()<<"程度"<<degree;
//        // 创建一个QGraphicsOpacityEffect实例并设置到label上
//         qDebug()<<"effect"<<effect;
//        // 直接设置effect的透明度
//        effect->setOpacity(degree);
//        ui->label->setGraphicsEffect(effect);


//}


