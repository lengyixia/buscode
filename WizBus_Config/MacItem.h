#pragma once

#include <QWidget>

namespace Ui {
class MacItem;
}

class MacItem : public QWidget
{
    Q_OBJECT

public:
    explicit MacItem(QWidget *parent = nullptr);
    ~MacItem();
    void setChName(const QString& name);
    QString getChName();
    void setMac(const QString& mac);
    QString getMac();


private:
    Ui::MacItem *ui;
};

