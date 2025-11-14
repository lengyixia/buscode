#ifndef TIMECURVE_H
#define TIMECURVE_H

#include <QWidget>

namespace Ui {
class TimeCurve;
}

class QCPAxis;

//用于统计界面中记录负载率的折线图
class TimeCurve : public QWidget
{
    Q_OBJECT
public:
    explicit TimeCurve(QWidget *parent = nullptr);
    ~TimeCurve();

    void setXAxisText(const QString &text);
    void setYAxisText(const QString &text);
    void addData(double x,double y);

private:
    void upDateUi();

private:
    Ui::TimeCurve *ui;

    QCPAxis *m_xAxis = nullptr;
    QCPAxis *m_yAxis = nullptr;

    QVector<double> m_vx;
    QVector<double> m_vy;

    double m_lastX = 0.0; //记录最后一次插入的时间
};

#endif // TIMECURVE_H
