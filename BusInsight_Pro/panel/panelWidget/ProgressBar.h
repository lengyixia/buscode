#pragma once
#include"PanelPropertyEditorDialog.h"
#include"PanelWidgetBase.h"
#include<QWidget>
#include<QPointer>

namespace Ui {
class ProgressBar;
}

class ProgressBar : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int CurrentValue WRITE setCurrentValue)
    Q_PROPERTY(int Orientation READ getOrientation WRITE setOrientation)
    Q_PROPERTY(int Format READ getFormat WRITE setFormat)
    Q_PROPERTY(QColor IndicatorColor READ getIndicatorColor WRITE setIndicatorColor)

public:
    explicit ProgressBar(QWidget *parent = nullptr);
    ~ProgressBar();
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    void setValuePos(int alignment);
    int getValuePos() const;
    void setOrientation(int orientation);
    int getOrientation() const;
    void setFormat(const int &place);
    int getFormat() const;
    void setIndicatorColor(const QColor &color);
    QColor getIndicatorColor() const;
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
    virtual void copyControl(PanelWidgetBase* control) override;
    void saveCustomComponentPara(const QString &customComponentName) override;
    void loadCustomComponentPara(const QString &customComponentName) override;

public slots:
    void setCurrentValue(const int &currentValue);


private:
    Ui::ProgressBar *ui;
    static int sm_widgetCount;
    int m_decimalPlace=0;
    QColor m_indicatorColor{QColor{0,150,0}};
    QPoint m_mousePoint;     // 鼠标当前位置点
    bool m_isMousePress;     // 鼠标是否按下
    int m_orientation=0;
    QMap<QString,int> m_formatMap={{tr("Percent"),0},{tr("Value"),2}};
    QMap<QString,int> m_orientationMap={{tr("Horizontal"),0},{tr("Vertical"),1}};
    //inline QString color2rgb(const QColor &color,const QString &colorFormat);
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void updateAppearanceBySysVar() override;
    void setvalue(const SigValueInfo& value) override;
    void setSomeipvalue(const double val) override;
    virtual void refreshBySysVar() override;
    virtual void decreaseModuleCount(const int &subtrahend) override;

};

