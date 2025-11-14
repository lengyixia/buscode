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
    QFile file{":/resource/BusSimulyzerPy/help.html"};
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

void HelpDialog::scrollToStr(const QString &content)
{
    ui->textBrowserContent->scrollToAnchor(content);
}

QString HelpDialog::getHelpContent()
{
    return ui->textBrowserContent->toPlainText();
}

void HelpDialog::on_lineEditFilter_editingFinished()
{
    ui->textBrowserContent->find(ui->lineEditFilter->text());
}

void HelpDialog::initUi()
{
    setWindowFlags(windowFlags()& ~Qt::WindowContextHelpButtonHint|Qt::WindowMinMaxButtonsHint);

    // 加载JSON文件
    QFile file(":/resource/BusSimulyzerPy/help.json");
    if (file.exists()) {
        qDebug() << "资源文件存在";
    } else {
        qDebug() << "资源文件不存在！";
    }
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
    ui->splitter->setSizes(QList<int>()<<1000<<4000);
    ui->splitter->setStretchFactor(0,1);
    ui->splitter->setStretchFactor(1,4);
}

void HelpDialog::on_treeWidgetContents_itemClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column);
    if(nullptr==item)
    {
        return;
    }
    ui->textBrowserContent->scrollToAnchor(item->text(0));
}

void HelpDialog::on_lineEditFilter_textChanged(const QString &arg1)
{
    pythonIDE::filterTreeWidget(arg1,ui->treeWidgetContents);
}
