#pragma once

#include <QWidget>

namespace Ui {
class TableHorizontalHeader;
}

class TableHorizontalHeader : public QWidget
{
    Q_OBJECT

public:
    explicit TableHorizontalHeader(QWidget *parent = nullptr);
    ~TableHorizontalHeader();

private:
    Ui::TableHorizontalHeader *ui;
};
