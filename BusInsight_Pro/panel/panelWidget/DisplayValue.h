#pragma once
#include"PanelPropertyEditorDialog.h"
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class DisplayValue;
}

class DisplayValue : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QColor UnitColor WRITE setUnitColor)
    Q_PROPERTY(QFont UnitFont WRITE setUnitFont)
    Q_PROPERTY(QFont TextFont  READ getTextFont WRITE setTextFont)
    Q_PROPERTY(QFont UnitFont WRITE setUnitFont READ getUnitFont)
    Q_PROPERTY(int TextAlign READ getTextAlign WRITE setTextAlign)
    Q_PROPERTY(int RotationAngle READ getRotationAngle WRITE setRotationAngle)

public:
    explicit DisplayValue(QWidget *parent = nullptr);
    ~DisplayValue();

    QColor getTextColor() const;
    QFont getTextFont() const;
    QFont getUnitFont() const;
    QColor getUnitColor() const;
    int getTextAlign() const;
    int getRotationAngle() const
    {
        return m_rotationAngle;
    }
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
    virtual void copyControl(PanelWidgetBase* control) override;
    void saveCustomComponentPara(const QString &customComponentName) override;
    void loadCustomComponentPara(const QString &customComponentName) override;

public slots:
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &textFont) override;
    void setTextAlign(const int &textAlign);
    void setRotationAngle(const int &rotationAngle);
    void setUnitFont(const QFont &UnitFont);
    void setUnitColor(const QColor &unitColor);

private:
    Ui::DisplayValue *ui;
    static int sm_widgetCount;
    int m_rotationAngle=0;
    int m_decimalPointNum=1;
    QSharedPointer<QMap<int,QString>> m_signalValueListMap{nullptr};
    QMap<int,QString> alignmap{{(int)Qt::AlignLeft|Qt::AlignVCenter,tr("Left")},{(int)Qt::AlignRight|Qt::AlignVCenter,tr("Right")},{(int)Qt::AlignCenter,tr("Horizontal Center")}};
    void updateLabel();
    void updateAppearanceBySignal(const signalInfo &signal) override;
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    void setvalue(const SigValueInfo& value) override;
    void setSomeipvalue(const double val) override;
    void setSomeipTextValue(const QString &value) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    virtual void updateAppearanceBySysVar() override;
    virtual void refreshBySysVar() override;
    QColor m_unitColor;
};

