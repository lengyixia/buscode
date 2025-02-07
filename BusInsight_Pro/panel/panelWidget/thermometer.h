#pragma once

#include <QWidget>
#include "PanelWidgetBase.h"

namespace Ui {
class Thermometer;
}
class Thermometer : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int MinValue WRITE setminValue)
    Q_PROPERTY(int MaxValue WRITE setmaxValue)



public:
    explicit Thermometer(QWidget *parent = 0);
    ~Thermometer();

    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    virtual void copyControl(PanelWidgetBase* control) override;


private slots:
    void initForm();
    void updateValue(double tmp);
    void setminValue(const int minValue);
    void setmaxValue(const int maxValue);

private:
    Ui::Thermometer *ui;
    static int sm_widgetCount;
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    //    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    void setvalue(const SigValueInfo& value) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    double m_tmp;

};

