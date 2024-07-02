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
    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("Picture"));
    PanelWidgetBase::setText(tr("Picture")+QString::number(sm_widgetCount));
    ui->label->setScaledContents(true);//保证比例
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
}

void Picture::addPropToEditor(PanelPropertyEditorDialog *editor)
{
  PanelWidgetBase::addPropToEditor(editor);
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

void Picture::pictureshow(const QString &path)
{
    QPixmap pixmap(path);
    ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));
}

//void Picture::transparencyshow(const double degree)
//{
//    qDebug()<<"程度"<<degree;
//    // 创建一个QGraphicsOpacityEffect实例
//    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(ui->label);

//    // 设置label的图形效果为opacityEffect
//    ui->label->setGraphicsEffect(effect);
//    //如果已经设置了QGraphicsOpacityEffect，则直接更新其opacity
//    if (QGraphicsEffect *effect = ui->label->graphicsEffect())
//    {
//        QGraphicsOpacityEffect *opacityEffect = dynamic_cast<QGraphicsOpacityEffect*>(effect);
//        if (opacityEffect)
//        {
//            opacityEffect->setOpacity(degree);
//        }
//    }
//    else {
//                // 否则，创建一个新的QGraphicsOpacityEffect并设置给QLabel
//                QGraphicsOpacityEffect *opacityEffect = new QGraphicsOpacityEffect(ui->label);
//                ui->label->setGraphicsEffect(opacityEffect);
//                opacityEffect->setOpacity(degree);
//            }

////    // 设置透明度，范围从0.0（完全透明）到1.0（完全不透明）

////    effect->setOpacity(degree);
//}


