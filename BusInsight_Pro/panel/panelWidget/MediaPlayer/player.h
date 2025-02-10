#ifndef PLAYER_H
#define PLAYER_H
#include"PanelWidgetBase.h"
#include <QWidget>
#include <QMediaPlayer>
#include <QMediaPlaylist>
#include<QPointer>
#include<QLabel>

QT_BEGIN_NAMESPACE
class QAbstractItemView;
class QLabel;
class QMediaPlayer;
class QModelIndex;
class QPushButton;
class QSlider;
class QStatusBar;
class QVideoProbe;
class QVideoWidget;
class QAudioProbe;

QT_END_NAMESPACE

class PlaylistModel;
class HistogramWidget;
class PlayerControls;

class Player : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QString PlaySignal WRITE setPlaySignal)
    Q_PROPERTY(QString NextSignal WRITE setNextSignal)
    Q_PROPERTY(QString VolumeSignal WRITE setVolumeSignal)
    Q_PROPERTY(int PlayValue WRITE setPlayValue)
    Q_PROPERTY(int PauseValue WRITE setPauseValue)
    Q_PROPERTY(int NextValue WRITE setNextValue)
    Q_PROPERTY(int PreviousValue WRITE setPreviousValue)

public:
    explicit Player(QWidget *parent = nullptr);
    ~Player();

    bool isPlayerAvailable() const;

    void addToPlaylist(const QList<QUrl> &urls);
    void setCustomAudioRole(const QString &role);
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
    const signalInfo& getPlaySignal()const{return m_playSig;};
    const signalInfo& getNextSignal()const{return m_nextSig;};
    const signalInfo& getVolumeSignal()const{return m_volumeSig;};
    virtual void copyControl(PanelWidgetBase* control) override;
    int getPlayValue() const{return m_playValue;}
    int getPauseValue() const{return m_pauseValue;}
    int getNextValue() const{return m_nextValue;}
    void setCopyPlaySignal(const signalInfo& sig);
    void setCopyNextSignal(const signalInfo& sig);
    void setCopyVolumeSignal(const signalInfo& sig);
signals:
    void fullScreenChanged(bool fullScreen);

public slots:
    void setPlaySignal(const QString &playSignal);
    void setNextSignal(const QString &nextSignal);
    void setVolumeSignal(const QString &volumeSignal);
    void setPlayValue(const int &playValue)
    {
        m_playValue = playValue;
    }
    void setPauseValue(const int &pauseValue)
    {
        m_pauseValue = pauseValue;
    }
    void setNextValue(const int &nextValue)
    {
        m_nextValue = nextValue;
    }
    void setPreviousValue(const int &previousValue)
    {
        m_previousValue = previousValue;
    }

private slots:
    void open();
    void durationChanged(qint64 duration);
    void positionChanged(qint64 progress);
    void metaDataChanged();

    void previousClicked();

    void seek(int seconds);
    void jump(const QModelIndex &index);
    void playlistPositionChanged(int);

    void statusChanged(QMediaPlayer::MediaStatus status);
    void stateChanged(QMediaPlayer::State state);
    void bufferingProgress(int progress);
    void videoAvailableChanged(bool available);

    void displayErrorMessage();

    void showColorDialog();

private:
    void clearHistogram();
    void setTrackInfo(const QString &info);
    void setStatusInfo(const QString &info);
    void handleCursor(QMediaPlayer::MediaStatus status);
    void updateDurationInfo(qint64 currentInfo);
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    inline void setVolume(const double &volume);
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    void setvalue(const SigValueInfo& value) override;
    void changePlayerState();
    virtual void decreaseModuleCount(const int &subtrahend) override;

    QMediaPlayer *m_player = nullptr;
    QMediaPlaylist *m_playlist = nullptr;
    QVideoWidget *m_videoWidget = nullptr;
    QLabel *m_coverLabel = nullptr;
    QSlider *m_slider = nullptr;
    QLabel *m_labelDuration = nullptr;
    QPushButton *m_fullScreenButton = nullptr;
    QPushButton *m_colorButton = nullptr;
    QDialog *m_colorDialog = nullptr;
    QLabel *m_statusLabel = nullptr;
    QStatusBar *m_statusBar = nullptr;

    QLabel *m_labelHistogram = nullptr;
    HistogramWidget *m_videoHistogram = nullptr;
    HistogramWidget *m_audioHistogram = nullptr;
    QVideoProbe *m_videoProbe = nullptr;
    QAudioProbe *m_audioProbe = nullptr;

    PlaylistModel *m_playlistModel = nullptr;
    QAbstractItemView *m_playlistView = nullptr;
    QString m_trackInfo;
    QString m_statusInfo;
    qint64 m_duration;

    signalInfo m_playSig;
    signalInfo m_nextSig;
    signalInfo m_volumeSig;

    int m_playValue=1;
    double m_playLastPlayValue=0;
    int m_pauseValue=0;
    int m_nextValue=1;
    bool m_buttonReleased=true;
    int m_previousValue=0;
    bool m_previousButtonReleased=true;
    QPointer<PlayerControls> controls;
    double m_lastVolumeValue=0;
    int m_volume{50};
    static int sm_widgetCount;
    QString m_path{"C:/Users/lai/Desktop/media/"};
    QPointer<QSettings> m_set{nullptr};
    QLabel m_labelText;
};

#endif // PLAYER_H
