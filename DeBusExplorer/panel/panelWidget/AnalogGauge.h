#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class AnalogGauge;
}

class AnalogGauge : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int LowerRange WRITE setLowerRange READ getLowerRange)
    Q_PROPERTY(int UpperRange WRITE setUpperRange READ getUpperRange)
    Q_PROPERTY(int ScaleAngle WRITE setScaleAngle READ getScaleAngle)
    Q_PROPERTY(QColor IndicatorColor READ getIndicatorColor WRITE setIndicatorColor)
public:
    explicit AnalogGauge(QWidget *parent = nullptr);
    ~AnalogGauge();
    QColor getIndicatorColor() const;
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    void loadCfg(const PAttriArray &attri) override;
    void saveCfg(PAttriArray& attri) override;
    void setvalue(const SigValueInfo& value) override;
    //voisetRunningModede(bool mode) override {Q_UNUSED(mode)};
    virtual void copyControl(PanelWidgetBase* control) override;
    int getLowerRange(){return m_LowerRange;}
    int getUpperRange(){return m_UpperRange;}
    int getScaleAngle(){return m_scaleAngle;}
    void saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName) override;
    void loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName) override;
    void refreshSomeIpData() override;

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
    int m_LowerRange=60;
    int m_UpperRange=200;
    QColor m_iniColor;
    QTimer m_testTimer;
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void updateAppearanceBySysVar() override;
    virtual void refreshBySysVar() override;
    void customInstallFilter(bool install) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
};

