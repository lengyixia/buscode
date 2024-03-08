#ifndef SERVICEGROUPSETTING_H
#define SERVICEGROUPSETTING_H

#include <QWidget>

namespace Ui {
class ServiceGroupSetting;
}

class ServiceGroupSetting : public QWidget
{
    Q_OBJECT

public:
    explicit ServiceGroupSetting(QWidget *parent = nullptr);
    ~ServiceGroupSetting();

private:
    Ui::ServiceGroupSetting *ui;
};

#endif // SERVICEGROUPSETTING_H
