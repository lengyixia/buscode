#include "mainwindow.h"

#include <QApplication>
#include "wizbus_basic.h"
#include "channel.h"
#include "busdataframe.h"

//注册自定义类型的信号
void registerAll()
{
    qRegisterMetaType<std::vector<std::shared_ptr<wizbus::RxDataMessage>>>("std::vector<std::shared_ptr<wizbus::RxDataMessage>>");
    qRegisterMetaType<QList<Channel>>("QList<Channel>");
    qRegisterMetaType<std::vector<std::shared_ptr<BusDataFrame>>>("std::vector<std::shared_ptr<BusDataFrame>>");
}

int main(int argc, char *argv[])
{
    registerAll();
    wbLibInit();
    QApplication a(argc, argv);
    a.setFont(QFont("等线",9));
    int ret = 0;
    {
        MainWindow w;
        w.showMaximized();
        w.show();
        ret = a.exec();
    }
    wbLibExit();
    return ret;
}
