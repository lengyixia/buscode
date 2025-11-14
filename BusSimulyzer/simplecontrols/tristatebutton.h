#ifndef TRISTATEBUTTON_H
#define TRISTATEBUTTON_H

#include <QPushButton>

//三态按钮
class TriStateButton : public QPushButton
{
    Q_OBJECT
public:
    TriStateButton(const QString &path,const QSize &iconsize,QWidget *parent = nullptr,bool showChecked = false)
        : QPushButton(parent)
    {
        QString styleStr = QString("QPushButton{background-color:#D1EEFF;border-radius:1px;}"
                                   "QPushButton:hover{background-color:#E5E5E5;}"
                                   "QPushButton:pressed{background-color:#CCCCCC;}");
        if(showChecked) styleStr += "QPushButton:checked{background-color:#CCCCCC;}";

        setStyleSheet(styleStr);
        setIcon(QIcon(path));
        setIconSize(iconsize);
        resize(iconsize);
        show();
    }
};

#endif // TRISTATEBUTTON_H
