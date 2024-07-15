#include "MediaPlayer.h"
#include <QApplication>
//注意：需要用qt5编译，不支持qt6
int main(int argc, char *argv[])
{
  QApplication a(argc, argv);

  MediaPlayer w;
  w.show();

  return a.exec();
}
