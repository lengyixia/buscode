#pragma once
#include <QWidget>

namespace Ui {
class ComboBox;
}

class ComboBox : public QWidget
{
    Q_OBJECT

public:
    explicit ComboBox(QWidget *parent = nullptr);
    ~ComboBox();

private:
    Ui::ComboBox *ui;
};

