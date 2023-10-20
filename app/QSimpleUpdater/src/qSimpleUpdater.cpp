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

#include "updater.h"
#include "qSimpleUpdater.h"

static QList<QString> URLS;
static QList<Updater *> UPDATERS;

QSimpleUpdater::~QSimpleUpdater()
{
   URLS.clear();

   foreach (Updater *updater, UPDATERS)
      updater->deleteLater();

   UPDATERS.clear();
}

/**
 * Returns the only instance of the class
 */
QSimpleUpdater *QSimpleUpdater::getInstance()
{
   static QSimpleUpdater updater;
   return &updater;
}

/**
 * Returns \c true if the \c Updater instance registered with the given \a url
 * shall notify the user when an update is available.
 *
 * \note If an \c Updater instance registered with the given \a url is not
 *       found, that \c Updater instance will be initialized automatically
 */
bool QSimpleUpdater::getNotifyOnUpdate(const QString &url, const QString sectionName) const
{
   return getUpdater(url)->notifyOnUpdate(sectionName);
}

/**
 * Returns \c true if the \c Updater instance registered with the given \a url
 * has an update available.
 *
 * \warning You should call \c checkForUpdates() before using this function
 * \note If an \c Updater instance registered with the given \a url is not
 *       found, that \c Updater instance will be initialized automatically
 */
bool QSimpleUpdater::getUpdateAvailable(const QString &url, const QString sectionName) const
{
   return getUpdater(url)->updateAvailable(sectionName);
}

/**
 * Returns \c true if the \c Updater instance registered with the given \a url
 * has the integrated downloader enabled.
 *
 * \note If an \c Updater instance registered with the given \a url is not
 *       found, that \c Updater instance will be initialized automatically
 */
bool QSimpleUpdater::getDownloaderEnabled(const QString &url) const
{
   return getUpdater(url)->downloaderEnabled();
}


NewProduct QSimpleUpdater::getNewProduct(const QString &url) const
{
    return getUpdater(url)->newProduct();
}
/**
 * Returns the URL to open in a web browser of the \c Updater instance
 * registered with the given \a url.
 *
 * \note If the module name is empty, then the \c Updater will use the
 *       application name as its module name.
 * \note If an \c Updater instance registered with the given \a url is not
 *       found, that \c Updater instance will be initialized automatically
 */
QString QSimpleUpdater::getOpenUrl(const QString &url, const QString sectionName) const
{
   return getUpdater(url)->openUrl(sectionName);
}

/**
 * Returns the changelog of the \c Updater instance registered with the given
 * \a url.
 *
 * \warning You should call \c checkForUpdates() before using this function
 * \note If an \c Updater instance registered with the given \a url is not
 *       found, that \c Updater instance will be initialized automatically
 */
QString QSimpleUpdater::getChangelog(const QString &url, const QString sectionName) const
{
   return getUpdater(url)->changelog(sectionName);
}

/**
 * Returns the download URL of the \c Updater instance registered with the given
 * \a url.
 *
 * \warning You should call \c checkForUpdates() before using this function
 * \note If an \c Updater instance registered with the given \a url is not
 *       found, that \c Updater instance will be initialized automatically
 */
QString QSimpleUpdater::getDownloadUrl(const QString &url, const QString sectionName) const
{
   return getUpdater(url)->downloadUrl(sectionName);
}

/**
 * Returns the remote module version of the \c Updater instance registered with
 * the given \a url.
 *
 * \warning You should call \c checkForUpdates() before using this function
 * \note If an \c Updater instance registered with the given \a url is not
 *       found, that \c Updater instance will be initialized automatically
 */
QString QSimpleUpdater::getLatestVersion(const QString &url, const QString sectionName) const
{
   return getUpdater(url)->latestVersion(sectionName);
}

/**
 * Instructs the \c Updater instance with the registered \c url to download and
 * interpret the update definitions file.
 *
 * \note If an \c Updater instance registered with the given \a url is not
 *       found, that \c Updater instance will be initialized automatically
 */
void QSimpleUpdater::checkForUpdates(const QString &url)
{
   getUpdater(url)->checkForUpdates();
}

/**
 * If \a notify is set to \c true, then the \c Updater instance registered with
 * the given \a url will notify the user when an update is available.
 *
 * \note If an \c Updater instance registered with the given \a url is not
 *       found, that \c Updater instance will be initialized automatically
 */
void QSimpleUpdater::setNotifyOnUpdate(const QString &url, const QString sectionName, const bool notify)
{
   getUpdater(url)->setNotifyOnUpdate(sectionName, notify);
}

void QSimpleUpdater::setUpdateAvailable(const QString &url,  const QString sectionName, const bool available)
{
    getUpdater(url)->setUpdateAvailable(sectionName, available);
}

/**
 * If the \a enabled parameter is set to \c true, the \c Updater instance
 * registered with the given \a url will open the integrated downloader
 * if the user agrees to install the update (if any).
 *
 * \note If an \c Updater instance registered with the given \a url is not
 *       found, that \c Updater instance will be initialized automatically
 */

void QSimpleUpdater::setDownloaderEnabled(const QString &url, const bool enabled)
{
   getUpdater(url)->setDownloaderEnabled(enabled);
}

/**
 * Returns the \c Updater instance registered with the given \a url.
 *
 * If an \c Updater instance registered with teh given \a url does not exist,
 * this function will create it and configure it automatically.
 */
Updater *QSimpleUpdater::getUpdater(const QString &url) const
{
   if (!URLS.contains(url))
   {
      Updater *updater = new Updater;
      updater->setUrl(url);

      URLS.append(url);
      UPDATERS.append(updater);

      connect(updater, SIGNAL(checkingFinished(QString)), this, SIGNAL(checkingFinished(QString)));
      connect(updater, &Updater::downloadFinished, this, &QSimpleUpdater::downloadFinished);
      connect(updater, SIGNAL(appcastDownloaded(QString, QByteArray)), this,
              SIGNAL(appcastDownloaded(QString, QByteArray)));
      connect(updater, &Updater::networkReplayError, this, &QSimpleUpdater::networkReplyError);
   }

   return UPDATERS.at(URLS.indexOf(url));
}

void QSimpleUpdater::startDownload(const QString &url, const QString sectionName)
{
    getUpdater(url)->checkOnline(sectionName);
}

#if QSU_INCLUDE_MOC
#   include "moc_QSimpleUpdater.cpp"
#endif
