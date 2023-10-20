/*
 * Copyright (c) 2014-2021 Alex Spataru <https://github.com/alex-spataru>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#include <QJsonValue>
#include <QJsonObject>
#include <QMessageBox>
#include <QApplication>
#include <QJsonDocument>
#include <QDesktopServices>

#include "updater.h"
#include "downloader.h"

Updater::Updater()
{
   m_url = "";
   m_downloaderEnabled = true;
//   m_mandatoryUpdate = false;

   m_downloader = new Downloader();
   m_manager = new QNetworkAccessManager();

#if defined Q_OS_WIN
//   m_platform = "windows";
#elif defined Q_OS_MAC
   m_platform = "osx";
#elif defined Q_OS_LINUX
   m_platform = "linux";
#elif defined Q_OS_ANDROID
   m_platform = "android";
#elif defined Q_OS_IOS
   m_platform = "ios";
#endif

//   setUserAgentString(QString("%1/%2 (Qt; QSimpleUpdater)").arg(qApp->applicationName(), qApp->applicationVersion()));

   connect(m_downloader, &Downloader::downloadFinished, this, &Updater::downloadFinished);
   connect(m_downloader, &Downloader::networkError, this, &Updater::networkReplayError);
   connect(m_manager, SIGNAL(finished(QNetworkReply *)), this, SLOT(onReply(QNetworkReply *)));
}

Updater::~Updater()
{
   delete m_downloader;
}

/**
 * Returns the URL of the update definitions file
 */
QString Updater::url() const
{
   return m_url;
}

/**
 * Returns the URL that the update definitions file wants us to open in
 * a web browser.
 *
 * \warning You should call \c checkForUpdates() before using this functio
 */
QString Updater::openUrl(const QString sectionName) const
{
   return updaterInfoMap[sectionName].openUrl;
}

/**
 * Returns the changelog defined by the update definitions file.
 * \warning You should call \c checkForUpdates() before using this function
 */
QString Updater::changelog(const QString sectionName) const
{
   return updaterInfoMap[sectionName].changelog;
}

/**
 * Returns the download URL defined by the update definitions file.
 * \warning You should call \c checkForUpdates() before using this function
 */
QString Updater::downloadUrl(const QString sectionName) const
{
   return updaterInfoMap[sectionName].downloadUrl;
}

/**
 * Returns the latest version defined by the update definitions file.
 * \warning You should call \c checkForUpdates() before using this function
 */
QString Updater::latestVersion(const QString sectionName) const
{
   return updaterInfoMap[sectionName].latestVersion;
}

bool Updater::notifyOnUpdate(const QString sectionName) const
{
   return m_notifyOnUpdateMap[sectionName];
}

NewProduct Updater::newProduct() const
{
    return newProductInfo;
}

/**
 * Returns \c true if there is an update available.
 * \warning You should call \c checkForUpdates() before using this function
 */
bool Updater::updateAvailable(const QString sectionName) const
{
   return m_updateAvailableMap[sectionName];
}

/**
 * Returns \c true if the integrated downloader is enabled.
 * \note If set to \c true, the \c Updater will open the downloader dialog if
 *       the user agrees to download the update.
 */
bool Updater::downloaderEnabled() const
{
   return m_downloaderEnabled;
}

/**
 * Downloads and interpets the update definitions file referenced by the
 * \c url() function.
 */
void Updater::checkForUpdates()
{
   QNetworkRequest request(url());
   qInfo()<<url();
   request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
   m_manager->get(request);
}

/**
 * Changes the \c url in which the \c Updater can find the update definitions
 * file.
 */
void Updater::setUrl(const QString &url)
{
   m_url = url;
}

/**
 * If \a notify is set to \c true, then the \c Updater will notify the user
 * when an update is available.
 */
void Updater::setNotifyOnUpdate(const QString sectionName, const bool notify)
{
   if (m_notifyOnUpdateMap.contains(sectionName))
        m_notifyOnUpdateMap[sectionName] = notify;
}

/**
 * If the \a enabled parameter is set to \c true, the \c Updater will open the
 * integrated downloader if the user agrees to install the update (if any)
 */
void Updater::setDownloaderEnabled(const bool enabled)
{
   m_downloaderEnabled = enabled;
}

/**
 * Called when the download of the update definitions file is finished.
 */
void Updater::onReply(QNetworkReply *reply)
{
   /* Check if we need to redirect */
   QUrl redirect = reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();
   if (!redirect.isEmpty())
   {
      setUrl(redirect.toString());
      checkForUpdates();
      return;
   }
   /* There was a network error */
   if (reply->error() != QNetworkReply::NoError)
   {
      for (auto elem:softWareType) {
          setUpdateAvailable(elem, false);
      }
      emit networkReplayError(true);
//      emit checkingFinished(url());
      return;
   }
   /* Try to create a JSON document from downloaded data */
   QJsonDocument document = QJsonDocument::fromJson(reply->readAll());
   /* JSON is invalid */
   if (document.isNull())
   {
      for (auto elem:softWareType) {
          setUpdateAvailable(elem, false);
      }
//      emit checkingFinished(url());
      return;
   }
   /* Get the platform information */
    for (auto elem:softWareType) {
        QJsonObject updates = document.object().value("updates").toObject();
        QJsonObject platform = updates.value("windows").toObject();
        QJsonObject section = platform.value(elem).toObject();
        /* Get update information */
        UpdaterInfo updaterInfo;
        updaterInfo.openUrl = section.value("open-url").toString();
        updaterInfo.changelog = section.value("changelog").toString();
        updaterInfo.downloadUrl = section.value("download-url").toString();
        updaterInfo.latestVersion = section.value("latest-version").toString();
        updaterInfo.rarSize = section.value("rar-size").toString();
        updaterInfoMap.insert(elem, updaterInfo);
    }

    QJsonObject updates = document.object().value("updates").toObject();
    QJsonObject platform = updates.value("windows").toObject();
    QJsonObject section = platform.value("NewProduct").toObject();
    newProductInfo.openUrl = section.value("open-url").toString();
    newProductInfo.version = section.value("lastest-version").toString();
    newProductInfo.pictureUrl = section.value("picture-url").toString();
    newProductInfo.pictureSize = section.value("picture-size").toString();
    newProductInfo.introductionUrl = section.value("introduction-url").toString();
    newProductInfo.introductionSize = section.value("introduction-size").toString();

   emit networkReplayError(false);
   emit checkingFinished(url());
}

/**
 * Prompts the user based on the value of the \a available parameter and the
 * settings of this instance of the \c Updater class.
 */
void Updater::setUpdateAvailable(const QString sectionName, const bool available)
{
   m_updateAvailableMap[sectionName] = available;
}

void Updater::downLoad(const QString sectionName)
{
    if (updateAvailable(sectionName) && downloaderEnabled())
    {
        m_downloader->setUrlId(url());
        m_downloader->setFileName(sectionName + ".rar");
        m_downloader->startDownload(QUrl(downloadUrl(sectionName)), updaterInfoMap[sectionName].rarSize);
    }

    if (sectionName == "NewProductPicture") {
        m_downloader->setUrlId(url());
        m_downloader->setFileName("newProduct.png");
        m_downloader->startDownload(QUrl(newProductInfo.pictureUrl), newProductInfo.pictureSize);
    } else if (sectionName == "NewProductIntroduction") {
        m_downloader->setUrlId(url());
        m_downloader->setFileName("newProduct.txt");
        m_downloader->startDownload(QUrl(newProductInfo.introductionUrl), newProductInfo.introductionSize);
    }
}


void Updater::checkOnline(const QString sectionName) {
    m_downloadSectionName = sectionName;
    m_checkOnlineManager = new QNetworkAccessManager;
    connect(m_checkOnlineManager, &QNetworkAccessManager::finished, this, &Updater::startDownload);
    QNetworkRequest request(url());
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    m_checkOnlineManager->get(request);
}

void Updater::startDownload(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        QMessageBox::information(nullptr, "Information", "Network Error");
    } else {
        downLoad(m_downloadSectionName);
    }
}

void Updater::setDownloadSectionName(const QString &newDownloadSectionName)
{
    m_downloadSectionName = newDownloadSectionName;
}

/**
 * Compares the two version strings (\a x and \a y).
 *     - If \a x is greater than \y, this function returns \c true.
 *     - If \a y is greater than \x, this function returns \c false.
 *     - If both versions are the same, this function returns \c false.
 */

#if QSU_INCLUDE_MOC
#   include "moc_Updater.cpp"
#endif
