#pragma once
#include"McViewBase.h"
#include <QWidget>
#include<QTimer>

namespace Ui {
class MValueWindow;
}

class MValueWindow : public McViewBase
{
    Q_OBJECT

public:
    explicit MValueWindow(QWidget *parent = nullptr);
    ~MValueWindow();

private:
    Ui::MValueWindow *ui;
};

