#include "Picture.h"
#include "ui_Picture.h"
#include <QMouseEvent>
#include <QMenu>
#include<QPixmap>
#include<QDebug>
#include"lasaLog.h"
#include <QPixmap>
#include <QDebug>
#include <QGraphicsOpacityEffect>
#include "projectsavehelper.h"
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
    m_enterBorderWidth=1;
    m_leaveBorderWidth=1;

}

void Picture::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void Picture::setTextColor(const QColor &color)
{
    /// @date: 2025.02.10 change by mahg
    /// @brief:见trackbar
    // PanelWidgetBase::setTextColor(color);
    // auto palette=ui->label->palette();
    // palette.setColor(QPalette::WindowText,color);
    // ui->label->setPalette(palette);
    //改为
    PanelWidgetBase::setTextColor(color);
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
}

void Picture::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

void Picture::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_path = attri->getAttriValue("Path").toString();
    QString projectPath=ProjectManager::instance()->getLoadPath();
    QFileInfo info(projectPath);
    QDir loadDir=info.absoluteDir();
    QString filepath=loadDir.absoluteFilePath(m_path);
    m_picturename = attri->getAttriValue("picturename").toString();
    QPixmap pixmap;

    if (!QFile::exists(filepath)) {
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
            pictmap[m_picturename]=m_path;
        } else {
            qWarning() << "Image file not found:" << m_path << "and in images folder:" << imagesPath;
        }
    } else {
        pixmap.load(filepath);
    }

    if (!pixmap.isNull()) {
//        ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));
        pictureshow(filepath);
    } else {
        qWarning() << "Failed to load image from both original and images folder paths.";

    }


}

void Picture::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
//    attri->setAttribute("Path",m_path);
    QString path=ProjectSaveHelper::getCurSavePath();
    attri->setAttribute("mychosepath",path);
    sabug<<"pictmap[m_picturename]:"<<pictmap[m_picturename];
    QFileInfo info(path);
    QDir dir=info.absoluteDir();
    QString relateive=dir.relativeFilePath(pictmap[m_picturename]);
    attri->setAttribute("Path",relateive);
    attri->setAttribute("picturename",m_picturename);

    AppSingleton<ProjectObject>::instance().addPanelPicturePath(pictmap[m_picturename]);
}

void Picture::copyControl(PanelWidgetBase *control)
{
    this->setText(dynamic_cast<Picture*>(control)->getText());
    this->setTextColor(dynamic_cast<Picture*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<Picture*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<Picture*>(control)->getBackgroundColor());
    this->setPath(dynamic_cast<Picture*>(control)->getPath());
    if(m_path!="")
    {
        QPixmap pixmap(m_path);
        ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));
    }
    PanelWidgetBase::copyControl(control);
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


void Picture::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal)
}

void Picture::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}


