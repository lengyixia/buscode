#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class Picture;
}

class Picture : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit Picture(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~Picture();

private:
    Ui::Picture *ui;
};

