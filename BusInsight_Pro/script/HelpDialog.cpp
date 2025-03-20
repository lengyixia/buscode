#include"HelpDialog.h"
#include"ui_HelpDialog.h"
#include"lasaLog.h"
#include"pythonIDE.h"
#include<QFile>
#include<QJsonDocument>
#include<QJsonObject>
#include<QJsonArray>

HelpDialog::HelpDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HelpDialog)
{
    ui->setupUi(this);
    initUi();
    QFile file{":/resource/SapaPyLib_Jedi/SCHD02-Operator.html"};
    if(!file.open(QIODevice::ReadOnly))
    {
        sabug<<"open failed.";
    }
    setAttribute(Qt::WA_DeleteOnClose);
    ui->textBrowserContent->setHtml(file.readAll());
}

HelpDialog::~HelpDialog()
{
    delete ui;
}

void HelpDialog::on_lineEditFilter_editingFinished()
{
    ui->textBrowserContent->find(ui->lineEditFilter->text());
}

void HelpDialog::initUi()
{
    setWindowFlags(windowFlags()& ~Qt::WindowContextHelpButtonHint);

    // 加载JSON文件
    QFile file(":/resource/SapaPyLib_Jedi/help.json");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open JSON file.";
        return ;
    }
    QByteArray jsonData = file.readAll();
    file.close();
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
    QJsonObject bookObj = jsonDoc.object()["book"].toObject();
    // 填充QTreeWidget
    pythonIDE::loadTableOfContents(bookObj, ui->treeWidgetContents);
}

void HelpDialog::on_treeWidgetContents_itemClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column);
    if(nullptr==item)
    {
        return;
    }
    ui->textBrowserContent->scrollToAnchor("specificSection5");
}
