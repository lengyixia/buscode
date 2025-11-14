#include "timecurve.h"
#include "ui_timecurve.h"

TimeCurve::TimeCurve(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TimeCurve)
{
    ui->setupUi(this);

    QCPLayoutGrid *layout = ui->customPlot->plotLayout();
    layout->clear();
    layout->setRowSpacing(0);
    layout->setColumnSpacing(0);

    QCPAxisRect *axisRect = new QCPAxisRect(ui->customPlot);
    m_xAxis = axisRect->axis(QCPAxis::atBottom);
    m_yAxis = axisRect->axis(QCPAxis::atLeft);
    m_xAxis->grid()->setVisible(false);
    m_yAxis->grid()->setVisible(false);

    QSharedPointer<QCPAxisTickerTime> timeTicker(new QCPAxisTickerTime);
    timeTicker->setTimeFormat("%h:%m:%s");
    timeTicker->setTickCount(6);
    m_xAxis->setTicker(timeTicker);
    m_yAxis->setRange(-1,100);
    m_yAxis->ticker()->setTickCount(4);

    layout->addElement(ui->customPlot->axisRectCount(),0,axisRect);
    ui->customPlot->addGraph(m_xAxis,m_yAxis);
    ui->customPlot->replot();
}

TimeCurve::~TimeCurve()
{
    delete ui;
}

void TimeCurve::setXAxisText(const QString &text)
{
    m_xAxis->setLabel(text);
}

void TimeCurve::setYAxisText(const QString &text)
{
    m_yAxis->setLabel(text);
}

void TimeCurve::addData(double x, double y)
{
    if(m_lastX > x)
    {
        m_vx.clear();
        m_vy.clear();
    }
    else if(m_vx.size()>=43200)
    {
        m_vx.remove(0,3600);
        m_vy.remove(0,3600);
    }
    m_lastX = x;

    m_vx.push_back(x);
    m_vy.push_back(y);
    upDateUi();
}

void TimeCurve::upDateUi()
{
    int lastIdx = m_vx.size()-1;
    ui->customPlot->xAxis->setRange(m_vx[0],m_vx[lastIdx]);
    QCPGraph *graph = ui->customPlot->graph(0);
    if(!graph) return;
    graph->setData(m_vx,m_vy);
    ui->customPlot->replot();
}
