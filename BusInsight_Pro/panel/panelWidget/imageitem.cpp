#include "imageitem.h"
#include "ui_imageitem.h"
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
    setModuleType(ItemType::ImageItem,signalType::signalDiscrete,component::nothing);

    ui->label->setScaledContents(true);//保证比例
    ui->label->setCursor(Qt::ArrowCursor);
}

void ImageItem::setText(const QString &text)
{
    ui->label->setText(text);
    PanelWidgetBase::setText(text);
}

void ImageItem::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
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
    foreach(auto child,children)
    {

        QString name=child.second->getName();
        QString path=child.second->getAttriValue("path").toString();
        ComboMap.insert(name,path);
      QFileInfo fileInfo(path);
      QString fileName = fileInfo.fileName();
      PictureMap.insert(name,fileName);
      int startIndex = name.indexOf('[');
      int endIndex = name.indexOf(']');
      QString numberStr = name.mid(startIndex + 1, endIndex - startIndex - 1);
      int number = numberStr.toInt();
      PathMap.insert(number,path);

    }
    QPixmap pixmap(PathMap[m_number]);
    ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));
}

void ImageItem::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    for(auto iter=ComboMap.cbegin();iter!=ComboMap.constEnd();iter++)
    {
        auto child=attri->addChild(iter.key());
        child->setAttribute("path",iter.value());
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



void ImageItem::imageshow(const int &value)
{
    QPixmap pixmap(PathMap[value]);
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
    editor->insertSplitLine(tr("Module Setting"));
//    for(auto iter=ComboMap.cbegin();iter!=ComboMap.constEnd();iter++)
//    {
//        editor->editPath(iter.key(),iter.key(),PictureMap[iter.key()]);
//    }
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

void ImageItem::updateAppearanceBySignal(const signalInfo &signal)
{
    m_list=signal.m_valueList;
    PictureMap.clear();
    PathMap.clear();
    ComboMap.clear();
    sabug<<m_list;
//    for (QString key : m_list)
//    {
//        ComboMap[key] = "";
//    }
//    sabug<<ComboMap;
}






