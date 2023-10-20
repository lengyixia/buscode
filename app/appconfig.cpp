#include "appconfig.h"

#include <QDir>
#include <QSettings>
#include <QDebug>
/// @date: 2023.08.30 change by name
/// @brief:
AppConfig::AppConfig(QObject *parent) : QObject(parent)
{
    readConfig();
}

AppConfig::~AppConfig()
{
    writeConfig();
}

void AppConfig::writeConfig()
{
    QSettings settings(m_company, m_appName);
    settings.beginGroup("UDS");
    settings.setValue("CDD_FILE_PATH", m_cddFilePath);
    settings.setValue("PROJECT_CONFIG_PATH", m_projectConfigPath);
    settings.setValue("SECACCFUNCBLOCK_SCRIPT_PATH", m_secAccFuncBlockScriptPath);
    settings.setValue("LOG_FILE_PATH", m_logFilePath);
    settings.setValue("DBC_FILE_PATH", m_dbcFilePath);
    settings.setValue("LDF_FILE_PATH", m_ldfFilePath);
    settings.setValue("FIBEX_FILE_PATH", m_fibexFilePath);
    settings.setValue("DOWNLOAD_FUNCBLOCK_FILE_PATH", m_downloadfuncBlockFilePath);
    settings.endGroup();
    settings.beginGroup("BusInsight");
    settings.setValue("NewProductPicturePath", m_newProductPicturePath);
    settings.setValue("NewProductIntroductionPath", m_newProductIntroductionPath);
    settings.setValue("NewProductVersion", m_newProductionVersion);
    settings.setValue("BusInsightNewVersion", m_busInsightVersion);
    settings.setValue("SetUpPath", m_setupPath);
    settings.endGroup();
    settings.beginGroup("WizbusVersion");
    settings.setValue("5242", m_5242Version);
    settings.setValue("5252", m_5252Version);
    settings.setValue("5262", m_5262Version);
    settings.setValue("5884", m_5884Version);
    settings.setValue("5612", m_5612Version);
    settings.endGroup();
    settings.beginGroup("PYTHON");
    settings.setValue("PYTHON_FILE_PATH", m_pythonFilePath);
    settings.setValue("IMPORT_FILE_PATH", m_importFilePath);
    settings.endGroup();
}

void AppConfig::readConfig()
{
    QSettings settings(m_company, m_appName);
    settings.beginGroup("UDS");
    m_cddFilePath = settings.value("CDD_FILE_PATH", QDir::currentPath()).toString();
    m_projectConfigPath = settings.value("PROJECT_CONFIG_PATH", QDir::currentPath()).toString();
    m_secAccFuncBlockScriptPath = settings.value("SECACCFUNCBLOCK_SCRIPT_PATH", QDir::currentPath()).toString();
    m_logFilePath = settings.value("LOG_FILE_PATH", QDir::homePath()).toString();
    m_dbcFilePath = settings.value("DBC_FILE_PATH", QDir::currentPath()).toString();
    m_ldfFilePath = settings.value("LDF_FILE_PATH", QDir::currentPath()).toString();
    m_fibexFilePath = settings.value("FIBEX_FILE_PATH", QDir::currentPath()).toString();
    m_downloadfuncBlockFilePath = settings.value("DOWNLOAD_FUNCBLOCK_FILE_PATH", QDir::currentPath()).toString();
    settings.endGroup();
    settings.beginGroup("BusInsight");
    m_newProductPicturePath = settings.value("NewProductPicturePath").toString();
    m_newProductIntroductionPath = settings.value("NewProductIntroductionPath").toString();
    m_newProductionVersion = settings.value("NewProductVersion").toString();
    m_busInsightVersion = settings.value("BusInsightNewVersion").toString();
    m_setupPath = settings.value("SetUpPath").toString();
    settings.endGroup();
    settings.beginGroup("WizbusVersion");
    m_5242Version = settings.value("5242").toString();
    m_5252Version = settings.value("5252").toString();
    m_5262Version = settings.value("5262").toString();
    m_5884Version = settings.value("5884").toString();
    m_5612Version = settings.value("5612").toString();
    settings.endGroup();
    settings.beginGroup("PYTHON");
    m_pythonFilePath = settings.value("PYTHON_FILE_PATH", QDir::currentPath()).toString();
    m_importFilePath = settings.value("IMPORT_FILE_PATH", QDir::currentPath()).toString();
    settings.endGroup();
}
