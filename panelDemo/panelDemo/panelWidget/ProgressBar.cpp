#include "ProgressBar.h"
#include "ui_ProgressBar.h"
#include"lasaLog.h"
#include<QMenu>
#include<QMouseEvent>
int ProgressBar::sm_widgetCount=-1;
ProgressBar::ProgressBar(QWidget *parent) :PanelWidgetBase(parent),
    ui(new Ui::ProgressBar)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    PanelWidgetBase::setModuleName(tr("ProgressBar"));
    PanelWidgetBase::setText(tr("ProgressBar")+QString::number(sm_widgetCount));
    ui->groupBox->setTitle(getText());
}

ProgressBar::~ProgressBar()
{
    sabug<<"~ProgressBar()";
    delete ui;
}

void ProgressBar::setText(const QString &text)
{
    ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

void ProgressBar::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->groupBox->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->groupBox->setPalette(palette);
}


void ProgressBar::setValuePos(int alignment)
{
    ui->progressBar->setAlignment((Qt::Alignment)alignment);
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

void ProgressBar::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->addEnum(tr("Value Pos"),(int)ui->progressBar->alignment());
    editor->addEnum(tr("Orientation"),(int)ui->progressBar->orientation());
    editor->addInt(tr("Decimal Place"),m_decimalPlace);
    editor->addColor(tr("Indicator Color"),m_indicatorColor);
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

void ProgressBar::mousePressEvent(QMouseEvent *event)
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



