#pragma once
#define ARRAY_LEN 100
#include"EditHashDialog.h"
#include <QWidget>
#include<QLineEdit>
#include<QList>
#include<QPointer>
#include<QSettings>

namespace Ui {
class ConfigWidget;
}

class ConfigWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ConfigWidget(QWidget *parent = nullptr);
    ~ConfigWidget();

private slots:
    void on_pushButton_refresh_clicked();
    void on_pushButton_apply_clicked();
    void on_pushButton_editModel_clicked();
    void on_pushButton_editCustom_clicked();
    void on_lineEdit_mac0_textChanged(const QString &arg1);
    void on_lineEdit_mac1_textChanged(const QString &arg1);
    void on_lineEdit_mac2_textChanged(const QString &arg1);
    void on_lineEdit_mac3_textChanged(const QString &arg1);
    void on_lineEdit_mac4_textChanged(const QString &arg1);
    void on_lineEdit_mac5_textChanged(const QString &arg1);

private:
    Ui::ConfigWidget *ui;
    QHash<QString,QVariant> m_modelHash{{"CFD6012","6012"},{"CFD6011","6011"}};
    QHash<QString,QVariant> m_customHash{{"通用","0000"},{"其他","0002"}};
    QPointer<EditHashDialog> mp_hashEditor{nullptr};
    QPointer<QSettings> mp_setting{nullptr};
    QList<QLineEdit*> m_macLineEditList;
    void initUI();
    void initApp();
    void saveSettings();
    void getName();
    void getSerialNumb();
    void getMac();
    void setMac2UI(const QStringList& macAddr);
    QString getMacFromUI();
    void getModel();
    void getCustom();
    void getFunctions();

    void setName();
    void setSerialNumb();
    void setMac();
    void setModel();
    void setCustom();
    void setFunctions();
};

