#include "mainwindow.h"
#include "arxmlfile.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
//    DingYuArxml::ArxmlFile *ar=new DingYuArxml::ArxmlFile("C:/Users/wangjian/Desktop/arxml/.arxml");
//    ar->init();
//    std::vector<std::string> serviceInterfaceNames;
//    ar->getAllServiceInterfaceNames(serviceInterfaceNames);
//    std::shared_ptr<InterfaceInformation> info;
//    ar->getServiceInterfaceInformation("AutoHoldFctService",info);
//    for(std::string s: serviceInterfaceNames)
//    {
//        std::cout<<s<<std::endl;
//    }
    return a.exec();
}
