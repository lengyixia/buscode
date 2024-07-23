#include "MediaPlayer.h"
#include"lasaLog.h"
#include"panelsiganaldisplaydialog.h"
#include<QMediaPlaylist>
#include<QDir>
#include<QFileDialog>
#include<QVideoWidget>
#include<QBoxLayout>
#include<QVBoxLayout>
#include<QKeyEvent>
#include<QComboBox>
#include<QListView>
#include<QIcon>
#include<QSettings>

int MediaPlayer::sm_widgetCount=-1;
MediaPlayer::MediaPlayer(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::MediaPlayer)
{
    ui->setupUi(this);

    initApp();
    m_player = new QMediaPlayer{this};
    setVolume(m_volume);

    m_player->setVideoOutput(ui->videoWidget);

    m_playlist = new QMediaPlaylist{this};
    m_playlistModel = new PlaylistModel{this};
    m_playlistModel->setPlaylist(m_playlist);

    m_playlistView = new QListView{this};
    m_playlistView->setModel(m_playlistModel);
    m_playlistView->setCurrentIndex(m_playlistModel->index(m_playlist->currentIndex(), 0));
    m_playlistView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_playlistView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_playlistView->hide();
    ui->toolButton_stop->hide();

    setPlayList();
    m_playlist->setCurrentIndex(m_set->value("currentIndex").toInt());
    m_player->pause();

    connectObj();

    ++sm_widgetCount;
    auto name=tr("MediaPlayer")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);

    setModuleType(ItemType::MediaPlayer,signalType::signalAll,component::Display);
    m_enterBorderWidth=2;
    m_leaveBorderWidth=1;
}

MediaPlayer::~MediaPlayer()
{
    m_set->setValue("path",m_path);
    m_set->setValue("currentIndex",m_playlist->currentIndex());
    delete m_set;
    delete ui;
    parentWidget()->update();
}

void MediaPlayer::setText(const QString &text)
{
    PanelWidgetBase::setText(text);
}

void MediaPlayer::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
}

void MediaPlayer::loadCfg(const PAttriArray &attri)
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
        //updateAppearanceBySignal(m_playSig);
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

void MediaPlayer::saveCfg(PAttriArray &attri)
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

void MediaPlayer::setPlayList()
{
    m_dir = QSharedPointer<QDir>(new QDir{m_path});
    m_list = QSharedPointer<QFileInfoList>(new QFileInfoList{m_dir->entryInfoList(QStringList()<<"*.mp4"<<"*.mkv"<<"*.mp3",QDir::Files,QDir::Type)});

    foreach(auto i, *m_list)
    {
        m_playlist->addMedia(QUrl::fromLocalFile(m_path + i.fileName()));
    }
    m_playlist->setPlaybackMode(QMediaPlaylist::Loop);
    m_player->setPlaylist(m_playlist);
    if(!m_list->isEmpty())
    {
        m_playlist->setCurrentIndex(0);
        m_player->pause();
    }
}

void MediaPlayer::initApp()
{
    setWindowIcon(QIcon{":/ICON/music.png"});
    setFocusPolicy(Qt::StrongFocus);
    m_set = new QSettings{"init.ini", QSettings::IniFormat};
    m_path = m_set->value("path",QDir::currentPath()).toString();
    ui->toolButton_previous->setIcon(style()->standardIcon(QStyle::SP_MediaSkipBackward));
    ui->toolButton_play->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    ui->toolButton_next->setIcon(style()->standardIcon(QStyle::SP_MediaSkipForward));
    ui->toolButton_volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
}

void MediaPlayer::connectObj()
{
    connect(m_player, &QMediaPlayer::positionChanged, this, &MediaPlayer::updatePosition);
    connect(m_player, &QMediaPlayer::metaDataAvailableChanged, this, &MediaPlayer::metaDataAvailableChanged);
    //connect(ui->videoWidget, &VideoWidget::pressEvent, this, &MediaPlayer::keyPressEvent);
    connect(ui->videoWidget, &VideoWidget::mouseWheel, this, &MediaPlayer::onVideoWidgetWheelEvent);
    connect(m_playlistView, SIGNAL(activated(QModelIndex)), this, SLOT(jump(QModelIndex)));
    //connect(ui->toolButton_list, &myToolButton::rightButton, this, &MediaPlayer::getFileDir);
    //connect(ui->toolButton_list, &myToolButton::leftButton, this, &MediaPlayer::showMediaList);
}

void MediaPlayer::changePlayerState()
{
    sabug<<"changePlayerState()";
    if(m_player->currentMedia().isNull())
        return;
    if(QMediaPlayer::PausedState == m_player->state())
    {
        sabug<<"QMediaPlayer::PausedState";
        m_player->play();
        ui->toolButton_play->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
    }
    else if(QMediaPlayer::PlayingState == m_player->state())
    {
        sabug<<"QMediaPlayer::PlayingState";
        m_player->pause();
        ui->toolButton_play->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    }
}

void MediaPlayer::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Play Signal Setting"));
    editor->editStrByChoose(tr("Play Signal"),m_playSig.m_sigName,true,false);
    if(!m_playSig.m_sigName.isEmpty())
    {
        editor->editStr(tr("Channel"),m_playSig.m_vname,true);
        if(m_playSig.type == signalType::signalDiscrete&&(!m_playSig.m_valueList.isEmpty()))
        {
            editor->showStrList(tr("Value List"),m_playSig.m_valueList.at(0),m_playSig.m_valueList);
        }
        if(m_playSig.type == signalType::signalContinuous)
        {
            editor->editStr(tr("Unit"),m_playSig.m_unit,true);
            editor->editStr(tr("Minimum"),QString::number(m_playSig.m_minPhyValue,'f',6),true);
            editor->editStr(tr("Maximum"),QString::number(m_playSig.m_maxPhyValue,'f',6),true);
        }
        editor->editStr(tr("Default"),QString::number(m_playSig.defaultValue,'f',6),true);
    }
    editor->insertSplitLine(tr("Next Signal Setting"));
    editor->editStrByChoose(tr("Next Signal"),m_nextSig.m_sigName,true,false);
    if(!m_nextSig.m_sigName.isEmpty())
    {
        editor->editStr(tr("Channel"),m_nextSig.m_vname,true);
        if(m_nextSig.type == signalType::signalDiscrete&&(!m_nextSig.m_valueList.isEmpty()))
        {
            editor->showStrList(tr("Value List"),m_nextSig.m_valueList.at(0),m_nextSig.m_valueList);
        }
        if(m_nextSig.type == signalType::signalContinuous)
        {
            editor->editStr(tr("Unit"),m_nextSig.m_unit,true);
            editor->editStr(tr("Minimum"),QString::number(m_nextSig.m_minPhyValue,'f',6),true);
            editor->editStr(tr("Maximum"),QString::number(m_nextSig.m_maxPhyValue,'f',6),true);
        }
        editor->editStr(tr("Default"),QString::number(m_nextSig.defaultValue,'f',6),true);
    }
    editor->insertSplitLine(tr("Volume Signal Setting"));
    editor->editStrByChoose(tr("Volume Signal"),m_volumeSig.m_sigName,true,false);
    if(!m_volumeSig.m_sigName.isEmpty())
    {
        editor->editStr(tr("Channel"),m_volumeSig.m_vname,true);
        if(m_volumeSig.type == signalType::signalDiscrete&&(!m_volumeSig.m_valueList.isEmpty()))
        {
            editor->showStrList(tr("Value List"),m_volumeSig.m_valueList.at(0),m_volumeSig.m_valueList);
        }
        if(m_volumeSig.type == signalType::signalContinuous)
        {
            editor->editStr(tr("Unit"),m_volumeSig.m_unit,true);
            editor->editStr(tr("Minimum"),QString::number(m_volumeSig.m_minPhyValue,'f',6),true);
            editor->editStr(tr("Maximum"),QString::number(m_volumeSig.m_maxPhyValue,'f',6),true);
        }
        editor->editStr(tr("Default"),QString::number(m_volumeSig.defaultValue,'f',6),true);
    }
    editor->insertSplitLine(tr("Module Setting"));
    editor->editInt("Play Value",m_playValue,1,0);
    editor->editInt("Pause Value",m_pauseValue,1,0);
    editor->editInt("Next Value",m_nextValue,1,0);
    editor->editInt("Previous Value",m_previousValue,1,0);
}

void MediaPlayer::updateAppearanceBySignal(const signalInfo &signal)
{
    Q_UNUSED(signal);
    if(!m_sig.m_sigName.isEmpty())
        emit sigSendBand(m_sig.m_vname,m_sig.m_msgId,m_sig.m_sigName);
}

void MediaPlayer::setvalue(const SigValueInfo &value)
{
    //sabug<<m_mediaSignalName<<"value.phyValue:"<<value.phyValue;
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
            m_volume=(int)(((double)m_lastVolumeValue/m_volumeSig.m_maxPhyValue)*ui->horizontalSlider_volume->maximum());
            setVolume(m_volume);
            return;
        }
    }
    else
    {
        sawarn<<"wrong signal name";
    }
}

void MediaPlayer::setVolume(const int &volume)
{
    m_player->setVolume(volume);
    ui->horizontalSlider_volume->setValue(volume);
}

void MediaPlayer::keyPressEvent(QKeyEvent *event)
{
    qDebug()<<"MediaPlayer::keyPressEvent";
    switch(event->key())
    {
    case Qt::Key_Down:
        if(m_volume > 0)
        {
            m_volume -= 10;
            setVolume(m_volume);
        }
        break;
    case Qt::Key_Up:
        if(m_volume < 100)
        {
            m_volume += 10;
            m_player->setVolume(m_volume);
            ui->horizontalSlider_volume->setValue(m_volume);
        }
        break;
    case Qt::Key_Right:
        m_playlist->next();
        break;
    case Qt::Key_Left:
        m_playlist->previous();
        break;
    case Qt::Key_Escape:
        ui->videoWidget->setFullScreen(false);
        break;
    case Qt::Key_Space:
    {
        changePlayerState();
    }
    default:
        break;
    }
    return PanelWidgetBase::keyPressEvent(event);
}

void MediaPlayer::onVideoWidgetWheelEvent(QWheelEvent *event)
{
    m_volume += event->angleDelta().y() / 12;
    //qDebug()<<event->angleDelta().y() / 12;
    setVolume(m_volume);
    if(m_volume <= 0)
    {
        ui->toolButton_volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolumeMuted));
    }
    else
    {
        ui->toolButton_volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
    }

}

void MediaPlayer::mousePressEvent(QMouseEvent *event)
{
    m_playlistView->hide();
    return PanelWidgetBase::mousePressEvent(event);
}

void MediaPlayer::closeEvent(QCloseEvent *event)
{
    m_set->setValue("path", m_path);
    m_set->setValue("currentIndex", m_playlist->currentIndex());
    return PanelWidgetBase::closeEvent(event);
}

void MediaPlayer::resizeEvent(QResizeEvent *event)
{
    m_playlistView->resize(200, m_playlistModel->rowCount()*20);
    auto pos=ui->videoWidget->pos();
    pos.setX(pos.x()+ui->videoWidget->width()-m_playlistView->width());
    pos.setY(pos.y()+ui->videoWidget->height()-m_playlistView->height());
    m_playlistView->move(pos);
    return PanelWidgetBase::resizeEvent(event);

    //    if(m_playlistView->isHidden())
    //    {
    //        ui->videoWidget->setFocus();
    //    }
    //    else
    //    {
    //        m_playlistView->setFocus();
    //        m_playlistView->show();
    //    }
}
void MediaPlayer::metaDataAvailableChanged(bool available)
{
    if(available)
    {
        setWindowTitle(m_list->at(m_playlist->currentIndex()).fileName());
    }
    else
    {
        setWindowTitle(tr("媒体文件不可用！"));
    }

}

void MediaPlayer::on_toolButton_stop_clicked()
{
    switch(m_playlist->playbackMode())
    {
    case QMediaPlaylist::Loop:
        m_playlist->setPlaybackMode(QMediaPlaylist::Random);
        ui->toolButton_stop->setIcon(QIcon{":/ICON/shuffle-one.png"});
        break;
    case QMediaPlaylist::Random:
        m_playlist->setPlaybackMode(QMediaPlaylist::CurrentItemInLoop);
        ui->toolButton_stop->setIcon(QIcon{":/ICON/play-once.png"});
        break;
    case QMediaPlaylist::CurrentItemInLoop:
        m_playlist->setPlaybackMode(QMediaPlaylist::Loop);
        ui->toolButton_stop->setIcon(QIcon{":/ICON/loop-once.png"});
        break;
    default:
        break;
    }
}

void MediaPlayer::on_toolButton_previous_clicked()
{
    m_playlist->previous();
}

void MediaPlayer::on_toolButton_play_clicked()
{
    changePlayerState();
}

void MediaPlayer::on_toolButton_next_clicked()
{
    m_playlist->next();
}

void MediaPlayer::updatePosition(qint64 position)
{
    ui->horizontalSlider->setMaximum(m_player->duration() / 1000);
    ui->horizontalSlider->setValue(position / 1000);
}

void MediaPlayer::on_horizontalSlider_sliderMoved(int position)
{
    m_player->setPosition(position * 1000);
}

void MediaPlayer::on_toolButton_volume_clicked()
{
    if(m_volume > 0)
    {
        m_previousVolume = m_volume;
        m_volume = 0;
        m_player->setVolume(m_volume);
        ui->toolButton_volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolumeMuted));
    }
    else
    {
        ui->toolButton_volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
        m_player->setVolume(m_previousVolume);
    }
}

void MediaPlayer::jump(const QModelIndex &index)
{
    if(index.isValid())
    {
        m_playlist->setCurrentIndex(index.row());
        if(m_player->state()==QMediaPlayer::PausedState)
            changePlayerState();
    }
}

void MediaPlayer::getFileDir()
{
    QString directory{QDir::cleanPath(QDir::toNativeSeparators(
                                          QFileDialog::getExistingDirectory(this, tr("Select Media Source Folder."), m_path)))};
    m_path = directory + "/";

    m_playlist->clear();
    setPlayList();
}

void MediaPlayer::showMediaList()
{
    m_playlistView->resize(200, 500);
    m_playlistView->move(ui->videoWidget->width() - 189, ui->videoWidget->height() - 489);
    m_playlistView->show();
}

void MediaPlayer::setPlaySignal(const QString &playSignal)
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

void MediaPlayer::setNextSignal(const QString &nextSignal)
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

void MediaPlayer::setVolumeSignal(const QString &volumeSignal)
{
    Q_UNUSED(volumeSignal);
    openPanelSiganelSelect();
    if(m_sig.m_sigName.isEmpty())
        return;
    m_volumeSig=m_sig;
    m_sig.reset();
    ui->horizontalSlider_volume->setMaximum(m_volumeSig.m_maxPhyValue);
    ui->horizontalSlider_volume->setMinimum(m_volumeSig.m_minPhyValue);
    setVolume(qRound(m_volumeSig.defaultValue));
    if(m_editor==nullptr)
    {
        sawarn<<"m_editor==nullptr";
        return;
    }
    addPropToEditor(m_editor);
}

void MediaPlayer::on_toolButton_selectFolder_clicked()
{
    getFileDir();
}

void MediaPlayer::on_toolButton_list_clicked()
{
    if(m_playlistView->isHidden())
    {
        m_playlistView->resize(width()/2, height()-5);
        auto pos=ui->videoWidget->pos();
        pos.setX(pos.x()+ui->videoWidget->width()-m_playlistView->width());
        pos.setY(pos.y()+ui->videoWidget->height()-m_playlistView->height());
        m_playlistView->move(pos);
        m_playlistView->setFocus();
        m_playlistView->show();
    }
    else
    {
        ui->videoWidget->setFocus();
        m_playlistView->hide();
    }
    update();
}

void MediaPlayer::on_horizontalSlider_volume_valueChanged(int value)
{
    m_volume=value;
    m_player->setVolume(value);
}
