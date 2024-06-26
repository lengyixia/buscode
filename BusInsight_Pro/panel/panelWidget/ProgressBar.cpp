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
    switch (alignment)
    {
    case 0:
    {
        ui->progressBar->setAlignment(Qt::AlignRight);
        break;
    }
    case 1:
    {
        ui->progressBar->setAlignment(Qt::AlignHCenter);
        break;
    }
    default:
    {
        sawarn<<"unknow type";
    }
    }
}

int ProgressBar::getValuePos() const
{
    return  ui->progressBar->alignment();
}

void ProgressBar::setOrientation(int orientation)
{
    switch (orientation)
    {
    case 0:
    {
        ui->progressBar->setOrientation(Qt::Horizontal);
        break;
    }
    case 1:
    {
        ui->progressBar->setOrientation(Qt::Vertical);
        break;
    }
    default:
    {
        sawarn<<"unknow type";
    }
    }
}

int ProgressBar::getOrientation() const
{
    return ui->progressBar->orientation();
}

void ProgressBar::setDecimalPlace(const int &place)
{
    ui->progressBar->setFormat(QString("%1%").arg(QString::number(m_pi,'f',place)));
    m_decimalPlace=place;
}

int ProgressBar::getDecimalPlace() const
{
    return m_decimalPlace;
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
    return m_indicatorColor;
}

void ProgressBar::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->editEnum(tr("Value Pos"),tr("Inside"),m_valuePosMap);
    editor->editEnum(tr("Orientation"),tr("Horizontal"),m_orientationMap);
    editor->editInt(tr("Decimal Place"),m_decimalPlace,1,0,6);
    editor->editColor(tr("Indicator Color"),m_indicatorColor);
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
    return color.name();
}

void ProgressBar::mousePressEvent(QMouseEvent *event)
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
            //            PanelPropertyEditorDialog editor(this);
            //            addPropToEditor(&editor);
            //            editor.move(QCursor::pos());
            //            editor.resize(300,600);
            //            editor.exec();
        });
        menu.addAction(tr("Delete"),[&](){
            emit removeItem();
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }
    PanelWidgetBase::mousePressEvent(event);
}



