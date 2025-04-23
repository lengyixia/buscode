#pragma once
#include"ResponseMappingDialog.h"
#include <QWidget>

namespace Ui {
class ResponseWidget;
}

class ResponseWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ResponseWidget(QWidget *parent = nullptr);
    ~ResponseWidget();
    void setResponseData(const QString &data);

private slots:
    void on_toolButton_clicked();

private:
    Ui::ResponseWidget *ui;
    static ResponseMappingDialog *m_mappingDialog;
};

