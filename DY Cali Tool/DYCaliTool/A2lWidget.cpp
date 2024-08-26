#include"A2lWidget.h"
#include"ui_A2lWidget.h"
#include"lasaLog.h"
#include"lexer.h"
#include"a2lfile.h"
#include<QSettings>
#include<QFileDialog>

A2lWidget::A2lWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::A2lWidget)
{
    ui->setupUi(this);
    QList<int> stretch{3,1};
    // ui->splitter_treeAndInfo->setSizes(stretch);
    // ui->splitter_sourceCode->setSizes(stretch);
}

A2lWidget::~A2lWidget()
{
    delete ui;
}

void A2lWidget::on_pushButton_setA2lFile_clicked()
{
    QSettings settings(qApp->organizationName(), qApp->applicationName());
    QString path = settings.value("currentA2lPath").toString();

    auto fileName =QFileDialog::getOpenFileName(this,
                                      tr("select an Asap file (A2L)"), path,
                                      tr("ASAP files (*.a2l);;all files (*.*)"));

    if (fileName.isEmpty())
    {
        printToUi(tr("Loading canceled"));
        printToUi("action open new project : no file selected");
        return;
    }
    else
    {
        openProject(fileName);
        QFileInfo info{fileName};
        settings.setValue("currentA2lPath",info.path());

        ui->treeView_a2l->resizeColumnToContents(0);
    }
}

void A2lWidget::printToUi(const QString &info)
{
    ui->textBrowser_info->append("-->"+info);
}

void A2lWidget::openProject(const QString &fullA2lName)
{
    ui->label_fileName->setText(fullA2lName);
    //update currentA2lPath
    QSettings settings(qApp->organizationName(), qApp->applicationName());
    QString currentA2lPath = QFileInfo(fullA2lName).absolutePath();
    settings.setValue("currentA2lPath", currentA2lPath);

    //open the selected file
    QFile file(fullA2lName);
    if (!file.open(QIODevice::ReadOnly))
    {
        sabug<<tr("Cannot read file").arg(fullA2lName);
        return;
    }

    QString str;
    while (!file.atEnd())
        str.append(file.readLine());
    //ui->textBrowser_sourceCode->append(str);

    //qint64 size = file.size();
    file.close();

    //Start tokenizer Quex or myLex
    QStringList *errorList = 0;

    //save the buffer into a qtextstream  for my lexer
    QTextStream in(&str);

    //start the tokeniser myLex
    auto lexer = new A2lLexer(in);
    //connect(lexer, &A2lLexer::returnedToken, this, &A2l::updateProgressOpenMp, Qt::DirectConnection);
    lexer->initialize();
    errorList = new QStringList();

    //create an ASAP2 file Node to start parsing the complete a2l
    mp_a2lFile = new A2LFILE(0, lexer, errorList, fullA2lName);
    mp_a2lTreeModel=new A2lTreeModel{ui->treeView_a2l};

    mp_a2lTreeModel->addNode2RootNode(mp_a2lFile);
    //mp_a2lFile->addChildNode(mp_a2lFile->getProject());
    mp_a2lFile->getProject()->setParentNode(mp_a2lFile);
    mp_a2lFile->sortChildrensName();
    mp_a2lTreeModel->dataInserted(mp_a2lFile,mp_a2lFile->childNodes.indexOf(mp_a2lFile->getProject()));
    ui->treeView_a2l->setModel(mp_a2lTreeModel);
    ui->treeView_a2l->setColumnHidden(1,true);
    //ui->widget->setA2lTreeModel(mp_a2lTreeModel);

    // show error
    if (errorList->isEmpty())
    {
        sabug<<"file parsed with success ...";
        //is_Ok = true;
    }
    else
    {
        sabug<<"Error:"<<errorList;
    }
    if(mp_a2lFile)
    {
        //readSubset();
    }
}

