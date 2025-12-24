#include "appinputdialog.h"
#include "ui_appinputdialog.h"
#include <QLineEdit>
#include <QComboBox>

AppInputDialog::AppInputDialog(const QString &title, const QString &text, const QString &defaultInput, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AppInputDialog)
{
    ui->setupUi(this);

    QLineEdit *lineEdit = new QLineEdit(this);
    lineEdit->setText(defaultInput);
    connect(ui->okBtn,&QPushButton::clicked,this,&AppInputDialog::onGetTextOkBtnClicked);
    initControl(title,text,lineEdit,266);
}

AppInputDialog::AppInputDialog(const QString &title, const QString &text, const QStringList &items, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AppInputDialog)
{
    ui->setupUi(this);

    QComboBox *comboBox = new QComboBox(this);
    comboBox->addItems(items);
    connect(ui->okBtn,&QPushButton::clicked,this,&AppInputDialog::onGetItemOkBtnClicked);
    initControl(title,text,comboBox,166);
}

AppInputDialog::~AppInputDialog()
{
    delete ui;
}

QString AppInputDialog::getText(QWidget *parent, const QString &title, const QString &text, const QString &defaultInput,bool *ok)
{
    AppInputDialog a(title,text,defaultInput,parent);
    int ret = a.exec();
    if(ok)
    {
        *ok = (ret == QDialog::Accepted);
    }
    return a.m_inputText;
}

QString AppInputDialog::getItem(QWidget *parent, const QString &title, const QString &text, const QStringList &items,bool *ok)
{
    AppInputDialog a(title,text,items,parent);
    int ret = a.exec();
    if(ok)
    {
        *ok = (ret == QDialog::Accepted);
    }
    return a.m_inputText;
}

void AppInputDialog::initControl(const QString &title,const QString &text,QWidget *w,int width)
{
    setWindowFlags(this->windowFlags() | Qt::Drawer);
    setWindowTitle(title);
    ui->textLabel->setText(text);

    w->setFixedWidth(width);
    ui->controlLayout->addWidget(w);
    ui->controlLayout->addItem(new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

    m_inputControl = w;
}

void AppInputDialog::onGetTextOkBtnClicked()
{
    Q_ASSERT(m_inputControl);
    QLineEdit *lineEdit = static_cast<QLineEdit*>(m_inputControl);

    m_inputText = lineEdit->text();
    accept();
}

void AppInputDialog::onGetItemOkBtnClicked()
{
    Q_ASSERT(m_inputControl);
    QComboBox *comboBox = static_cast<QComboBox*>(m_inputControl);
    m_inputText = comboBox->currentText();
    accept();
}

void AppInputDialog::on_cancelBtn_clicked()
{
    reject();
}
