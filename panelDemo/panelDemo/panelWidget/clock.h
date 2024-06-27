#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class Clock;
}

class Clock : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit Clock(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~Clock();
protected:
    void mousePressEvent(QMouseEvent *event) override;
private:
    Ui::Clock *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    static int sm_widgetCount;
};


