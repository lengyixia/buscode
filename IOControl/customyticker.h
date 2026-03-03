#ifndef CUSTOMAXISTICKER_H
#define CUSTOMAXISTICKER_H

#include "qcustomplot.h"
#include <QVector>
#include <QString>
class CustomAxisTicker : public QCPAxisTicker
{
public:
    // 定义支持的量程类型
    enum YRangeType {
        rtPlusMinus10,   // ±10V 量程
        rtPlusMinus5,    // ±5V 量程（默认）
        rtPlusMinus2_5,  // ±2.5V 量程
        rt0To10,         // 0-10V 量程
        rt0To5           // 0-5V 量程
    };

    explicit CustomAxisTicker(YRangeType initRange = rtPlusMinus5);

    void setRangeType(YRangeType rangeType);

protected:
    /**
     * @brief 重写：获取主刻度步长（核心）
     * @param range 轴范围（本实现忽略，用固定步长）
     * @return 对应量程的主刻度步长
     */
    double getTickStep(const QCPRange &range) override;

    /**
     * @brief 重写：获取每个主刻度间的子刻度数量
     * @param tickStep 主刻度步长
     * @return 子刻度数量
     */
    int getSubTickCount(double tickStep) override;

    /**
     * @brief 重写：生成主刻度位置数组（强制包含量程极值）
     * @param tickStep 主刻度步长
     * @param range 轴范围
     * @return 刻度位置数组
     */
    QVector<double> createTickVector(double tickStep, const QCPRange &range) override;


private:
    YRangeType mCurrentRange; // 当前选中的量程
};

#endif // CUSTOMAXISTICKER_H
