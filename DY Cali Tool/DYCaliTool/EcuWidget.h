#pragma once

#include <QWidget>

namespace Ui {
class EcuWidget;
}

class EcuWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EcuWidget(QWidget *parent = nullptr);
    ~EcuWidget();

private slots:
    void on_pushButton_connect_clicked();

    void on_pushButton_a2lName_clicked();

private:
    Ui::EcuWidget *ui;
    bool m_isConnected{false};

signals:
    void sigA2lFileChanged(const QString &a2lFileFullName);
};

