#include "MediaPlayer.h"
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
#include<QTimer>

int MediaPlayer::sm_widgetCount=-1;
MediaPlayer::MediaPlayer(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::MediaPlayer)
{
    ui->setupUi(this);

    initApp();
    m_player = new QMediaPlayer{this};
    m_player->setVolume(m_volume);
    ui->horizontalSlider_volume->setValue(m_volume);
    //m_player->setVideoOutput(ui->videoWidget);
    m_playlist = new QMediaPlaylist{this};
    m_playlistModel = new PlaylistModel{this};
    m_playlistModel->setPlaylist(m_playlist);
    //m_playlistView = new QListView{this};
    ui->listView->setModel(m_playlistModel);
    ui->listView->setCurrentIndex(m_playlistModel->index(m_playlist->currentIndex(), 0));
    ui->listView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->listView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    //ui->listView->hide();
    //ui->toolButton_stop->hide();
    //ui->toolButton_list->hide();
    setPlayList();
    m_playlist->setCurrentIndex(m_set->value("currentIndex").toInt());
    m_player->pause();

    connectObj();

    //panel相关
    ++sm_widgetCount;
    auto name=tr("MediaPlayer")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::ProgressBar,signalType::signalAll,component::Display);
    m_enterBorderWidth=2;
    m_leaveBorderWidth=1;
    resize(20,20);
    ui->listView->setFrameShape(QFrame::NoFrame);
    setStyleSheet("border:none;");
}

MediaPlayer::~MediaPlayer()
{
    delete ui;
}

void MediaPlayer::setText(const QString &text)
{
    PanelWidgetBase::setText(text);
    ui->label->setText(text);
}

void MediaPlayer::setTextColor(const QColor &color)
{
    PanelWidgetBase::setTextColor(color);
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
}

void MediaPlayer::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
}

void MediaPlayer::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
}

void MediaPlayer::setPlayList()
{
    m_dir = QSharedPointer<QDir>(new QDir{m_path});
    m_list = QSharedPointer<QFileInfoList>(new QFileInfoList{m_dir->entryInfoList(QStringList()<<"*.mp3"<<"*.mp4",QDir::Files,QDir::Type)});

    foreach(auto i, *m_list)
    {
        m_playlist->addMedia(QUrl::fromLocalFile(m_path + i.fileName()));
    }
    m_playlist->setPlaybackMode(QMediaPlaylist::Loop);
    m_player->setPlaylist(m_playlist);
    m_playlist->setCurrentIndex(0);
    m_player->pause();
}

void MediaPlayer::initApp()
{
    setWindowIcon(QIcon{":/ICON/music.png"});
    setFocusPolicy(Qt::StrongFocus);
    m_set = QSharedPointer<QSettings>(new QSettings{"init.ini", QSettings::IniFormat});
    m_path = m_set->value("path").toString();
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
    //connect(ui->videoWidget, &VideoWidget::mouseWheel, this, &MediaPlayer::onVideoWidgetWheelEvent);
    connect(ui->listView, SIGNAL(activated(QModelIndex)), this, SLOT(jump(QModelIndex)));
    //connect(ui->toolButton_list, &myToolButton::rightButton, this, &MediaPlayer::getFileDir);
    //connect(ui->toolButton_list, &myToolButton::leftButton, this, &MediaPlayer::showMediaList);
}

void MediaPlayer::changePlayerState()
{
    if(m_player->currentMedia().isNull())
        return;
    if(QMediaPlayer::PausedState == m_player->state())
    {
        m_player->play();
        ui->toolButton_play->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
    }
    else if(QMediaPlayer::PlayingState == m_player->state())
    {
        m_player->pause();
        ui->toolButton_play->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    }
}

//void MediaPlayer::customInstallFilter(bool install)
//{
////    if(install)
////    {
////        ui->listView->installEventFilter(this);
////    }
////    else
////    {
////        ui->listView->removeEventFilter(this);
////    }
//}

void MediaPlayer::keyPressEvent(QKeyEvent *event)
{
    qDebug()<<"MediaPlayer::keyPressEvent";
    switch(event->key())
    {
    case Qt::Key_Down:
        if(m_volume > 0)
        {
            m_volume -= 10;
            m_player->setVolume(m_volume);
            ui->horizontalSlider_volume->setValue(m_volume);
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
        //ui->videoWidget->setFullScreen(false);
        break;
    case Qt::Key_Space:
    {
        changePlayerState();
    }
    default:
        break;
    }

}

void MediaPlayer::onVideoWidgetWheelEvent(QWheelEvent *event)
{
    m_volume += event->angleDelta().y() / 12;
    qDebug()<<event->angleDelta().y() / 12;
    m_player->setVolume(m_volume);
    ui->horizontalSlider_volume->setValue(m_volume);
    if(m_volume <= 0)
    {
        ui->toolButton_volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolumeMuted));
    }
    else
    {
        ui->toolButton_volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
    }

}

void MediaPlayer::closeEvent(QCloseEvent */*event*/)
{
    m_set->setValue("path", m_path);
    m_set->setValue("currentIndex", m_playlist->currentIndex());
}

//bool MediaPlayer::eventFilter(QObject *watched, QEvent *event)
//{
//    PanelWidgetBase::event(event);
//    return false;
//}

//void MediaPlayer::resizeEvent(QResizeEvent *event)
//{
////    m_playlistView->resize(300, 500);
////    auto pos=ui->videoWidget->pos();
////    pos.setX(pos.x()+ui->videoWidget->width()-m_playlistView->width());
////    pos.setY(pos.y()+ui->videoWidget->height()-m_playlistView->height());
////    m_playlistView->move(pos);

//    //    if(m_playlistView->isHidden())
//    //    {
//    //        ui->videoWidget->setFocus();
//    //    }
//    //    else
//    //    {
//    //        m_playlistView->setFocus();
//    //        m_playlistView->show();
//    //    }
//}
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
       // ui->toolButton_stop->setIcon(QIcon{":/ICON/shuffle-one.png"});
        break;
    case QMediaPlaylist::Random:
        m_playlist->setPlaybackMode(QMediaPlaylist::CurrentItemInLoop);
       // ui->toolButton_stop->setIcon(QIcon{":/ICON/play-once.png"});
        break;
    case QMediaPlaylist::CurrentItemInLoop:
        m_playlist->setPlaybackMode(QMediaPlaylist::Loop);
        //ui->toolButton_stop->setIcon(QIcon{":/ICON/loop-once.png"});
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
        m_volume=m_previousVolume;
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

    //    m_dir = QSharedPointer<QDir>(new QDir{m_path});
    //    m_list = QSharedPointer<QFileInfoList>(new QFileInfoList{m_dir->entryInfoList(QDir::Files)});
    m_playlist->clear();
    setPlayList();

    //    foreach(auto i, *m_list)
    //    {
    //        m_playlist->addMedia(QUrl::fromLocalFile(m_path + i.fileName()));
    //    }

    //    m_playlist->setCurrentIndex(0);
    //    m_playlist->setPlaybackMode(QMediaPlaylist::Loop);
    //    m_player->setPlaylist(m_playlist);
    //    m_player->play();
}

void MediaPlayer::showMediaList()
{
    //    m_playlistView->resize(200, 500);
    //    m_playlistView->move(ui->videoWidget->width() - 189, ui->videoWidget->height() - 489);
    //    m_playlistView->show();
}



void MediaPlayer::on_toolButton_selectFolder_clicked()
{
    getFileDir();
}

void MediaPlayer::on_toolButton_list_clicked()
{
    //    if(m_playlistView->isHidden())
    //    {
    //        m_playlistView->resize(300, 500);
    //        auto pos=ui->videoWidget->pos();
    //        pos.setX(pos.x()+ui->videoWidget->width()-m_playlistView->width());
    //        pos.setY(pos.y()+ui->videoWidget->height()-m_playlistView->height());
    //        m_playlistView->move(pos);
    //        m_playlistView->setFocus();
    //        m_playlistView->show();
    //    }
    //    else
    //    {
    //        ui->videoWidget->setFocus();
    //        m_playlistView->hide();
    //    }

}

void MediaPlayer::on_horizontalSlider_volume_valueChanged(int value)
{
    m_volume=value;
    m_player->setVolume(value);
}

void MediaPlayer::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
}

void MediaPlayer::updateAppearanceBySignal(const signalInfo &signal)
{

}

void MediaPlayer::setvalue(const SigValueInfo &value)
{

}
