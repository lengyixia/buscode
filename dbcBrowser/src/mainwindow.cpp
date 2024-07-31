#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QLayout>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setAcceptDrops(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

DbWindow *MainWindow::createDbWindow()
{
    DbWindow *child = new DbWindow;
    QMdiSubWindow *subWindow = ui->m_maMain->addSubWindow(child);
    subWindow->setWindowState(Qt::WindowMaximized);

    return child;
}

QMdiSubWindow *MainWindow::findDbWindow(const QString &fileName)
{
    QString canonicalFilePath = QFileInfo(fileName).canonicalFilePath();

    foreach (QMdiSubWindow *window, ui->m_maMain->subWindowList()) {
        DbWindow *child = qobject_cast<DbWindow *>(window->widget());
        if (child->currentFile() == canonicalFilePath)
            return window;
    }
    return 0;
}

void MainWindow::openDbFile(const QString fileName)
{
    qDebug()<<"filename:"<<fileName;
	QString fullFileName = fileName;
	if (fullFileName.isEmpty() || (!QFile::exists(fullFileName))) {
        qDebug()<<fullFileName<<QFile::exists(fullFileName);
     	fullFileName = QFileDialog::getOpenFileName(this,
            tr("Open"), QString(), tr("DBC Database (*.dbc);;DBC Database (*.arxml);;All Files (*.*)"));

    	if (fullFileName.isEmpty())
        	return;
	}
	
    QMdiSubWindow *existing = findDbWindow(fullFileName);
    if (existing) {
        ui->m_maMain->setActiveSubWindow(existing);
        return;
    }

    DbWindow *child = createDbWindow();
    connect(child, &DbWindow::statusEvent, this, &MainWindow::setStatusBarText);

    if (child->loadFile(fullFileName)) {
        statusBar()->showMessage(tr("File Loaded"), 2000);
        child->show();
    } else {
        child->close();
    }

}

void MainWindow::on_m_actOpen_triggered()
{
    openDbFile();
}

void MainWindow::setStatusBarText(const QString& msg)
{
    statusBar()->showMessage(msg);
}

void MainWindow::dragEnterEvent(QDragEnterEvent *event)
{
    if(event->mimeData()->hasFormat("text/uri-list"))
        event->acceptProposedAction();
}

void MainWindow::dropEvent(QDropEvent *event)
{
    QList<QUrl> urls=event->mimeData()->urls();
    if(urls.isEmpty())return ;
    QString fileName=urls.first().toLocalFile();
    if(fileName.isEmpty())return ;

    openDbFile(fileName);
}
