#pragma once
#include"McViewBase.h"
#include <QWidget>

namespace Ui {
class CurveWindow;
}

class CurveWindow : public McViewBase
{
    Q_OBJECT

public:
    explicit CurveWindow(QWidget *parent = nullptr);
    ~CurveWindow();

private:
    Ui::CurveWindow *ui;
};

