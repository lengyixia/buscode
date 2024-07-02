#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include"lasaLog.h"
#include <QWidget>

namespace Ui {
class CheckBox;
}

class CheckBox : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit CheckBox(QWidget *parent = nullptr);
    ~CheckBox();

private:
    Ui::CheckBox *ui;
};


