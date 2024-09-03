#include "Picture.h"
#include "ui_Picture.h"
#include <QMouseEvent>
#include <QMenu>
#include<QPixmap>
#include<QDebug>
#include"lasaLog.h"
#include <QGraphicsOpacityEffect>
int Picture::sm_widgetCount=-1;
Picture::Picture(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::Picture)
{
    ui->setupUi(this);
    ++sm_widgetCount;

    auto name=tr("Picture")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::Picture,signalType::noSiganl,component::nothing);

    ui->label->setScaledContents(true);//保证比例
    ui->label->setCursor(Qt::ArrowCursor);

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
    //    PanelWidgetBase::loadCfg(attri);
    //    m_path=attri->getAttriValue("Path").toString();
    //    QPixmap pixmap(m_path);

    //    auto path = AppSingleton<ProjectObject>::instance().getProjectPath();

    //    ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));

    //    m_picturename=attri->getAttriValue("picturename").toString();

    PanelWidgetBase::loadCfg(attri);

    m_path = attri->getAttriValue("Path").toString();
    m_picturename = attri->getAttriValue("picturename").toString();
    QPixmap pixmap;

    if (!QFile::exists(m_path)) {
        // 如果图片不存在，尝试在项目路径的 images 文件夹下查找
        // 获取项目路径并去除 .xml 文件名
        QString projectPath = AppSingleton<ProjectObject>::instance().getProjectPath();
        QFileInfo projectFileInfo(projectPath);

        // 去除文件名，保留目录路径
        QString projectDir = projectFileInfo.absolutePath();
        QString imagesPath = projectDir + "/images/" + QFileInfo(m_path).fileName();

        if (QFile::exists(imagesPath)) {
            pixmap.load(imagesPath);
            m_path = imagesPath;  // 更新 m_path 为找到的图片路径
            sabug<<"新路径m_path"<<m_path;
            pictmap[m_picturename]=m_path;
        } else {
            qWarning() << "Image file not found:" << m_path << "and in images folder:" << imagesPath;
        }
    } else {
        pixmap.load(m_path);
    }

    if (!pixmap.isNull()) {
//        ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));
        pictureshow(m_path);
    } else {
        qWarning() << "Failed to load image from both original and images folder paths.";

    }


}

void Picture::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
//    attri->setAttribute("Path",m_path);
    attri->setAttribute("Path",pictmap[m_picturename]);
    attri->setAttribute("picturename",m_picturename);

    AppSingleton<ProjectObject>::instance().addPanelPicturePath(m_path);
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
     pictmap[m_picturename]=m_path;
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
}

void Picture::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}


