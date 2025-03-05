#ifndef SERVICECLIENTSERVERSETTINGWIDGET_H
#define SERVICECLIENTSERVERSETTINGWIDGET_H

#include <QWidget>

namespace Ui {
class ServiceClientServerSettingWidget;
}

class ServiceClientServerSettingWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ServiceClientServerSettingWidget(QWidget *parent = nullptr);
    ~ServiceClientServerSettingWidget();

private:
    Ui::ServiceClientServerSettingWidget *ui;
};

#endif // SERVICECLIENTSERVERSETTINGWIDGET_H
