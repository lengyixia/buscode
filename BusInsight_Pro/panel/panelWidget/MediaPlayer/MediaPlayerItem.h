#pragma once
#include"PanelWidgetBase.h"
#include<QGraphicsVideoItem>
#include <QObject>
#include<QMediaPlayer>
class MediaPlayerItem : public QGraphicsVideoItem
{
    Q_OBJECT
public:
    explicit MediaPlayerItem(QGraphicsItem *parent=nullptr);

private:
    QMediaPlayer m_player;
    void initUI();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
};

