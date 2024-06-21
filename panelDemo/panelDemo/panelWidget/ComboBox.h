#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class ComboBox;
}

class ComboBox : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit ComboBox(QWidget *parent = nullptr);
    ~ComboBox();

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    Ui::ComboBox *ui;

signals:
    void removeItem();
};

