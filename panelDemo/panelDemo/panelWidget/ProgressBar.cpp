#include "ProgressBar.h"
#include "ui_ProgressBar.h"
#include"lasaLog.h"
#include<QMenu>
#include<QMouseEvent>
int ProgressBar::sm_widgetCount=-1;
ProgressBar::ProgressBar(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ProgressBar)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    m_text=m_widgetName+QString::number(sm_widgetCount);
    ui->label_text->setText(m_text);
}

ProgressBar::~ProgressBar()
{
    sabug<<"~ProgressBar()";
    delete ui;
}

void ProgressBar::setText(const QString &text)
{
    ui->label_text->setText(text);
    m_text=text;
}

QString ProgressBar::getText() const
{

}

void ProgressBar::setTextColor(const QColor &color)
{
    auto palette=ui->label_text->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label_text->setPalette(palette);
    m_textColor=color;
}

QColor ProgressBar::getTextColor() const
{

}

void ProgressBar::setWidth(const int &width)
{
    sabug<<"width:"<<width;
    resize(width,height());
}

int ProgressBar::getWidth() const
{

}

void ProgressBar::setHeight(const int &height)
{
    sabug<<"height:"<<height;
    resize(width(),height);
}

int ProgressBar::getHeight() const
{

}

void ProgressBar::setValuePos(int alignment)
{
    ui->progressBar->setAlignment((Qt::Alignment)alignment);
//    if((Qt::Alignment)alignment==Qt::AlignRight)
//    {
//        ui->progressBar->setStyleSheet(tr("QProgressBar{text-align: right;}"));
//    }
//    else if((Qt::Alignment)alignment==Qt::AlignHCenter)
//    {
//        ui->progressBar->setStyleSheet(tr("QProgressBar{text-align: center;}"));
//    }
}

int ProgressBar::getValuePos() const
{

}

void ProgressBar::setOrientation(int orientation)
{
    ui->progressBar->setOrientation((Qt::Orientation)orientation);
    ui->progressBar->setTextVisible(true);
    ui->progressBar->setTextDirection(QProgressBar::BottomToTop);
    ui->progressBar->setValue(15);
}

int ProgressBar::getOrientation() const
{

}

void ProgressBar::setDecimalPlace(const int &place)
{
    ui->progressBar->setFormat(QString("%1%").arg(QString::number(m_pi,'f',place)));
    m_decimalPlace=place;
}

int ProgressBar::getDecimalPlace() const
{

}

void ProgressBar::setIndicatorColor(const QColor &color)
{
//    auto colorStr=color2String(color,"RGBA");
//    QString barQss=tr("QProgressBar::chunk {background-color: %1;width: 10px;margin: 0.5px;}").arg(colorStr);
//    if(ui->progressBar->alignment()==Qt::AlignRight)
//    {
//        barQss.append(tr("QProgressBar{text-align: right;}"));
//    }
//    else if(ui->progressBar->alignment()==Qt::AlignHCenter)
//    {
//        barQss.append(tr("QProgressBar{text-align: center;}"));
//    }
//    ui->progressBar->setStyleSheet(barQss);
    ui->progressBar->setBackgroundRole(QPalette::Window);
    auto palette=ui->progressBar->palette();
    palette.setBrush(QPalette::Window,color);
    palette.setColor(QPalette::Window,color);
    ui->progressBar->setPalette(palette);
    ui->progressBar->repaint();
    m_indicatorColor=color;
}

QColor ProgressBar::getIndicatorColor() const
{

}

void ProgressBar::addPropToEditor()
{
    mp_editor->setWindowTitle(m_widgetName);
    mp_editor->addStr(tr("Widget Name"),m_widgetName);
    mp_editor->addStr(tr("Text"),m_text);
    mp_editor->addColor(tr("Text Color"),m_textColor);
    mp_editor->addInt(tr("Width"),width());
    mp_editor->addInt(tr("Height"),height());
    mp_editor->addEnum(tr("Value Pos"),(int)ui->progressBar->alignment());
    mp_editor->addEnum(tr("Orientation"),(int)ui->progressBar->orientation());
    mp_editor->addInt(tr("Decimal Place"),m_decimalPlace);
    mp_editor->addColor(tr("Indicator Color"),m_indicatorColor);
}

QString ProgressBar::color2String(const QColor &color, const QString &colorFormat)
{
    if (colorFormat == "RGBA")
    {
        return QString("rgba(%1,%2,%3,%4)")
                .arg(color.red())
                .arg(color.green())
                .arg(color.blue())
                .arg(color.alpha());
    }
    else if (colorFormat == "RGB")
    {
        return QString("rgb(%1,%2,%3)")
                .arg(color.red())
                .arg(color.green())
                .arg(color.blue());
    }
    else if (colorFormat == "HEX")
    {
        return QString().sprintf("#%1%02X%02X%02X",
                                 color.red(),
                                 color.green(),
                                 color.blue())
                .arg(color.alpha() != 255 ? QString().sprintf("%02X", color.alpha()) : QString());
    }

    return color.name();
}

void ProgressBar::mouseMoveEvent(QMouseEvent *event)
{
    if(m_isMousePress==true)
        move(mapToParent(event->pos())-m_mousePoint);
    else
    {
        QWidget::mouseMoveEvent(event);
    }
}

void ProgressBar::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = true;
        m_mousePoint = event->pos();
    }
    else if(event->button()==Qt::RightButton)
    {
        if(mp_editor==nullptr)
        {
            mp_editor=new PanelPropertyEditorDialog(LIGHT,this);
            addPropToEditor();
        }
        QMenu menu;
        menu.addAction(tr("Configure"),[&](){
            mp_editor->move(QCursor::pos());
            mp_editor->resize(300,400);
            mp_editor->exec();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }
    else
    {
        QWidget::mousePressEvent(event);
    }

}

void ProgressBar::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_isMousePress = false;
    }
    else
    {
        QWidget::mouseReleaseEvent(event);
    }
}

