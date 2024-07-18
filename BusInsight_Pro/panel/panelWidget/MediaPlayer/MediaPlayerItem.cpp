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
    playButton->setFlags(QGraphicsPathItem::ItemIsSelectable|
                     QGraphicsItem::ItemIsFocusable|
                     QGraphicsItem::ItemIsPanel|
                     QGraphicsItem::ItemClipsToShape);
    playButton->setRect(0,0,20,20);
    auto playPos=mapToScene(pos());//QPoint(pos().x()+size().width()/2,pos().y()+size().height());
    auto width=size().width();
    auto height=size().height();
    playPos.setX(playPos.x()+width/2-playButton->rect().width()/2);
    playPos.setY(playPos.y()+height-playButton->rect().height()-10);
    playButton->setPos(mapToScene(playPos));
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
