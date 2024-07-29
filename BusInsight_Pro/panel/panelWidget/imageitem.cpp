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
    sabug<<"接收接收接收接收:"<<m_number;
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

      sabug<<"全称："<<name;
      sabug<<"文件名："<<fileName;
      sabug<<"数字："<<number;
      sabug<<"路径："<<path;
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
    sabug<<"here"<<name;
    sabug<<"there"<<path;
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
    sabug<<"打开属性框之后接收到的:"<<m_number;
    QPixmap pixmap(PathMap[m_number]);
    ui->label->setPixmap(pixmap.scaled(200, 200, Qt::KeepAspectRatio));

    editor->insertSplitLine(tr("Module Setting"));
    for(auto iter=ComboMap.cbegin();iter!=ComboMap.constEnd();iter++)
    {
        editor->editPath(iter.key(),PictureMap[iter.key()]);
        sabug<<"jieguo:"<<PictureMap[iter.key()];
    }
}


void ImageItem::setvalue(const SigValueInfo &value)
{
    m_value=(int)value.phyValue;
    sabug<<m_value;
    imageshow(m_value);
}

void ImageItem::updateAppearanceBySignal(const signalInfo &signal)
{
    m_list=signal.m_valueList;
    PictureMap.clear();
    PathMap.clear();
    ComboMap.clear();
    for (QString key : m_list)
    {
        ComboMap[key] = "";
    }
    sabug<<"我在这:"<<ComboMap;
}






