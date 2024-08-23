#pragma once
#include"McViewBase.h"
#include <QWidget>

namespace Ui {
class MGraphicsWindow;
}

class MGraphicsWindow : public McViewBase
{
    Q_OBJECT

public:
    explicit MGraphicsWindow(QWidget *parent = nullptr);
    ~MGraphicsWindow();

private:
    Ui::MGraphicsWindow *ui;
};

