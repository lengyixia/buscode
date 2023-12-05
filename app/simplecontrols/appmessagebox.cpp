#include "appmessagebox.h"
#include "ui_appmessagebox.h"
#include <QPushButton>

AppMessageBox::AppMessageBox(const QString &title, const QString &content, const QStringList &btnNames, const QString &iconPath, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AppMessageBox)
{
    ui->setupUi(this);
    setWindowFlags(this->windowFlags() | Qt::Drawer);
    setWindowTitle(title);
    ui->contentLabel->setText(content);
    ui->iconLabel->setPixmap(QPixmap(iconPath).scaled(50,50,Qt::KeepAspectRatio, Qt::SmoothTransformation));

    for(int i =0;i<btnNames.size();++i)
    {
        QPushButton *btn = new QPushButton(btnNames[i],this);
        ui->btnLayout->addWidget(btn);
        connect(btn,&QPushButton::clicked,this,&AppMessageBox::onBtnClicked);
    }
}

AppMessageBox::~AppMessageBox()
{
    delete ui;
}

QString AppMessageBox::information(QWidget *parent, const QString &title, const QString &content, const QStringList &btnNames)
{
    AppMessageBox m(title,content,btnNames,":/resource/simplecontrols/infomation.png",parent);
    m.exec();
    return m.m_selectText;
}

QString AppMessageBox::question(QWidget *parent, const QString &title, const QString &content, const QStringList &btnNames)
{
    AppMessageBox m(title,content,btnNames,":/resource/simplecontrols/question.png",parent);
    m.exec();
    return m.m_selectText;
}

QString AppMessageBox::warning(QWidget *parent, const QString &title, const QString &content, const QStringList &btnNames)
{
    AppMessageBox m(title,content,btnNames,":/resource/simplecontrols/warning.png",parent);
    m.exec();
    return m.m_selectText;
}

QString AppMessageBox::critical(QWidget *parent, const QString &title, const QString &content, const QStringList &btnNames)
{
    AppMessageBox m(title,content,btnNames,":/resource/simplecontrols/critical.png",parent);
    m.exec();
    return m.m_selectText;
}

void AppMessageBox::onBtnClicked()
{
    QPushButton *btn = static_cast<QPushButton*>(sender());
    Q_ASSERT(btn);
    m_selectText = btn->text();
    close();
}
