#pragma once
#include"PanelWidgetBase.h"
#include"SysVar.h"

namespace Ui
{
class VerticalTrackBar;
}

class VerticalTrackBar : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit VerticalTrackBar(QWidget *parent = 0);
    ~VerticalTrackBar();
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
    void saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName) override;
    void loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName) override;
    virtual void copyControl(PanelWidgetBase* control) override;
    void refreshSomeIpData() override;

private:
    Ui::VerticalTrackBar *ui;
    QMap<QString,int> m_orientationMap={{tr("Horizontal"),(int)Qt::Horizontal},{tr("Vertical"),(int)Qt::Vertical}};
    static int sm_widgetCount;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void updateAppearanceBySysVar() override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    void setInputValue(const unsigned long long rawvalue) override;

private slots:
    void initForm();
    void on_horizontalSlider1_valueChanged(int value);
    void on_doubleSpinBox_valueChanged(double arg1);
};

