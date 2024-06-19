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
    //    ui->progressBar->installEventFilter(this);
    //    ui->label_text->installEventFilter(this);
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

void ProgressBar::setTextColor(const QColor &color)
{
    sabug<<"color:"<<color;
    auto palette=ui->label_text->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label_text->setPalette(palette);
    m_textColor=color;
}

void ProgressBar::setWidth(const int &width)
{
    sabug<<"width:"<<width;
    resize(width,height());
}

void ProgressBar::setHeight(const int &height)
{
    sabug<<"height:"<<height;
    resize(width(),height);
}

void ProgressBar::setValuePos(Qt::Alignment alignment)
{
    ui->progressBar->setAlignment(alignment);
}

void ProgressBar::setOrientation(Qt::Orientation orientation)
{
//    ui->verticalLayout->removeWidget(ui->label_text);
//    ui->verticalLayout->removeWidget(ui->progressBar);
//    if(orientation==Qt::Horizontal)
//    {
//        auto hLayout= new QHBoxLayout(this) ;
//        hLayout->addWidget(ui->progressBar);
//        hLayout->addWidget(ui->label_text);
//        //ui->verticalLayout->deleteLater();
//        this->setLayout(hLayout);
//    }
//    else if(orientation==Qt::Vertical)
//    {
//        auto vLayout= new QVBoxLayout(this) ;
//        vLayout->addWidget(ui->progressBar);
//        vLayout->addWidget(ui->label_text);
//       // ui->verticalLayout->deleteLater();
//        this->setLayout(vLayout);
//    }
    ui->progressBar->setOrientation(orientation);
    ui->progressBar->setTextVisible(true);
    ui->progressBar->setTextDirection(QProgressBar::BottomToTop);
    ui->progressBar->setValue(15);

}

void ProgressBar::setDecimalPlace(const int &place)
{
    ui->progressBar->setFormat(QString("%1%").arg(QString::number(m_pi,'f',place)));
    m_decimalPlace=place;
}

void ProgressBar::addPropToEditor()
{
    mp_editor->setWindowTitle(m_widgetName);
    mp_editor->addStr(tr("Widget Name"),m_widgetName);
    mp_editor->addStr(tr("Text"),m_text);
    mp_editor->addColor(tr("Text Color"),m_textColor);
    mp_editor->addInt(tr("Width"),width());
    mp_editor->addInt(tr("Height"),height());
    mp_editor->addEnum(tr("Value Pos"),ui->progressBar->alignment());
    mp_editor->addEnum(tr("Orientation"),ui->progressBar->orientation());
    mp_editor->addInt(tr("Decimal Place"),m_decimalPlace);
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
            mp_editor=new PanelPropertyEditorDialog(this);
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

//bool ProgressBar::eventFilter(QObject *obj, QEvent *event)
//{
//    sabug<<"eventFilter0";
//    if(event->type()==QEvent::MouseButtonPress)
//    {
//        sabug<<"eventFilter1";
//        if(mp_editor==nullptr)
//        {
//            sabug<<"eventFilter2";
//            mp_editor=new PanelPropertyEditorDialog{this};
//            sabug<<"eventFilter3";
//            mp_editor->addStr(tr("Text"),m_text);
//            sabug<<"eventFilter4";
//        }
//        QMenu menu;
//        menu.addAction(tr("Configure"),[&](){
//            mp_editor->move(QCursor::pos());
//            mp_editor->show();
//        });
//        menu.exec(QCursor::pos());
//    }
//    return QWidget::eventFilter(obj, event);
//}
