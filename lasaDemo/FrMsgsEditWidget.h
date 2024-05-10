#pragma once
#include"FrMsgEditor.h"
#include <QWidget>
#include<QSpacerItem>

namespace Ui {
class FrMsgsEditWidget;
}

class FrMsgsEditWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FrMsgsEditWidget(QWidget *parent = nullptr);
    ~FrMsgsEditWidget();

private slots:
    void on_pushButton_addFrMsg_clicked();

private:
    Ui::FrMsgsEditWidget *ui;
    QSpacerItem m_contaierV{20,40,QSizePolicy::Minimum,QSizePolicy::Expanding};
    QStringList m_chNames;
};
