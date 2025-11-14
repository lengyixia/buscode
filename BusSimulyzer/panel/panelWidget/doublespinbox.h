#ifndef DOUBLESPINBOX_H
#define DOUBLESPINBOX_H

#include "PanelWidgetBase.h"

#include <QWidget>
#include <sstream>
#include <iomanip>

namespace Ui {
class DoubleSpinBox;
}

class DoubleSpinBox : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(double SingleStep READ getSingleStep WRITE setSingleStep)
    Q_PROPERTY(double MaximumValue READ getMaximumValue WRITE setMaximumValue)
    Q_PROPERTY(double MinimumValue READ getMininumValue WRITE setMininumValue)
    Q_PROPERTY(int Effectivedecimalplaces READ getDigit WRITE setDigit)

public:
    explicit DoubleSpinBox(QWidget *parent = nullptr);
    ~DoubleSpinBox();

    void setText(const QString &text) override;
    void setTextColor(const QColor &textColor) override;
    QColor getTextColor() const;
    QColor getBackgroundColor() const;
    QFont getTextFont() const;
    void setTextFont(const QFont &font) override;

    double getSingleStep() const
    {
        return m_SingleStep;
    }
    double getMaximumValue() const
    {
        return m_MaximumValue;
    }
    double getMininumValue() const
    {
        return m_MinimumValue;
    }
    int getDigit() const
    {
        return m_digit;
    }

    void loadCfg(const PAttriArray &attri) override;
    void saveCfg(PAttriArray &attri) override;

    int getDecimalPlaces(double factor) const;

    void displayRealValue(double trueValue);
    virtual void copyControl(PanelWidgetBase* control) override;
    void setSomeipvalue(const double val) override;

public slots:
    void setSingleStep(double SingleStep);
    void setMaximumValue(double MaxinumValue);
    void setMininumValue(double MinimumValue);
    void setDigit(int digit);

private slots:
    void on_doubleSpinBox_textChanged(const QString &arg1);

private:
    Ui::DoubleSpinBox *ui;
    static int sm_widgetCount;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void updateAppearanceBySysVar() override;
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    virtual void customInstallFilter(bool install) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    void setInputValue(const double phyValue) override;

    double m_SingleStep = 0.5;
    double m_MaximumValue = 1.0;
    double m_MinimumValue = 0.0;

    double m_currentValue = 0.0;
    int m_digit = 2;
protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
};

#endif // DOUBLESPINBOX_H
