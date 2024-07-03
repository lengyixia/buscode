#pragma once
#include"PanelWidgetBase.h"
#include<QWidget>
#include"lasaLog.h"

namespace Ui {
class RadioButton;
}

class RadioButton : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit RadioButton(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~RadioButton();

protected:
    void mousePressEvent(QMouseEvent *event) override;
private:
    Ui::RadioButton *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    static int sm_widgetCount;
};


