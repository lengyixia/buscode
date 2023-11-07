#ifndef CARCONFIGDIALOG_H
#define CARCONFIGDIALOG_H

#include <QDialog>
#include <QMap>

namespace Ui {
class CarConfigDialog;
}

struct CarConfigItem {
    QString ccp;
    QString itemName;
    QList<QString> itemValues;
    QList<QString> itemInfos;
//    QString otherInfo;
//    int currentIndex;
    QString currentText;
};

class CarConfigDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CarConfigDialog(QString configName, QWidget *parent = nullptr);
    ~CarConfigDialog();

    void parseFile(const QString &fileName);
    quint8 getCCPConfigValue(quint32 ccp);
private slots:
    void on_buttonBox_accepted();

private:
    Ui::CarConfigDialog *ui;
    QMap<quint32, CarConfigItem*> m_configData;
    QString m_configFile = "config.ini";
    void generateUi();
    void updateConfigValue(int value);

    const QString iniCurrentIndex = "currentIndex";
    const QString iniArrayName = "Array";
    const QString iniInfoName = "Info";
    const QString iniValueName = "Value";
    const QString iniCCPName = "CCP";
    const QString iniItemName = "itemName";
};

#endif // CARCONFIGDIALOG_H
