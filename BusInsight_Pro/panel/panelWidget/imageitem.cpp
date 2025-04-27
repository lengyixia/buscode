#include "imageitem.h"
#include "ui_imageitem.h"
#include "projectmanager.h"
#include "projectobject.h"
#include "projectsavehelper.h"
#include <QFileInfo>
#include<QDir>
#include<QPixmap>

int ImageItem::sm_widgetCount=-1;
ImageItem::ImageItem(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::ImageItem)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("ImageItem")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::ImageItem,signalType::signalDiscrete,component::Display);

    ui->label->setScaledContents(true);//保证比例
    ui->label->setCursor(Qt::ArrowCursor);
}

void ImageItem::setText(const QString &text)
{
    PanelWidgetBase::setText(text);
    ui->label->setText(text);
}

void ImageItem::setTextColor(const QColor &color)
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

void ImageItem::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

ImageItem::~ImageItem()
{
    delete ui;
}

void ImageItem::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    m_number=attri->getAttriValue("number").toInt();
    auto children=attri->getChildren();
    if(children.isEmpty())
    {
        return;
    }
    QString projectPath=ProjectManager::instance()->getLoadPath();
    QFileInfo info(projectPath);
    QDir loadDir=info.absoluteDir();
    QPixmap pixmap;
    foreach(auto child,children)
    {

        QString name=child.second->getName();
        QString path=child.second->getAttriValue("path").toString();
        QString filepath=loadDir.absoluteFilePath(path);
        if (!QFile::exists(filepath))
        {
            // 如果图片不存在，尝试在项目路径的 images 文件夹下查找
            // 获取项目路径并去除 .xml 文件名
            QString projectPath = AppSingleton<ProjectObject>::instance().getProjectPath();
            QFileInfo projectFileInfo(projectPath);

            // 去除文件名，保留目录路径
            QString projectDir = projectFileInfo.absolutePath();
            QString imagesPath = projectDir + "/images/" + QFileInfo(filepath).fileName();

            if (QFile::exists(imagesPath)) {
                pixmap.load(imagesPath);
                filepath = imagesPath;  // 更新 path 为找到的图片路径
            } else {
                qWarning() << "Image file not found:" << path << "and in images folder:" << imagesPath;
            }
        }
        ComboMap.insert(name,filepath);
        QFileInfo fileInfo(filepath);
        QString fileName = fileInfo.fileName();
        PictureMap.insert(name,fileName);
        int startIndex = name.indexOf('[');
        int endIndex = name.indexOf(']');
        QString numberStr = name.mid(startIndex + 1, endIndex - startIndex - 1);
        int number = numberStr.toInt();
        PathMap.insert(number,filepath);
    }
    QPixmap qixmap(PathMap[m_number]);
    ui->label->setPixmap(qixmap.scaled(200, 200, Qt::KeepAspectRatio));
}

void ImageItem::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    QString path=ProjectSaveHelper::getCurSavePath();
    QFileInfo info(path);
    QDir dir=info.absoluteDir();
    for(auto iter=ComboMap.cbegin();iter!=ComboMap.constEnd();iter++)
    {
        auto child=attri->addChild(iter.key());
        QString relateive=dir.relativeFilePath(iter.value());
        child->setAttribute("path",relateive);
        AppSingleton<ProjectObject>::instance().addPanelPicturePath(iter.value());
    }
    attri->setAttribute("number",m_number);
}

void ImageItem::setMap(QString name, const QString &path)
{
    m_path=path;
    ComboMap[name]=path;
    QFileInfo fileInfo(path);
    QString fileName = fileInfo.fileName();
    m_picture=fileName;
    PictureMap[name]=m_picture;
    int startIndex = name.indexOf('[');
    int endIndex = name.indexOf(']');
    if (startIndex != -1 && endIndex != -1 && startIndex < endIndex)
    {
        // 确保方括号内的内容不为空
        QString numberStr = name.mid(startIndex + 1, endIndex - startIndex - 1);
        bool ok;
        m_number = numberStr.toInt(&ok);
        if (ok)
        {
            PathMap[m_number] = path;
            QPixmap pixmap(PathMap[m_number]);
            ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));
        }
        else
        {
            sabug << "Failed to convert number string to int:" << numberStr;
        }
    }

}

void ImageItem::copyControl(PanelWidgetBase *control)
{
    this->setText(dynamic_cast<ImageItem*>(control)->getText());
    this->setTextColor(dynamic_cast<ImageItem*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<ImageItem*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<ImageItem*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}



void ImageItem::imageshow(const int &value)
{
    auto &&path{PathMap[value]};
    if(path.isEmpty())
    {
        return;
    }
    QPixmap pixmap(path);
    ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));
}

void ImageItem::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    if(PathMap[m_number]!="")
    {
        QPixmap pixmap(PathMap[m_number]);
        ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));
    }
    for(int i=0;i<m_list.size();i++)
    {
        editor->editPath(m_list.at(i),m_list.at(i),PictureMap[m_list.at(i)]);
    }
}


void ImageItem::setvalue(const SigValueInfo &value)
{
    m_value=(int)value.phyValue;
    imageshow(m_value);
}

void ImageItem::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void ImageItem::refreshBySysVar()
{
    m_value=m_sysVar->value().toDouble();
    imageshow(m_value);
}

void ImageItem::updateAppearanceBySignal(const signalInfo &signal)
{
    m_list=signal.m_valueList;
    PictureMap.clear();
    PathMap.clear();
    ComboMap.clear();
}

void ImageItem::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
    m_list.clear();
    if(nullptr!=m_editor)//绑定新的变量时清掉原来内容
    {
        PictureMap.clear();
        PathMap.clear();
        ComboMap.clear();
    }
    for(auto &pair:m_sysVar->m_discreteMapping)
    {
        m_list.append(QString{"[%1]%2"}.arg(pair.second).arg(pair.first));
    }
}






