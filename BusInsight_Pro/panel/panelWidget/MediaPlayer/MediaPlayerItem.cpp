#include "MediaPlayerItem.h"
#include<QGraphicsSceneMouseEvent>

MediaPlayerItem::MediaPlayerItem(QGraphicsItem *parent):QGraphicsVideoItem(parent)
{
    initUI();
    m_player.setVideoOutput(this);
    m_player.setMedia(QUrl("C:/Users/lai/Desktop/media/爱，死亡和机器人.S01E04.WEBRIP.1080P.AC3.H264.特效中英双字@云中漫步.mkv"));
    m_player.play();
}

void MediaPlayerItem::initUI()
{
    auto playButton=new QGraphicsRectItem(this);
    playButton->setRect(0,0,20,20);
    playButton->setPos(size().width()/2,size().height());
    playButton->setBrush(QColor(0,255,0,100));
    playButton->show();
}

void MediaPlayerItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if(event->button()==Qt::RightButton)
    {
        QMenu menu;
        menu.addAction(tr("Configure"),[&]()
        {

        });
        menu.addAction(tr("Delete"),[&]()
        {
            this->deleteLater();
        });
        menu.exec(QCursor::pos());
    }
}
