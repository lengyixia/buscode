#pragma once
#include"ResponseMappingDialog.h"
#include<QWidget>
#include<QTableWidgetItem>
#include<QPointer>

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
    void setRequestDataItem(const QTableWidgetItem * requestDataItem);

private slots:
    void on_toolButton_clicked();

private:
    Ui::ResponseWidget *ui;
    static ResponseMappingDialog *m_mappingDialog;
    const QTableWidgetItem * m_requestDataItem{nullptr};


signals:
    void sigResponseDataChanged(const QPair<QString, QString> &data);//data and description
};

