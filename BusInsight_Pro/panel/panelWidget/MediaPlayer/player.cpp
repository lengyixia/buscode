/****************************************************************************
**
** Copyright (C) 2017 The Qt Company Ltd.
** Contact: https://www.qt.io/licensing/
**
** This file is part of the examples of the Qt Toolkit.
**
** $QT_BEGIN_LICENSE:BSD$
** Commercial License Usage
** Licensees holding valid commercial Qt licenses may use this file in
** accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and The Qt Company. For licensing terms
** and conditions see https://www.qt.io/terms-conditions. For further
** information use the contact form at https://www.qt.io/contact-us.
**
** BSD License Usage
** Alternatively, you may use this file under the terms of the BSD license
** as follows:
**
** "Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are
** met:
**   * Redistributions of source code must retain the above copyright
**     notice, this list of conditions and the following disclaimer.
**   * Redistributions in binary form must reproduce the above copyright
**     notice, this list of conditions and the following disclaimer in
**     the documentation and/or other materials provided with the
**     distribution.
**   * Neither the name of The Qt Company Ltd nor the names of its
**     contributors may be used to endorse or promote products derived
**     from this software without specific prior written permission.
**
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
** "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
** LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
** A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
** OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
** DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
** THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
** OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE."
**
** $QT_END_LICENSE$
**
****************************************************************************/

#include "player.h"
#include "playercontrols.h"
#include "playlistmodel.h"
#include "histogramwidget.h"
#include "videowidget.h"
#include"lasaLog.h"
#include"panelsiganaldisplaydialog.h"
#include <QMediaService>
#include <QMediaPlaylist>
#include <QVideoProbe>
#include <QAudioProbe>
#include <QMediaMetaData>
#include <QtWidgets>

int Player::sm_widgetCount=-1;

Player::Player(QWidget *parent)
    : PanelWidgetBase(parent)
{

    m_set = new QSettings{"init.ini", QSettings::IniFormat};
    m_path = m_set->value("path",QDir::currentPath()).toString();

    m_player = new QMediaPlayer(this);
    m_player->setAudioRole(QAudio::VideoRole);

    m_playlist = new QMediaPlaylist(this);
    m_player->setPlaylist(m_playlist);

    connect(m_player, &QMediaPlayer::durationChanged, this, &Player::durationChanged);
    connect(m_player, &QMediaPlayer::positionChanged, this, &Player::positionChanged);
    connect(m_player, QOverload<>::of(&QMediaPlayer::metaDataChanged), this, &Player::metaDataChanged);
    connect(m_playlist, &QMediaPlaylist::currentIndexChanged, this, &Player::playlistPositionChanged);
    connect(m_player, &QMediaPlayer::mediaStatusChanged, this, &Player::statusChanged);
    connect(m_player, &QMediaPlayer::bufferStatusChanged, this, &Player::bufferingProgress);
    connect(m_player, &QMediaPlayer::videoAvailableChanged, this, &Player::videoAvailableChanged);
    connect(m_player, QOverload<QMediaPlayer::Error>::of(&QMediaPlayer::error), this, &Player::displayErrorMessage);
    connect(m_player, &QMediaPlayer::stateChanged, this, &Player::stateChanged);

    m_videoWidget = new VideoWidget(this);
    m_player->setVideoOutput(m_videoWidget);

    m_playlistModel = new PlaylistModel(this);
    m_playlistModel->setPlaylist(m_playlist);
    m_playlistView = new QListView(this);
    m_playlistView->setModel(m_playlistModel);
    m_playlistView->setCurrentIndex(m_playlistModel->index(m_playlist->currentIndex(), 0));
    connect(m_playlistView, &QAbstractItemView::activated, this, &Player::jump);

    m_slider = new QSlider(Qt::Horizontal, this);

    m_slider->setRange(0, m_player->duration() / 1000);
    m_slider->setStyle(style());

    m_labelDuration = new QLabel(this);
    connect(m_slider, &QSlider::sliderMoved, this, &Player::seek);

    m_labelHistogram = new QLabel(this);
    m_labelHistogram->setText("Histogram:");
    m_labelHistogram->hide();
    m_videoHistogram = new HistogramWidget(this);
    m_audioHistogram = new HistogramWidget(this);
    QHBoxLayout *histogramLayout = new QHBoxLayout;
    histogramLayout->addWidget(m_labelHistogram);
    histogramLayout->addWidget(m_videoHistogram, 1);
    histogramLayout->addWidget(m_audioHistogram, 2);
    m_videoHistogram->hide();
    m_audioHistogram->hide();

    m_videoProbe = new QVideoProbe(this);
    connect(m_videoProbe, &QVideoProbe::videoFrameProbed, m_videoHistogram, &HistogramWidget::processFrame);
    m_videoProbe->setSource(m_player);

    m_audioProbe = new QAudioProbe(this);
    connect(m_audioProbe, &QAudioProbe::audioBufferProbed, m_audioHistogram, &HistogramWidget::processBuffer);
    m_audioProbe->setSource(m_player);

    QPushButton *openButton = new QPushButton(tr("Media File"), this);

    connect(openButton, &QPushButton::clicked, this, &Player::open);

    controls = new PlayerControls(this);
    controls->setState(m_player->state());
    //controls->setVolume(m_player->volume());
    controls->setMuted(controls->isMuted());

    connect(controls, &PlayerControls::play, m_player, &QMediaPlayer::play);
    connect(controls, &PlayerControls::pause, m_player, &QMediaPlayer::pause);
    connect(controls, &PlayerControls::stop, m_player, &QMediaPlayer::stop);
    connect(controls, &PlayerControls::next, m_playlist, &QMediaPlaylist::next);
    connect(controls, &PlayerControls::previous, this, &Player::previousClicked);
    connect(controls, &PlayerControls::changeVolume, this, &Player::setVolume);
    connect(controls, &PlayerControls::changeMuting, m_player, &QMediaPlayer::setMuted);
    connect(controls, &PlayerControls::changeRate, m_player, &QMediaPlayer::setPlaybackRate);
    connect(controls, &PlayerControls::stop, m_videoWidget, QOverload<>::of(&QVideoWidget::update));

    connect(m_player, &QMediaPlayer::stateChanged, controls, &PlayerControls::setState);
    //connect(m_player, &QMediaPlayer::volumeChanged, controls, &PlayerControls::setVolume);
    connect(m_player, &QMediaPlayer::mutedChanged, controls, &PlayerControls::setMuted);

    m_fullScreenButton = new QPushButton(tr("FullScreen"), this);
    m_fullScreenButton->setCheckable(true);
    m_fullScreenButton->hide();

    m_colorButton = new QPushButton(tr("Color Options..."), this);
    m_colorButton->setEnabled(false);
    connect(m_colorButton, &QPushButton::clicked, this, &Player::showColorDialog);
    m_colorButton->hide();

    QBoxLayout *displayLayout = new QHBoxLayout;
    displayLayout->addWidget(m_videoWidget,3);
    QBoxLayout *listLayout = new QVBoxLayout;
    listLayout->addWidget(openButton);
    listLayout->addWidget(m_playlistView);
    displayLayout->addLayout(listLayout, 1);

    QBoxLayout *controlLayout = new QHBoxLayout;
    controlLayout->setContentsMargins(2, 2, 2, 2);

    controlLayout->addWidget(controls,1);
//    controlLayout->addWidget(openButton,0);
    controlLayout->setSpacing(3);
    // controlLayout->addWidget(m_fullScreenButton);
    //controlLayout->addWidget(m_colorButton);

    QBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(&m_labelText,0);
    m_labelText.setContentsMargins(0,0,0,1);
    layout->addLayout(displayLayout);
    QHBoxLayout *hLayout = new QHBoxLayout;
    hLayout->addWidget(m_slider,1);
    hLayout->addWidget(m_labelDuration,0);
    hLayout->setSpacing(3);
    layout->addLayout(hLayout);
    layout->addLayout(controlLayout);
    //layout->addLayout(histogramLayout);
    layout->setSpacing(0);
    layout->setContentsMargins(4,4,4,4);

    setLayout(layout);
    m_labelText.setCursor(Qt::ArrowCursor);
    controls->setCursor(Qt::ArrowCursor);
    openButton->setCursor(Qt::ArrowCursor);
    m_slider->setCursor(Qt::ArrowCursor);
    m_labelDuration->setCursor(Qt::ArrowCursor);
    m_videoWidget->setCursor(Qt::ArrowCursor);
    m_playlistView->setCursor(Qt::ArrowCursor);

    if (!isPlayerAvailable())
    {
        QMessageBox::warning(this, tr("Service not available"),
                             tr("The QMediaPlayer object does not have a valid service.\n"\
                                "Please check the media service plugins are installed."));

        controls->setEnabled(false);
        m_playlistView->setEnabled(false);
        openButton->setEnabled(false);
        m_colorButton->setEnabled(false);
        m_fullScreenButton->setEnabled(false);
    }

    metaDataChanged();

    ++sm_widgetCount;
    auto name=tr("MediaPlayer")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setTextFont(QFont("等线", 12));

    setModuleType(ItemType::MediaPlayer,signalType::signalAll,component::Display);
    m_enterBorderWidth=1;
    m_leaveBorderWidth=1;
    setMinimumWidth(50);
    setMinimumHeight(50);
    setWidth(330);
    setHeight(200);

}

Player::~Player()
{
    m_set->setValue("path",m_path);
    delete m_set;
}

bool Player::isPlayerAvailable() const
{
    return m_player->isAvailable();
}

void Player::open()
{
    //    QFileDialog fileDialog(this);
    //    fileDialog.setAcceptMode(QFileDialog::AcceptOpen);
    //    fileDialog.setWindowTitle(tr("Open Files"));
    //    QStringList supportedMimeTypes = m_player->supportedMimeTypes();
    //    if (!supportedMimeTypes.isEmpty()) {
    //        supportedMimeTypes.append("audio/x-m3u"); // MP3 playlists
    //        fileDialog.setMimeTypeFilters(supportedMimeTypes);
    //    }
    //    fileDialog.setDirectory(QStandardPaths::standardLocations(QStandardPaths::MoviesLocation).value(0, QDir::homePath()));
    //fileDialog.getOpenFileUrls(QStandardPaths::standardLocations(QStandardPaths::MoviesLocation).value(0, QDir::homePath()))
    //    if (fileDialog.exec() == QDialog::Accepted)
    //        addToPlaylist(fileDialog.selectedUrls());
    auto mediaDir=QFileDialog::getExistingDirectory(this, tr("Select Media Source Folder."), m_path);
    if(mediaDir.isEmpty())
    {
        return;
    }
    QString directory{QDir::cleanPath(QDir::toNativeSeparators(mediaDir))};
    m_path = directory + "/";
    QDir dir{m_path};
    QFileInfoList fileInfoList{dir.entryInfoList(QStringList()<<"*.mp4"<<"*.mkv"<<"*.mp3",QDir::Files,QDir::Type)};
    QList<QUrl> urlList;
    foreach(auto const &item,fileInfoList)
    {
        urlList.append(QUrl::fromLocalFile(m_path + item.fileName()));
    }
    addToPlaylist(urlList);
}

static bool isPlaylist(const QUrl &url) // Check for ".m3u" playlists.
{
    if (!url.isLocalFile())
        return false;
    const QFileInfo fileInfo(url.toLocalFile());
    return fileInfo.exists() && !fileInfo.suffix().compare(QLatin1String("m3u"), Qt::CaseInsensitive);
}

void Player::addToPlaylist(const QList<QUrl> &urls)
{
    for (auto &url: urls) {
        if (isPlaylist(url))
            m_playlist->load(url);
        else
            m_playlist->addMedia(url);
    }
}

void Player::setPlaySignal(const QString &playSignal)
{
    Q_UNUSED(playSignal);
    openPanelSiganelSelect();
    m_playSig=m_sig;
    m_sig.reset();
    if(m_editor==nullptr)
    {
        sawarn<<"m_editor==nullptr";
        return;
    }
    addPropToEditor(m_editor);
}

void Player::setNextSignal(const QString &nextSignal)
{
    Q_UNUSED(nextSignal);
    openPanelSiganelSelect();
    m_nextSig=m_sig;
    m_sig.reset();
    if(m_editor==nullptr)
    {
        sawarn<<"m_editor==nullptr";
        return;
    }
    addPropToEditor(m_editor);
}

void Player::setVolumeSignal(const QString &volumeSignal)
{
    Q_UNUSED(volumeSignal);
    openPanelSiganelSelect();
    if(m_sig.m_sigName.isEmpty())
        return;
    m_volumeSig=m_sig;
    m_sig.reset();
    controls->setVolumeMaximum(m_volumeSig.m_maxPhyValue);
    controls->setVolumeMinimum(m_volumeSig.m_minPhyValue);
    setVolume(m_volumeSig.defaultValue);
    if(m_editor==nullptr)
    {
        sawarn<<"m_editor==nullptr";
        return;
    }
    addPropToEditor(m_editor);
}

void Player::setCustomAudioRole(const QString &role)
{
    m_player->setCustomAudioRole(role);
}

void Player::setText(const QString &text)
{
    PanelWidgetBase::setText(text);
    if(text.isEmpty())
    {
        m_labelText.hide();
    }
    else
    {
        m_labelText.setText(text);
        m_labelText.show();
    }
}

void Player::setTextColor(const QColor &color)
{
    /// @date: 2025.02.10 change by mahg
    /// @brief:见trackbar
    // PanelWidgetBase::setTextColor(color);
    // auto palette=m_labelText.palette();
    // palette.setColor(QPalette::WindowText,color);
    // m_labelText.setPalette(palette);

    //改为
    PanelWidgetBase::setTextColor(color);
    m_labelText.setStyleSheet(tr("color:%1;").arg(color2rgb(color)));
}

void Player::setTextFont(const QFont &font)
{
    m_labelText.setFont(font);
    PanelWidgetBase::setTextFont(font);
}

void Player::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    //播放暂停信号参数
    signalInfo tmp;
    tmp.reset();
    tmp.m_sigName=attri->getAttriValue("playSignal").toString();
    tmp.m_vname=attri->getAttriValue("playSignalChnName").toString();
    tmp.m_msgId=attri->getAttriValue("playSignalID").toUInt();
    m_playSig.reset();
    AppSingleton<PanelSiganalDisplayDialog>::instance().fillSignalInfo(m_playSig,tmp.m_vname,tmp.m_sigName,tmp.m_msgId);
    if(!m_playSig.m_sigName.isEmpty())
    {
        //m_sig.printSignalInfo();
        //updateAppearanceBySignal(m_playSig);
    }
    else
    {
        sawarn<<"get signal from db failed.";
    }
    //上下一曲信号参数
    tmp.reset();
    tmp.m_sigName=attri->getAttriValue("nextSignal").toString();
    tmp.m_vname=attri->getAttriValue("nextSignalChnName").toString();
    tmp.m_msgId=attri->getAttriValue("nextSignalID").toUInt();
    m_nextSig.reset();
    AppSingleton<PanelSiganalDisplayDialog>::instance().fillSignalInfo(m_nextSig,tmp.m_vname,tmp.m_sigName,tmp.m_msgId);
    if(!m_nextSig.m_sigName.isEmpty())
    {
        //m_sig.printSignalInfo();
        //updateAppearanceBySignal(m_playSig);
    }
    else
    {
        sawarn<<"get signal from db failed.";
    }

    //音量信号参数
    tmp.reset();
    tmp.m_sigName=attri->getAttriValue("volumeSignal").toString();
    tmp.m_vname=attri->getAttriValue("volumeSignalChnName").toString();
    tmp.m_msgId=attri->getAttriValue("volumeSignalID").toUInt();
    m_volumeSig.reset();
    AppSingleton<PanelSiganalDisplayDialog>::instance().fillSignalInfo(m_volumeSig,tmp.m_vname,tmp.m_sigName,tmp.m_msgId);
    if(!m_volumeSig.m_sigName.isEmpty())
    {
        //m_sig.printSignalInfo();
        controls->setVolumeMaximum(m_volumeSig.m_maxPhyValue);
        controls->setVolumeMinimum(m_volumeSig.m_minPhyValue);
        controls->setVolume(m_volumeSig.defaultValue);
    }
    else
    {
        sawarn<<"get signal from db failed.";
    }

    setPlayValue(attri->getAttriValue("playValue").toInt());
    setPauseValue(attri->getAttriValue("pauseValue").toInt());
    setNextValue(attri->getAttriValue("nextValue").toInt());
    setPreviousValue(attri->getAttriValue("previousValue").toInt());
    setVolume(attri->getAttriValue("curVolume").toInt());
}

void Player::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    //信号参数
    attri->setAttribute("playSignal",m_playSig.m_sigName);
    attri->setAttribute("playSignalChnName",m_playSig.m_vname);
    attri->setAttribute("playSignalID",m_playSig.m_msgId);
    //信号参数
    attri->setAttribute("nextSignal",m_nextSig.m_sigName);
    attri->setAttribute("nextSignalChnName",m_nextSig.m_vname);
    attri->setAttribute("nextSignalID",m_nextSig.m_msgId);
    //信号参数
    attri->setAttribute("volumeSignal",m_volumeSig.m_sigName);
    attri->setAttribute("volumeSignalChnName",m_volumeSig.m_vname);
    attri->setAttribute("volumeSignalID",m_volumeSig.m_msgId);

    attri->setAttribute("playValue",m_playValue);
    attri->setAttribute("pauseValue",m_pauseValue);
    attri->setAttribute("nextValue",m_nextValue);
    attri->setAttribute("previousValue",m_previousValue);
    attri->setAttribute("curVolume",m_volume);
}

void Player::copyControl(PanelWidgetBase *control)
{
    this->setText(dynamic_cast<Player*>(control)->getText());
    this->setTextColor(dynamic_cast<Player*>(control)->getTextColor());
    this->setTextFont(dynamic_cast<Player*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<Player*>(control)->getBackgroundColor());
    this->setPlayValue(dynamic_cast<Player*>(control)->getPlayValue());
    this->setPauseValue(dynamic_cast<Player*>(control)->getPauseValue());
    this->setNextValue(dynamic_cast<Player*>(control)->getNextValue());
    this->setCopyPlaySignal(dynamic_cast<Player*>(control)->getPlaySignal());
    this->setCopyNextSignal(dynamic_cast<Player*>(control)->getNextSignal());
    this->setCopyVolumeSignal(dynamic_cast<Player*>(control)->getVolumeSignal());
    updateAppearanceBySignal(this->getPlaySignal());
    updateAppearanceBySignal(this->getNextSignal());
    updateAppearanceBySignal(this->getVolumeSignal());
    controls->setVolumeMaximum(m_volumeSig.m_maxPhyValue);
    controls->setVolumeMinimum(m_volumeSig.m_minPhyValue);
    PanelWidgetBase::copyControl(control);
}

void Player::setCopyPlaySignal(const signalInfo &sig)
{
    m_playSig = sig;
}

void Player::setCopyNextSignal(const signalInfo &sig)
{
    m_nextSig = sig;
}

void Player::setCopyVolumeSignal(const signalInfo &sig)
{
    m_volumeSig = sig;
    setVolume(m_volumeSig.defaultValue);
}

void Player::durationChanged(qint64 duration)
{
    m_duration = duration / 1000;
    m_slider->setMaximum(m_duration);
}

void Player::positionChanged(qint64 progress)
{
    if (!m_slider->isSliderDown())
        m_slider->setValue(progress / 1000);

    updateDurationInfo(progress / 1000);
}

void Player::metaDataChanged()
{
    if (m_player->isMetaDataAvailable())
    {
        setTrackInfo(QString("%1 - %2")
                     .arg(m_player->metaData(QMediaMetaData::AlbumArtist).toString())
                     .arg(m_player->metaData(QMediaMetaData::Title).toString()));

        if (m_coverLabel) {
            QUrl url = m_player->metaData(QMediaMetaData::CoverArtUrlLarge).value<QUrl>();

            m_coverLabel->setPixmap(!url.isEmpty()
                                    ? QPixmap(url.toString())
                                    : QPixmap());
        }
    }
}

void Player::previousClicked()
{
    // Go to previous track if we are within the first 5 seconds of playback
    // Otherwise, seek to the beginning.
    if (m_player->position() <= 5000)
        m_playlist->previous();
    else
        m_player->setPosition(0);
}

void Player::jump(const QModelIndex &index)
{
    if (index.isValid()) {
        m_playlist->setCurrentIndex(index.row());
        m_player->play();
    }
}

void Player::playlistPositionChanged(int currentItem)
{
    clearHistogram();
    m_playlistView->setCurrentIndex(m_playlistModel->index(currentItem, 0));
}

void Player::seek(int seconds)
{
    m_player->setPosition(seconds * 1000);
}

void Player::statusChanged(QMediaPlayer::MediaStatus status)
{
    handleCursor(status);

    // handle status message
    switch (status) {
    case QMediaPlayer::UnknownMediaStatus:
    case QMediaPlayer::NoMedia:
    case QMediaPlayer::LoadedMedia:
        setStatusInfo(QString());
        break;
    case QMediaPlayer::LoadingMedia:
        setStatusInfo(tr("Loading..."));
        break;
    case QMediaPlayer::BufferingMedia:
    case QMediaPlayer::BufferedMedia:
        setStatusInfo(tr("Buffering %1%").arg(m_player->bufferStatus()));
        break;
    case QMediaPlayer::StalledMedia:
        setStatusInfo(tr("Stalled %1%").arg(m_player->bufferStatus()));
        break;
    case QMediaPlayer::EndOfMedia:
        QApplication::alert(this);
        break;
    case QMediaPlayer::InvalidMedia:
        displayErrorMessage();
        break;
    }
}

void Player::stateChanged(QMediaPlayer::State state)
{
    if (state == QMediaPlayer::StoppedState)
        clearHistogram();
}

void Player::handleCursor(QMediaPlayer::MediaStatus status)
{
#ifndef QT_NO_CURSOR
    if (status == QMediaPlayer::LoadingMedia ||
            status == QMediaPlayer::BufferingMedia ||
            status == QMediaPlayer::StalledMedia)
        setCursor(QCursor(Qt::BusyCursor));
    else
        unsetCursor();
#endif
}

void Player::bufferingProgress(int progress)
{
    if (m_player->mediaStatus() == QMediaPlayer::StalledMedia)
        setStatusInfo(tr("Stalled %1%").arg(progress));
    else
        setStatusInfo(tr("Buffering %1%").arg(progress));
}

void Player::videoAvailableChanged(bool available)
{
    if (!available) {
        disconnect(m_fullScreenButton, &QPushButton::clicked, m_videoWidget, &QVideoWidget::setFullScreen);
        disconnect(m_videoWidget, &QVideoWidget::fullScreenChanged, m_fullScreenButton, &QPushButton::setChecked);
        m_videoWidget->setFullScreen(false);
    } else {
        connect(m_fullScreenButton, &QPushButton::clicked, m_videoWidget, &QVideoWidget::setFullScreen);
        connect(m_videoWidget, &QVideoWidget::fullScreenChanged, m_fullScreenButton, &QPushButton::setChecked);

        if (m_fullScreenButton->isChecked())
            m_videoWidget->setFullScreen(true);
    }
    m_colorButton->setEnabled(available);
}

void Player::setTrackInfo(const QString &info)
{
    m_trackInfo = info;

    if (m_statusBar) {
        m_statusBar->showMessage(m_trackInfo);
        m_statusLabel->setText(m_statusInfo);
    } else {
        if (!m_statusInfo.isEmpty())
            setWindowTitle(QString("%1 | %2").arg(m_trackInfo).arg(m_statusInfo));
        else
            setWindowTitle(m_trackInfo);
    }
}

void Player::setStatusInfo(const QString &info)
{
    m_statusInfo = info;

    if (m_statusBar) {
        m_statusBar->showMessage(m_trackInfo);
        m_statusLabel->setText(m_statusInfo);
    } else {
        if (!m_statusInfo.isEmpty())
            setWindowTitle(QString("%1 | %2").arg(m_trackInfo).arg(m_statusInfo));
        else
            setWindowTitle(m_trackInfo);
    }
}

void Player::displayErrorMessage()
{
    setStatusInfo(m_player->errorString());
}

void Player::updateDurationInfo(qint64 currentInfo)
{
    QString tStr;
    if (currentInfo || m_duration) {
        QTime currentTime((currentInfo / 3600) % 60, (currentInfo / 60) % 60,
                          currentInfo % 60, (currentInfo * 1000) % 1000);
        QTime totalTime((m_duration / 3600) % 60, (m_duration / 60) % 60,
                        m_duration % 60, (m_duration * 1000) % 1000);
        QString format = "mm:ss";
        if (m_duration > 3600)
            format = "hh:mm:ss";
        tStr = currentTime.toString(format) + " / " + totalTime.toString(format);
    }
    m_labelDuration->setText(tStr);
}

void Player::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("PlaySignal Setting"));
    editor->editStrByChoose("PlaySignal",tr("Play Signal"),m_playSig.m_sigName,true,false);
    if(!m_playSig.m_sigName.isEmpty())
    {
        editor->editStr("Channel",tr("Channel"),m_playSig.m_vname,true);
        if(m_playSig.type == signalType::signalDiscrete&&(!m_playSig.m_valueList.isEmpty()))
        {
            editor->showStrList("ValueList",tr("Value List"),m_playSig.m_valueList.at(0),m_playSig.m_valueList);
        }
        if(m_playSig.type == signalType::signalContinuous)
        {
            editor->editStr("Unit",tr("Unit"),m_playSig.m_unit,true);
            editor->editStr("Minimum",tr("Minimum"),QString::number(m_playSig.m_minPhyValue,'f',6),true);
            editor->editStr("Maximum",tr("Maximum"),QString::number(m_playSig.m_maxPhyValue,'f',6),true);
        }
        editor->editStr("Default",tr("Default"),QString::number(m_playSig.defaultValue,'f',6),true);
    }
    editor->insertSplitLine(tr("Next Signal Setting"));
    editor->editStrByChoose("NextSignal",tr("Next Signal"),m_nextSig.m_sigName,true,false);
    if(!m_nextSig.m_sigName.isEmpty())
    {
        editor->editStr("Channel",tr("Channel"),m_nextSig.m_vname,true);
        if(m_nextSig.type == signalType::signalDiscrete&&(!m_nextSig.m_valueList.isEmpty()))
        {
            editor->showStrList("ValueList",tr("Value List"),m_nextSig.m_valueList.at(0),m_nextSig.m_valueList);
        }
        if(m_nextSig.type == signalType::signalContinuous)
        {
            editor->editStr("Unit",tr("Unit"),m_nextSig.m_unit,true);
            editor->editStr("Minimum",tr("Minimum"),QString::number(m_nextSig.m_minPhyValue,'f',6),true);
            editor->editStr("Maximum",tr("Maximum"),QString::number(m_nextSig.m_maxPhyValue,'f',6),true);
        }
        editor->editStr("Default",tr("Default"),QString::number(m_nextSig.defaultValue,'f',6),true);
    }
    editor->insertSplitLine(tr("Volume Signal Setting"));
    editor->editStrByChoose("VolumeSignal",tr("Volume Signal"),m_volumeSig.m_sigName,true,false);
    if(!m_volumeSig.m_sigName.isEmpty())
    {
        editor->editStr("Channel",tr("Channel"),m_volumeSig.m_vname,true);
        if(m_volumeSig.type == signalType::signalDiscrete&&(!m_volumeSig.m_valueList.isEmpty()))
        {
            editor->showStrList("ValueList",tr("Value List"),m_volumeSig.m_valueList.at(0),m_volumeSig.m_valueList);
        }
        if(m_volumeSig.type == signalType::signalContinuous)
        {
            editor->editStr("Unit",tr("Unit"),m_volumeSig.m_unit,true);
            editor->editStr("Minimum",tr("Minimum"),QString::number(m_volumeSig.m_minPhyValue,'f',6),true);
            editor->editStr("Maximum",tr("Maximum"),QString::number(m_volumeSig.m_maxPhyValue,'f',6),true);
        }
        editor->editStr("Default",tr("Default"),QString::number(m_volumeSig.defaultValue,'f',6),true);
    }
    editor->insertSplitLine(tr("Module Setting"));
    editor->editInt("PlayValue",tr("Play Value"),m_playValue,1,0);
    editor->editInt("PauseValue",tr("Pause Value"),m_pauseValue,1,0);
    editor->editInt("NextValue",tr("Next Value"),m_nextValue,1,0);
    editor->editInt("PreviousValue",tr("Previous Value"),m_previousValue,1,0);
}

void Player::setVolume(const double &volume)
{
    m_volume=(int)((volume/m_volumeSig.m_maxPhyValue)*100);
    m_player->setVolume(m_volume);
    controls->blockSignals(true);
    controls->setVolume(volume);
    controls->blockSignals(false);
}

void Player::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal);
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}

void Player::setvalue(const SigValueInfo &value)
{
    if(m_mediaSignalName.isEmpty())
        return;
    if(m_mediaSignalName==m_playSig.m_sigName)//播放/暂停
    {
        if(qRound(value.phyValue)==m_playValue)
        {
            if(m_player->state()==QMediaPlayer::PlayingState)
            {
                return;
            }
            else
            {
                changePlayerState();
                return;
            }
        }
        else if(qRound(value.phyValue)==m_pauseValue)
        {
            //sabug<<"m_pauseValue:"<<m_pauseValue;
            if(m_player->state()==QMediaPlayer::PausedState)
            {
                return;
            }
            else
            {
                changePlayerState();
                return;
            }
        }
        else
        {
            //sawarn<<"Unknow media player state.";
            return;
        }
    }
    else if(m_mediaSignalName==m_nextSig.m_sigName)//下一曲 上一曲
    {
        if(qRound(value.phyValue)==m_nextValue)
        {
            m_previousButtonReleased=true;
            if(m_buttonReleased)
            {

                m_playlist->next();
                m_buttonReleased=false;
                update();
                return;
            }
            else
            {
                return;
            }
        }
        else if(qRound(value.phyValue)==m_previousValue)
        {
            m_buttonReleased=true;
            if(m_previousButtonReleased)
            {
                m_playlist->previous();

                m_previousButtonReleased=false;
                update();
                return;
            }
            else
            {
                return;
            }
        }
        else
        {
            m_previousButtonReleased=true;
            m_buttonReleased=true;
            //sawarn<<"Unknow media player operate.";
            return;
        }
    }
    else if(m_mediaSignalName==m_volumeSig.m_sigName)//音量
    {
        if(value.phyValue==m_lastVolumeValue)
        {
            return;
        }
        else
        {
            m_lastVolumeValue=value.phyValue;
            setVolume(value.phyValue);
            return;
        }
    }
    else
    {
        sawarn<<"wrong signal name";
    }
}

void Player::changePlayerState()
{
    if(m_player->currentMedia().isNull())
        return;
    if(QMediaPlayer::PausedState == m_player->state())
    {
        m_player->play();
        controls->setState(QMediaPlayer::PlayingState);
        //ui->toolButton_play->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
    }
    else if(QMediaPlayer::PlayingState == m_player->state())
    {
        m_player->pause();
        controls->setState(QMediaPlayer::StoppedState);
    }
}

void Player::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void Player::showColorDialog()
{
    if (!m_colorDialog) {
        QSlider *brightnessSlider = new QSlider(Qt::Horizontal);
        brightnessSlider->setRange(-100, 100);
        brightnessSlider->setValue(m_videoWidget->brightness());
        connect(brightnessSlider, &QSlider::sliderMoved, m_videoWidget, &QVideoWidget::setBrightness);
        connect(m_videoWidget, &QVideoWidget::brightnessChanged, brightnessSlider, &QSlider::setValue);

        QSlider *contrastSlider = new QSlider(Qt::Horizontal);
        contrastSlider->setRange(-100, 100);
        contrastSlider->setValue(m_videoWidget->contrast());
        connect(contrastSlider, &QSlider::sliderMoved, m_videoWidget, &QVideoWidget::setContrast);
        connect(m_videoWidget, &QVideoWidget::contrastChanged, contrastSlider, &QSlider::setValue);

        QSlider *hueSlider = new QSlider(Qt::Horizontal);
        hueSlider->setRange(-100, 100);
        hueSlider->setValue(m_videoWidget->hue());
        connect(hueSlider, &QSlider::sliderMoved, m_videoWidget, &QVideoWidget::setHue);
        connect(m_videoWidget, &QVideoWidget::hueChanged, hueSlider, &QSlider::setValue);

        QSlider *saturationSlider = new QSlider(Qt::Horizontal);
        saturationSlider->setRange(-100, 100);
        saturationSlider->setValue(m_videoWidget->saturation());
        connect(saturationSlider, &QSlider::sliderMoved, m_videoWidget, &QVideoWidget::setSaturation);
        connect(m_videoWidget, &QVideoWidget::saturationChanged, saturationSlider, &QSlider::setValue);

        QFormLayout *layout = new QFormLayout;
        layout->addRow(tr("Brightness"), brightnessSlider);
        layout->addRow(tr("Contrast"), contrastSlider);
        layout->addRow(tr("Hue"), hueSlider);
        layout->addRow(tr("Saturation"), saturationSlider);

        QPushButton *button = new QPushButton(tr("Close"));
        layout->addRow(button);

        m_colorDialog = new QDialog(this);
        m_colorDialog->setWindowTitle(tr("Color Options"));
        m_colorDialog->setLayout(layout);

        connect(button, &QPushButton::clicked, m_colorDialog, &QDialog::close);
    }
    m_colorDialog->show();
}

void Player::clearHistogram()
{
    QMetaObject::invokeMethod(m_videoHistogram, "processFrame", Qt::QueuedConnection, Q_ARG(QVideoFrame, QVideoFrame()));
    QMetaObject::invokeMethod(m_audioHistogram, "processBuffer", Qt::QueuedConnection, Q_ARG(QAudioBuffer, QAudioBuffer()));
}
