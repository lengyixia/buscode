#include "appmessagebox.h"
#include "ui_appmessagebox.h"
#include <QPushButton>

AppMessageBox::AppMessageBox(const QString &title, const QString &content, const ButtonNames &btnNames, const QString &iconPath, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AppMessageBox),clickValue(No)
{
    ui->setupUi(this);
    setWindowFlags(this->windowFlags() | Qt::Drawer);
    setWindowTitle(title);
    ui->contentLabel->setText(content);
    ui->iconLabel->setPixmap(QPixmap(iconPath).scaled(50,50,Qt::KeepAspectRatio, Qt::SmoothTransformation));

    for(int i =0;i<btnNames.size();++i)
    {
        QPushButton *btn = new QPushButton(btnNames[i].first,this);
        btn->setProperty("Value",btnNames[i].second);
        ui->btnLayout->addWidget(btn);
        connect(btn,&QPushButton::clicked,this,&AppMessageBox::onBtnClicked);
    }
}

AppMessageBox::~AppMessageBox()
{
    delete ui;
}

ButtonValue AppMessageBox::information(QWidget *parent, const QString &title, const QString &content, const ButtonNames &btnNames)
{
    AppMessageBox m(title,content,btnNames,":/resource/images/messageBox/infomation.png",parent);
    m.exec();
    return m.clickValue;
}

ButtonValue AppMessageBox::question(QWidget *parent, const QString &title, const QString &content, const ButtonNames &btnNames)
{
    AppMessageBox m(title,content,btnNames,":/resource/images/messageBox/question.png",parent);
    m.exec();
    return m.clickValue;
}

ButtonValue AppMessageBox::warning(QWidget *parent, const QString &title, const QString &content, const ButtonNames &btnNames)
{
    AppMessageBox m(title,content,btnNames,":/resource/images/messageBox/warning.png",parent);
    m.exec();
    return m.clickValue;
}

ButtonValue AppMessageBox::critical(QWidget *parent, const QString &title, const QString &content, const ButtonNames &btnNames)
{
    AppMessageBox m(title,content,btnNames,":/resource/images/messageBox/critical.png",parent);
    m.exec();
    return m.clickValue;
}

void AppMessageBox::onBtnClicked()
{
    QPushButton *btn = static_cast<QPushButton*>(sender());
    Q_ASSERT(btn);
    clickValue = ButtonValue(btn->property("Value").toInt());
    close();
}
