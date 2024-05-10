#pragma once

#include <QWidget>

namespace Ui {
class FrTableHorizontalHeader;
}

class FrTableHorizontalHeader : public QWidget
{
    Q_OBJECT

public:
    explicit FrTableHorizontalHeader(QWidget *parent = nullptr);
    ~FrTableHorizontalHeader();

private:
    Ui::FrTableHorizontalHeader *ui;
};
