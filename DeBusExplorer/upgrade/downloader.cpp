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

#include <QDir>
#include <QFile>
#include <QProcess>
#include <QDateTime>
//#include <QNetworkReply>
#include <QMessageBox>
#include <QDesktopServices>
#include <QNetworkAccessManager>
#include <QTimer>

#include <math.h>

#include "downloader.h"
#include "globalconstants.h"

static const QString PARTIAL_DOWN(".part");

Downloader::Downloader(QWidget *parent)
   : QWidget(parent)
{
   m_ui = new Ui::Downloader;
   m_ui->setupUi(this);

   /* Initialize private members */
   m_manager = new QNetworkAccessManager();

   /* Initialize internal values */
   m_url = "";
   m_fileName = "";
   m_startTime = 0;
//   m_useCustomProcedures = false;
//   m_mandatoryUpdate = false;

   /* Set download directory */
   m_downloadDir.setPath(QDir::homePath() + Constants::APP_CONFIG_PATH);

   /* Make the window look like a modal dialog */
   setWindowIcon(QIcon());
   setWindowFlags(Qt::Dialog | Qt::CustomizeWindowHint | Qt::WindowTitleHint);

   /* Configure the appearance and behavior of the buttons */
   m_ui->openButton->setEnabled(false);
   m_ui->openButton->setVisible(false);
   connect(m_ui->stopButton, SIGNAL(clicked()), this, SLOT(cancelDownload()));
//   connect(m_ui->openButton, SIGNAL(clicked()), this, SLOT(installUpdate()));

   /* Resize to fit */
   setFixedSize(minimumSizeHint());
}

Downloader::~Downloader()
{
   delete m_ui;
   delete m_reply;
   delete m_manager;
}

/**
 * Returns \c true if the updater shall not intervene when the download has
 * finished (you can use the \c QSimpleUpdater signals to know when the
 * download is completed).
 */
//bool Downloader::useCustomInstallProcedures() const
//{
//   return m_useCustomProcedures;
//}

/**
 * Changes the URL, which is used to indentify the downloader dialog
 * with an \c Updater instance
 *
 * \note the \a url parameter is not the download URL, it is the URL of
 *       the AppCast file
 */
void Downloader::setUrlId(const QString &url)
{
   m_url = url;
}

/**
 * Begins downloading the file at the given \a url
 */
void Downloader::startDownload(const QUrl &url, QString rarSize)
{
   /* Reset UI */
   m_rarSize = rarSize;
   qInfo()<<"size:"<<rarSize;
   m_ui->progressBar->setValue(0);
   m_ui->stopButton->setText(tr("Stop"));
   m_ui->downloadLabel->setText(tr("Downloading updates"));
   m_ui->timeLabel->setText(tr("Time remaining") + ": " + tr("unknown"));
   /* Configure the network request */
   QNetworkRequest request(url);
   request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
   if (!m_userAgentString.isEmpty())
      request.setRawHeader("User-Agent", m_userAgentString.toUtf8());

   /* Start download */
   file.setFileName(m_downloadDir.filePath(m_fileName + PARTIAL_DOWN));
   qInfo()<<m_fileName + PARTIAL_DOWN;
   qInfo()<<file.fileName();
   if (!file.open(QIODevice::WriteOnly | QIODevice::Append)) {
       return;
   }
   qInfo()<<"文件打开成功"<<file.fileName();
   /* Remove old downloads */
   QFile::remove(m_downloadDir.filePath(m_fileName));
   QFile::remove(m_downloadDir.filePath(m_fileName + PARTIAL_DOWN));

   m_reply = m_manager->get(request);
   qInfo()<<m_reply->url().toString();
   m_startTime = QDateTime::currentDateTime().toSecsSinceEpoch();

   //delete the old directory
   QDir dir(m_downloadDir.path() + "/" + m_fileName.split('.').at(0));
   if (dir.exists())
       dir.removeRecursively();
   /* Update UI when download progress changes or download finishes */
   connect(m_reply, &QNetworkReply::readyRead, this, &Downloader::saveFile);
   connect(m_reply, &QNetworkReply::downloadProgress, this, &Downloader::updateProgress);
   connect(m_reply, &QNetworkReply::finished, this, &Downloader::handleDownloadFinished);
//   QTimer::singleShot(5000, this, [=]{
//       if (m_receivedSize == 0) {
//           hide();
//           m_reply->abort();
//       }
//   });
   if (!m_fileName.contains("newProduct", Qt::CaseInsensitive)) {
       if (m_reply->error() == QNetworkReply::NoError)
            showNormal();
   }
}

/**
 * Changes the name of the downloaded file
 */
void Downloader::setFileName(const QString &file)
{
   m_fileName = file;

   if (m_fileName.isEmpty())
      return;
}

/**
 * Changes the user-agent string used to communicate with the remote HTTP server
 */
void Downloader::setUserAgentString(const QString &agent)
{
   m_userAgentString = agent;
}

void Downloader::finished()
{
   /* Rename file */
   file.close();
   QFile::rename(m_downloadDir.filePath(m_fileName + PARTIAL_DOWN), m_downloadDir.filePath(m_fileName));
   qInfo()<<"文件下载成功";
   /* Notify application */
   emit downloadFinished(m_url, m_downloadDir.filePath(m_fileName));

}

/**
 * Opens the downloaded file.
 * \note If the downloaded file is not found, then the function will alert the
 *       user about the error.
 */
void Downloader::openDownload()
{
   if (!m_fileName.isEmpty())
      QDesktopServices::openUrl(QUrl::fromLocalFile(m_downloadDir.filePath(m_fileName)));

   else
   {
      QMessageBox::critical(this, tr("Error"), tr("Cannot find downloaded update!"), QMessageBox::Close);
   }
}

/**
 * Instructs the OS to open the downloaded file.
 *
 * \note If \c useCustomInstallProcedures() returns \c true, the function will
 *       not instruct the OS to open the downloaded file. You can use the
 *       signals fired by the \c QSimpleUpdater to install the update with your
 *       own implementations/code.
 */
void Downloader::installUpdate()
{
   /* Update labels */
   m_ui->stopButton->setText(tr("Close"));
   m_ui->downloadLabel->setText(tr("Download complete!"));
   m_ui->timeLabel->setText(tr("The installer will open separately") + "...");

   /* Ask the user to install the download */
   QMessageBox box;
   box.setIcon(QMessageBox::Question);
   box.setDefaultButton(QMessageBox::Ok);
   box.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
   box.setInformativeText(tr("Click \"OK\" to begin installing the update"));

   QString text = tr("In order to install the update, you may need to "
                     "quit the application.");

   box.setText("<h3>" + text + "</h3>");
   openDownload();
}

/**
 * Prompts the user if he/she wants to cancel the download and cancels the
 * download if the user agrees to do that.
 */
void Downloader::cancelDownload()
{
    if (!m_reply->isFinished())
    {
        QMessageBox box;
        box.setWindowTitle(tr("Updater"));
        box.setIcon(QMessageBox::Question);
        box.setStandardButtons(QMessageBox::Yes | QMessageBox::No);

        QString text = tr("Are you sure you want to cancel the download?");
        //      if (m_mandatoryUpdate)
        //      {
        //         text = tr("Are you sure you want to cancel the download? This is a mandatory update, exiting now will close "
        //                   "the application");
        //      }
        box.setText(text);

        if (box.exec() == QMessageBox::Yes)
        {
            hide();
            m_reply->abort();
            delete m_reply;
            file.close();
            file.remove();
        }
    }
}
/**
 * Writes the downloaded data to the disk
 */
void Downloader::saveFile()
{
   /* Save downloaded data to disk */
   while(!m_reply->atEnd()) {
       qInfo()<<file.size()<<"正在下载";
        file.write(m_reply->readAll());
   }
}

/**
 * Calculates the appropiate size units (bytes, KB or MB) for the received
 * data and the total download size. Then, this function proceeds to update the
 * dialog controls/UI.
 */
void Downloader::calculateSizes(qint64 received, qint64 total)
{
   QString totalSize;
   QString receivedSize;

   if (total < 1024)
      totalSize = tr("%1 bytes").arg(total);

   else if (total < 1048576)
      totalSize = tr("%1 KB").arg(round(total / 1024));

   else
      totalSize = tr("%1 MB").arg(round(total / 1048576));

   if (received < 1024)
      receivedSize = tr("%1 bytes").arg(received);

   else if (received < 1048576)
      receivedSize = tr("%1 KB").arg(received / 1024);

   else
      receivedSize = tr("%1 MB").arg(received / 1048576);

   m_ui->downloadLabel->setText(tr("Downloading updates") + " (" + receivedSize + " " + tr("of") + " " + totalSize
                                + ")");
}

/**
 * Uses the \a received and \a total parameters to get the download progress
 * and update the progressbar value on the dialog.
 */
void Downloader::updateProgress(qint64 received, qint64 total)
{
    Q_UNUSED(total);
    m_receivedSize = received;
    long long totalSize = m_rarSize.toLongLong();
    m_ui->progressBar->setMinimum(0);
    m_ui->progressBar->setMaximum(100);
    m_ui->progressBar->setValue((received * 100) / totalSize);
    calculateSizes(received, totalSize);
    calculateTimeRemaining(received, totalSize);
}

/**
 * Uses two time samples (from the current time and a previous sample) to
 * calculate how many bytes have been downloaded.
 *
 * Then, this function proceeds to calculate the appropiate units of time
 * (hours, minutes or seconds) and constructs a user-friendly string, which
 * is displayed in the dialog.
 */
void Downloader::calculateTimeRemaining(qint64 received, qint64 total)
{
   uint difference = QDateTime::currentSecsSinceEpoch() - m_startTime;

   if (difference > 0)
   {
      QString timeString;
      qreal timeRemaining = (total - received) / (received / difference);

      if (timeRemaining > 7200)
      {
         timeRemaining /= 3600;
         int hours = int(timeRemaining + 0.5);

         if (hours > 1)
            timeString = tr("about %1 hours").arg(hours);
         else
            timeString = tr("about one hour");
      }

      else if (timeRemaining > 60)
      {
         timeRemaining /= 60;
         int minutes = int(timeRemaining + 0.5);

         if (minutes > 1)
            timeString = tr("%1 minutes").arg(minutes);
         else
            timeString = tr("1 minute");
      }

      else if (timeRemaining <= 60)
      {
         int seconds = int(timeRemaining + 0.5);

         if (seconds > 1)
            timeString = tr("%1 seconds").arg(seconds);
         else
            timeString = tr("1 second");
      }

      m_ui->timeLabel->setText(tr("Time remaining") + ": " + timeString);
   }
}

/**
 * Rounds the given \a input to two decimal places
 */
qreal Downloader::round(const qreal &input)
{
   return static_cast<qreal>(roundf(static_cast<float>(input) * 100) / 100);
}

QString Downloader::downloadDir() const
{
   return m_downloadDir.absolutePath();
}

void Downloader::setDownloadDir(const QString &downloadDir)
{
   if (m_downloadDir.absolutePath() != downloadDir)
      m_downloadDir.setPath(downloadDir);
}

void Downloader::handleDownloadFinished()
{
    if (m_reply->error() != QNetworkReply::NoError) {
        m_reply->abort();
        delete m_reply;
        m_reply = nullptr;
        return;
    }
    m_reply->close();
    delete m_reply;
    m_reply = nullptr;
    setVisible(false);
    if (m_receivedSize >= m_rarSize.toULongLong()) {
        this->finished();
    }
}


#if QSU_INCLUDE_MOC
#   include "moc_Downloader.cpp"
#endif
