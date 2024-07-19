#pragma once
#include"PlayListModel.h"
#include"ui_MediaPlayer.h"
#include"PanelWidgetBase.h"
#include<QMainWindow>
#include<QMediaPlayer>
#include<QDir>
#include<QKeyEvent>
#include<QAbstractItemView>
#include<QModelIndex>
#include<QFile>
#include<QCloseEvent>
#include<QSettings>
#include<QSharedPointer>

namespace Ui
{
class MediaPlayer;
}
/**
 * @brief The MediaPlayer class 播放器主界面
 */
class MediaPlayer : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QString PlaySignal WRITE setPlaySignal)
    Q_PROPERTY(QString NextSignal WRITE setNextSignal)
    Q_PROPERTY(QString VolumeSignal WRITE setVolumeSignal)
public:
    explicit MediaPlayer(QWidget *parent = nullptr);
    ~MediaPlayer();

    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
    const signalInfo& getPlaySignal()const{return m_playSig;};
    const signalInfo& getNextSignal()const{return m_nextSig;};
    const signalInfo& getVolumeSignal()const{return m_volumeSig;};

private:
    QString m_path{"C:/Users/lai/Desktop/panel/"};
    QPointer<QSettings> m_set{nullptr};
    QSharedPointer<QDir> m_dir{nullptr};
    QSharedPointer<QFileInfoList> m_list{nullptr};
    Ui::MediaPlayer *ui{nullptr};
    QMediaPlayer *m_player{nullptr};
    QMediaPlaylist *m_playlist{nullptr};
    QVBoxLayout *m_layout{nullptr};
    PlaylistModel *m_playlistModel{nullptr};
    QAbstractItemView *m_playlistView{nullptr};
    int m_volume{50};
    int m_previousVolume{0};
    static int sm_widgetCount;
    signalInfo m_playSig;
    signalInfo m_nextSig;
    signalInfo m_volumeSig;

    void setPlayList();//加载指定路径下媒体文件到列表
    void initApp();
    void connectObj();
    void changePlayerState();
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    void setvalue(const SigValueInfo& value) override;
    //void setMediaValue(const SigValueInfo& value) override;

protected:
    void keyPressEvent(QKeyEvent* event) override;//按键控制音量和切换
    void mousePressEvent(QMouseEvent *event) override;
    void closeEvent(QCloseEvent* event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void metaDataAvailableChanged(bool available);
    void onVideoWidgetWheelEvent(QWheelEvent* event);//滚轮控制音量
    void on_toolButton_stop_clicked();
    void on_toolButton_previous_clicked();
    void on_toolButton_play_clicked();
    void on_toolButton_next_clicked();
    void updatePosition(qint64 position);//设置播放进度
    void on_horizontalSlider_sliderMoved(int position);
    void on_toolButton_volume_clicked();
    void on_toolButton_selectFolder_clicked();
    void on_toolButton_list_clicked();
    void on_horizontalSlider_volume_valueChanged(int value);

public slots:
    void jump(const QModelIndex &index);//开始播放选中的媒体
    void getFileDir();//文件列表右击选择媒体保存路径
    void showMediaList();//显示文件列表
    void setPlaySignal(const QString &playSignal);
    void setNextSignal(const QString &nextSignal);
    void setVolumeSignal(const QString &volumeSignal);
};
