#pragma once

#include <QWidget>
#include "PanelWidgetBase.h"

namespace Ui {
class Thermometer;
}
class Thermometer : public PanelWidgetBase
{
    Q_OBJECT
//    Q_PROPERTY(int red READ GetColorRed WRITE RedBand)



public:
    explicit Thermometer(QWidget *parent = 0);
    ~Thermometer();

    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
public slots:


private slots:


private:
//    void addPropToEditor(PanelPropertyEditorDialog *editor) override;

private slots:
    void initForm();
    void updateValue();


private:
    Ui::Thermometer *ui;
    static int sm_widgetCount;
};

