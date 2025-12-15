#ifndef APPCONFIG_H
#define APPCONFIG_H

#include <QObject>
/// @date: 2023.08.30 change by name
/// @brief:
class AppConfig : public QObject
{
    Q_OBJECT
public:
    explicit AppConfig(QObject *parent = nullptr);
    ~AppConfig();
    QString m_cddFilePath;
    QString m_projectConfigPath;
    QString m_secAccFuncBlockScriptPath;
    QString m_logFilePath;
    QString m_dbcFilePath;
    QString m_ldfFilePath;
    QString m_fibexFilePath;
    QString m_downloadfuncBlockFilePath;
    //python
    QString m_pythonFilePath;
    QString m_importFilePath;
    //update
    QString m_newProductPicturePath;
    QString m_newProductIntroductionPath;
    QString m_newProductionVersion;
    QString m_busInsightVersion;
    QString m_5242Version;
    QString m_5252Version;
    QString m_5262Version;
    QString m_5884Version;
    QString m_5612Version;
    QString m_setupPath;

    void writeConfig();
signals:

private:
    void readConfig();

    const QString m_company = "Dingyu";
    const QString m_appName = "DeBusExplorer";
};

#endif // APPCONFIG_H
