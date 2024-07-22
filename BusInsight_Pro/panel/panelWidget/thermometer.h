#pragma once

#include <QWidget>
#include "PanelWidgetBase.h"

namespace Ui {
class Thermometer;
}
class Thermometer : public PanelWidgetBase
{
    Q_OBJECT




public:
    explicit Thermometer(QWidget *parent = 0);
    ~Thermometer();

    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;


private slots:
    void initForm();
    void updateValue(double tmp);


private:
    Ui::Thermometer *ui;
    static int sm_widgetCount;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    //    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    void setvalue(const SigValueInfo& value) override;
    double m_tmp;

};

