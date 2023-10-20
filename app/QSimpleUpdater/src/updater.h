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

#ifndef _QSIMPLEUPDATER_UPDATER_H
#define _QSIMPLEUPDATER_UPDATER_H

#include <QUrl>
#include <QObject>
#include <QNetworkReply>
#include <QNetworkAccessManager>

#include "QSimpleUpdater.h"

class Downloader;

const QStringList softWareType {
            "BusInsight",
            "WIZBUS-5242",
            "WIZBUS-5252",
            "WIZBUS-5262",
            "WIZBUS-5884",
            "WIZBUS-5612"
};

struct UpdaterInfo
{
    QString openUrl;
    QString changelog;
    QString downloadUrl;
    QString latestVersion;
    QString rarSize;
};

struct NewProduct
{
    QString openUrl;
    QString version;
    QString pictureUrl;
    QString pictureSize;
    QString introductionUrl;
    QString introductionSize;
};

/**
 * \brief Downloads and interprests the update definition file
 */
class QSU_DECL Updater : public QObject
{
   Q_OBJECT

signals:
   void checkingFinished(const QString &url);
   void downloadFinished(const QString &url, const QString &filepath);
   void appcastDownloaded(const QString &url, const QByteArray &data);
   void networkReplayError(bool);
//   void newVersionAvailable(const QString &sectionName);

public:
   Updater();
   ~Updater();

   QString url() const;
   QString openUrl(const QString) const;
   QString changelog(const QString) const;
   QString downloadUrl(const QString) const;
   QString latestVersion(const QString) const;
   NewProduct newProduct() const;
   bool notifyOnUpdate(const QString sectionName) const;
   bool updateAvailable(const QString sectionName) const;
   bool downloaderEnabled() const;
   void downLoad(const QString sectionName);
   void checkOnline(const QString sectionName);

   void setDownloadSectionName(const QString &newDownloadSectionName);

public slots:
   void checkForUpdates();
   void setUrl(const QString &url);
   void setDownloaderEnabled(const bool enabled);
   void setUpdateAvailable(const QString sectionName, const bool available);
   void setNotifyOnUpdate(const QString sectionName, const bool notify);

private slots:
   void onReply(QNetworkReply *reply);
   void startDownload(QNetworkReply *reply);

private:
   bool compare(const QString &x, const QString &y);

private:
   QString m_url;
   QString m_userAgentString;
   QMap<QString, bool> m_notifyOnUpdateMap;
//   bool m_notifyOnFinish;
   QMap<QString, bool> m_updateAvailableMap;
   bool m_downloaderEnabled;
//   bool m_mandatoryUpdate;
   NewProduct newProductInfo;


   QMap<QString, UpdaterInfo> updaterInfoMap;
   Downloader *m_downloader;
   QNetworkAccessManager *m_manager;
   QNetworkAccessManager *m_checkOnlineManager;
   QString m_downloadSectionName;
};

#endif
