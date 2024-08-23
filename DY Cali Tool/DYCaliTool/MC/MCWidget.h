#pragma once

#include <QWidget>

namespace Ui {
class MCWidget;
}

class MCWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MCWidget(QWidget *parent = nullptr);
    ~MCWidget();

private:
    Ui::MCWidget *ui;
};

