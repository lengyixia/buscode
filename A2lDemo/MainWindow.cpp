#include "MainWindow.h"
#include "ui_MainWindow.h"
#include"lasaLog.h"
#include"lexer.h"
#include"a2lfile.h"
#include<QSettings>
#include<QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    initConnect();
    ui->widget->setA2lTreeModel(mp_a2lTreeModel);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_action_open_triggered()
{
    QSettings settings(qApp->organizationName(), qApp->applicationName());
    QString path = settings.value("currentA2lPath").toString();

    const QStringList files =
        QFileDialog::getOpenFileNames(this,
                                      tr("select an Asap file (A2L)"), path,
                                      tr("ASAP files (*.a2l);;all files (*.*)"));

    if (files.isEmpty())
    {
        statusBar()->showMessage(tr("Loading canceled"), 2000);
        writeOutput("action open new project : no file selected");
        return;
    }
    else
    {
        foreach (QString fileName, files)
        {
            openProject(fileName);
            ui->treeView_explorer->resizeColumnToContents(0);
        }
    }
}

void MainWindow::writeOutput(const QString &showContent)
{

    ui->statusbar->showMessage(showContent);
}

void MainWindow::openProject(const QString &fullA2lName)
{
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

    qint64 size = file.size();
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
    mp_a2lTreeModel=new A2lTreeModel{ui->treeView_explorer};

    mp_a2lTreeModel->addNode2RootNode(mp_a2lFile);
    //mp_a2lFile->addChildNode(mp_a2lFile->getProject());
    mp_a2lFile->getProject()->setParentNode(mp_a2lFile);
    mp_a2lFile->sortChildrensName();
    mp_a2lTreeModel->dataInserted(mp_a2lFile,mp_a2lFile->childNodes.indexOf(mp_a2lFile->getProject()));
    ui->treeView_explorer->setModel(mp_a2lTreeModel);
    ui->treeView_explorer->setColumnHidden(1,true);
    ui->widget->setA2lTreeModel(mp_a2lTreeModel);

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
        readSubset();
    }
}

void MainWindow::readSubset()
{
    if (mp_a2lFile)
    {
        PROJECT *project = mp_a2lFile->getProject();
        if (project)
        {
            QList<MODULE*> listModule = mp_a2lFile->getProject()->listModule();

            foreach (MODULE *module, listModule)
            {
                Node *fun = module->getNode("FUNCTION");
                Node *group = module->getNode("GROUP");
                Node *charac = module->getNode("CHARACTERISTIC");
                Node *axis_pts =  module->getNode("AXIS_PTS");

                if (fun)
                {
                    foreach (Node *subset, fun->childNodes)
                    {
                        bool found = false;
                        DEF_CHARACTERISTIC *def = (DEF_CHARACTERISTIC*)subset->getNode("DEF_CHARACTERISTIC");
                        if (def)
                        {
                            QStringList listDefChar = def->getCharList();
                            if (listDefChar.length() > 0)
                            {
                                found = true;
                            }

                            foreach(QString str, listDefChar)
                            {
                                CHARACTERISTIC *node = (CHARACTERISTIC*)charac->getNode(str);
                                if (node)
                                {
                                    node->setSubset((FUNCTION*)subset);
                                }
                                else
                                {
                                    AXIS_PTS *node = (AXIS_PTS*)axis_pts->getNode(str);
                                    if (node)
                                    {
                                        node->setSubset((FUNCTION*)subset);
                                    }
                                }
                            }
                        }
                        else
                        {
                            REF_CHARACTERISTIC *ref = (REF_CHARACTERISTIC*)subset->getNode("REF_CHARACTERISTIC");
                            if (ref)
                            {
                                QStringList listDefChar = ref->getCharList();
                                if (listDefChar.length() > 0)
                                {
                                    found = true;
                                }

                                foreach(QString str, listDefChar)
                                {
                                    CHARACTERISTIC *node = (CHARACTERISTIC*)charac->getNode(str);
                                    if (node)
                                    {
                                        node->setSubset((FUNCTION*)subset);
                                    }
                                    else
                                    {
                                        AXIS_PTS *node = (AXIS_PTS*)axis_pts->getNode(str);
                                        if (node)
                                        {
                                            node->setSubset((FUNCTION*)subset);
                                        }
                                    }
                                }
                            }
                        }

                        if (!found)
                        {
                            if (group)
                            {
                                GGROUP *grp = (GGROUP*)group->getNode(subset->name);
                                if (grp)
                                {
                                    DEF_CHARACTERISTIC *def = (DEF_CHARACTERISTIC*)grp->getNode("DEF_CHARACTERISTIC");
                                    if (def)
                                    {
                                        QStringList listDefChar = def->getCharList();
                                        if (listDefChar.length() > 0)
                                        {
                                            found = true;
                                        }

                                        foreach(QString str, listDefChar)
                                        {
                                            CHARACTERISTIC *node = (CHARACTERISTIC*)charac->getNode(str);
                                            if (node)
                                            {
                                                node->setSubset((FUNCTION*)subset);
                                            }
                                            else
                                            {
                                                AXIS_PTS *node = (AXIS_PTS*)axis_pts->getNode(str);
                                                if (node)
                                                {
                                                    node->setSubset((FUNCTION*)subset);
                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        REF_CHARACTERISTIC *ref = (REF_CHARACTERISTIC*)grp->getNode("REF_CHARACTERISTIC");
                                        if (ref)
                                        {
                                            QStringList listDefChar = ref->getCharList();
                                            if (listDefChar.length() > 0)
                                            {
                                                found = true;
                                            }

                                            foreach(QString str, listDefChar)
                                            {
                                                CHARACTERISTIC *node = (CHARACTERISTIC*)charac->getNode(str);
                                                if (node)
                                                {
                                                    node->setSubset((FUNCTION*)subset);
                                                }
                                                else
                                                {
                                                    AXIS_PTS *node = (AXIS_PTS*)axis_pts->getNode(str);
                                                    if (node)
                                                    {
                                                        node->setSubset((FUNCTION*)subset);
                                                    }
                                                }
                                            }
                                        }
                                    }

                                }
                                else
                                {

                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void MainWindow::initConnect()
{
    connect(ui->treeView_explorer,&A2lTreeView::sigDragedIndex,ui->widget,&MCWidget::onDragedIndex);
}

