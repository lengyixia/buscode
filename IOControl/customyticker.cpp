#include "customyticker.h"

CustomAxisTicker::CustomAxisTicker(YRangeType initRange)
    : mCurrentRange(initRange)
{
    setTickStepStrategy(tssReadability);
    setTickCount(10);
}

void CustomAxisTicker::setRangeType(YRangeType rangeType)
{
    mCurrentRange = rangeType;
}

double CustomAxisTicker::getTickStep(const QCPRange &range)
{
    Q_UNUSED(range); // 忽略自动计算，使用固定步长
    switch (mCurrentRange) {
        case rtPlusMinus10:   return 2.0;    // ±10V：步长2
        case rtPlusMinus5:    return 1.0;    // ±5V：步长1
        case rtPlusMinus2_5:  return 0.5;    // ±2.5V：步长0.5
        case rt0To10:         return 2.0;    // 0-10V：步长2
        case rt0To5:          return 1.0;    // 0-5V：步长1
        default:              return 1.0;    // 默认±5V步长
    }
}

int CustomAxisTicker::getSubTickCount(double tickStep)
{
    Q_UNUSED(tickStep); // 忽略步长，按量程定数量
    switch (mCurrentRange) {
        case rtPlusMinus10:   return 1;  // 步长2 → 子数量1 → 子步长1
        case rtPlusMinus5:    return 1;  // 步长1 → 子数量1 → 子步长0.5
        case rtPlusMinus2_5:  return 0;  // 步长0.5 → 无子刻度
        case rt0To10:         return 1;  // 步长2 → 子数量1 → 子步长1
        case rt0To5:          return 1;  // 步长1 → 子数量1 → 子步长0.5
        default:              return 1;
    }
}

QVector<double> CustomAxisTicker::createTickVector(double tickStep, const QCPRange &range)
{
    QVector<double> tickPositions;
    // 根据量程手动生成刻度（确保包含极值，且+0.1避免边界裁剪）
    switch (mCurrentRange) {
        case rtPlusMinus10:
            for (double i = -10; i <= 10; i += tickStep) {
                tickPositions.append(i);
            }
            break;
        case rtPlusMinus5:
            for (double i = -5; i <= 5; i += tickStep) {
                tickPositions.append(i);
            }
            break;
        case rtPlusMinus2_5:
            for (double i = -2.5; i <= 2.5; i += tickStep) {
                tickPositions.append(i);
            }
            break;
        case rt0To10:
            for (double i = 0; i <= 10; i += tickStep) {
                tickPositions.append(i);
            }
            break;
        case rt0To5:
            for (double i = 0; i <= 5; i += tickStep) {
                tickPositions.append(i);
            }
            break;
    }
    return tickPositions;
}
