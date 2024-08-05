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

//    PanelWidgetBase::setModuleName(tr("Picture"));
//    PanelWidgetBase::setText(tr("Picture")+QString::number(sm_widgetCount));

    auto name=tr("Picture")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::Picture,signalType::noSiganl,component::nothing);

    ui->label->setScaledContents(true);//保证比例
    ui->label->setCursor(Qt::ArrowCursor);
    QTimer::singleShot(50,[&](){raise();});
     QTimer::singleShot(100,[&](){lower();});
    //ui->groupBox->setTitle(getText());
}

void Picture::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void Picture::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
}

void Picture::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_path=attri->getAttriValue("Path").toString();

    QPixmap pixmap(m_path);
    ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));

    m_picturename=attri->getAttriValue("picturename").toString();
}

void Picture::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("Path",m_path);
    attri->setAttribute("picturename",m_picturename);
}
Picture::~Picture()
{
    delete ui;
}

void Picture::addPropToEditor(PanelPropertyEditorDialog *editor)
{
  PanelWidgetBase::addPropToEditor(editor);
  if(m_path!="")
  {
      QPixmap pixmap(m_path);
      ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));
  }
  editor->insertSplitLine(tr("Module Setting"));
  editor->editStr("Image",tr("Image"),m_picturename);
//  editor->editStr(tr("Transparency"),"degree");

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

void Picture::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal)
//    if(!m_sig.m_sigName.isEmpty())
    //        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}

void Picture::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

//void Picture::mouseReleaseEvent(QMouseEvent *event)
//{
//   // lower();//picture在底层
//    return PanelWidgetBase::mouseReleaseEvent(event);
//}

