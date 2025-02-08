#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class AnalogGauge;
}

class AnalogGauge : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int LowerRange WRITE setLowerRange)
    Q_PROPERTY(int UpperRange WRITE setUpperRange)
    Q_PROPERTY(int ScaleAngle WRITE setScaleAngle)
    Q_PROPERTY(QColor IndicatorColor READ getIndicatorColor WRITE setIndicatorColor)
public:
    explicit AnalogGauge(QWidget *parent = nullptr);
    ~AnalogGauge();
    QColor getIndicatorColor() const;
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    QColor getTextColor() const;
    void loadCfg(const PAttriArray &attri) override;
    void saveCfg(PAttriArray& attri) override;
    void setvalue(const SigValueInfo& value) override;
    void saveCustomComponentPara(const QString &customComponentName) override;
    void loadCustomComponentPara(const QString &customComponentName) override;

public slots:
    void setLowerRange(const int lowerRange);
    void setUpperRange(const int upperRange);
    void setScaleAngle(const int scaleAngle);
    int getScaleAngle() const;
    void setIndicatorColor(const QColor &indicatorColor);

private:
    Ui::AnalogGauge *ui;
    static int sm_widgetCount;
    int m_scaleAngle=270;
    QTimer m_testTimer;
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    void updateAppearanceBySignal(const signalInfo &signal) override;
    void customInstallFilter(bool install) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
};

