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
    //Q_PROPERTY(int Orientation WRITE setOrientation)

public:
    explicit VerticalTrackBar(QWidget *parent = 0);
    ~VerticalTrackBar();
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
    void saveCustomComponentPara(const QString &customComponentName) override;
    void loadCustomComponentPara(const QString &customComponentName) override;
    void displayRealValue(double trueValue);
    virtual void copyControl(PanelWidgetBase* control) override;

private:
    Ui::VerticalTrackBar *ui;
    QMap<QString,int> m_orientationMap={{tr("Horizontal"),(int)Qt::Horizontal},{tr("Vertical"),(int)Qt::Vertical}};
    static int sm_widgetCount;
    //void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void updateAppearanceBySysVar() override;
    virtual void decreaseModuleCount(const int &subtrahend) override;

private slots:
    void initForm();
    void on_horizontalSlider1_valueChanged(int value);
    void on_doubleSpinBox_valueChanged(double arg1);
};

