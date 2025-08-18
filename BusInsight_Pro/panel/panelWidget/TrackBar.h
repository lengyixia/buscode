#pragma once
#include"PanelWidgetBase.h"

namespace Ui
{
class TrackBar;
}

class TrackBar : public PanelWidgetBase
{
	Q_OBJECT
    Q_PROPERTY(int Orientation WRITE setOrientation)
    //Q_PROPERTY(QColor IndicatorColor READ getIndicatorColor WRITE setIndicatorColor)

public:
    explicit TrackBar(QWidget *parent = 0);
    ~TrackBar();
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    void setOrientation(int orientation);
    int getOrientation() const;
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
    void saveCustomComponentPara(const QString &customComponentName) override;
    void loadCustomComponentPara(const QString &customComponentName) override;
    void displayRealValue(double trueValue);
    virtual void copyControl(PanelWidgetBase* control) override;
    void setSomeipvalue(const double val);

private:
    Ui::TrackBar *ui;
    int m_orientation=1;
    QMap<QString,int> m_orientationMap={{tr("Horizontal"),(int)Qt::Horizontal},{tr("Vertical"),(int)Qt::Vertical}};
    static int sm_widgetCount;
    //void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void updateAppearanceBySysVar() override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    void setInputValue(const double phyValue) override;

private slots:
    void initForm();
    void on_horizontalSlider1_valueChanged(int value);
    //void on_verticalSlider2_valueChanged(int value);
    void on_doubleSpinBox_valueChanged(double arg1);
};

