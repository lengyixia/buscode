#pragma once
#include"RequestMappingDialog.h"
#include <QWidget>

namespace Ui {
class RequestWidget;
}

class RequestWidget : public QWidget
{
    Q_OBJECT

public:
    explicit RequestWidget(QWidget *parent = nullptr);
    ~RequestWidget();
    void setRequestData(const QString &data);

private slots:
    void on_toolButton_clicked();

private:
    Ui::RequestWidget *ui;
    static RequestMappingDialog *m_mappingDialog;

signals:
    void sigRequestDataChanged(const QPair<QString, QString> &data);//data and description
};

