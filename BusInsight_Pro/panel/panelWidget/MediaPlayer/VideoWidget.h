#pragma once
#include<QVideoWidget>
#include<QWidget>
#include<QKeyEvent>
#include<QWidget>
#include<QObject>

class VideoWidget : public QVideoWidget
{
  Q_OBJECT
public:
  explicit VideoWidget(QWidget* parent = nullptr);

signals:
  void pressEvent(QKeyEvent *event);
  void mouseWheel(QWheelEvent* event);

protected:
  void keyPressEvent(QKeyEvent* event);
  void mouseDoubleClickEvent(QMouseEvent *event);
  void wheelEvent(QWheelEvent* event);
};
