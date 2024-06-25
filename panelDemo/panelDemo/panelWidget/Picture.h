#pragma once

#include <QWidget>

namespace Ui {
class Picture;
}

class Picture : public QWidget
{
    Q_OBJECT

public:
    explicit Picture(QWidget *parent = nullptr);
    ~Picture();

private:
    Ui::Picture *ui;
};

