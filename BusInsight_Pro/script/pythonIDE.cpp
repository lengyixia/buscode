#include "pythonIDE.h"
#include "ui_pythonIDE.h"
#include "pythonCodeTextedit.h"
#include "qsciscintilla.h"
#include "qscilexerpython.h"
#include "qsciapis.h"
#include "script/bscore.h"
#include "PythonQtScriptingConsole.h"
#include "databasemanager.h"
#include "appconfig.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QTextCodec>
#include <QAction>
#include <QDebug>
#include <QKeyEvent>
#include <QVBoxLayout>
#include "appsingleton.h"
#include "qsciscintilla.h"
#include "appmessagebox.h"
#include <QFontMetrics>

extern bool isChinese;
pythonIDE::pythonIDE(QWidget *parent,int cannum,int linnum,int frnum) :
    QMainWindow(parent),
    CANNums(cannum),
    LINNums(linnum),
    FRNums(frnum),
    ui(new Ui::pythonIDE)
{
    ui->setupUi(this);

    /// @date: 2023.04.23 change by laiyh
    /// @brief:设定固定的字体大小
    QFont font;
    font.setPixelSize(16);
    this->setFont(font);

    QString rootPath = QDir::homePath() + "/AppData/Local/SapaProject/python/";

    QDir dir(rootPath);
    if (!dir.exists()) {
        dir.mkpath(rootPath);
    }

    bool ok = QFile::copy(QDir::currentPath()+"/SapaPyLib.py", QDir::homePath() + "/AppData/Local/SapaProject/python/SapaPyLib.py");
    if (!ok) {
        qInfo()<<"Copy file fail!";
    }

    BsCore &bscore = AppSingleton<BsCore>::instance();
    m_testConsole = bscore.container()->createNewConsole(this, Qt::WindowMinMaxButtonsHint);
    m_testConsole->setReadOnly(true);

    ui->gbConsole->layout()->addWidget(m_testConsole);
    ui->spCode->setStretchFactor(0, 1);
    ui->spCode->setStretchFactor(1, 4);
    ui->spCode->setStretchFactor(2, 1);

    //后续使用右侧treeWidget时删除此句
    ui->twDatabase->setVisible(false);

    ui->spAll->setStretchFactor(0, 4);
    ui->spAll->setStretchFactor(1, 1);

    QWidget *empty1 = new QWidget();
    empty1->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QPushButton *openDemoButton = new QPushButton(this);
    openDemoButton->setText(tr("Open Demos"));

    cmb = new QComboBox(this);
    cmb->clear();
    for (int i = 0;i<CANNums;i++)
    {
        cmb->addItem(QString("CAN-%1").arg(i+1));
    }
    for (int i = 0;i<LINNums;i++)
    {
        cmb->addItem(QString("LIN-%1").arg(i+1));
    }
    for( int i = 0;i<FRNums;i++)
    {
        cmb->addItem(QString("FlexRay-%1").arg(i+1));
    }

    ui->toolBar->addWidget(empty1);
    ui->toolBar->addWidget(cmb);
    ui->toolBar->addWidget(openDemoButton);

    connect(m_testConsole, &PythonQtScriptingConsole::error, this, &pythonIDE::notifyErrorLine);
    connect(ui->twCodeWindow, &QTabWidget::tabCloseRequested, this, &pythonIDE::closeOneTabWidget);
    connect(openDemoButton, &QPushButton::clicked, this, &pythonIDE::openDemos);
    connect(this, &pythonIDE::setAction, this, &pythonIDE::changeActionStatus);
    connect(ui->lwImport, &QListWidget::itemDoubleClicked, this, &pythonIDE::handleItemClicked);
    connect(ui->lwImport, &QListWidget::itemClicked,this,&pythonIDE::handleItemClicked);
    connect(cmb,&QComboBox::currentTextChanged,&bscore,&BsCore::getCurChannel);
    ui->twCodeWindow->addTab(creatOneCodeEdit(), "new0.sapy");
}

void pythonIDE::updateCAN(int nums)
{
    CANNums = nums;
    cmb->clear();
    for (int i = 0;i<CANNums;i++)
    {
        cmb->addItem(QString("CAN-%1").arg(i+1));
    }
    for (int i = 0;i<LINNums;i++)
    {
        cmb->addItem(QString("LIN-%1").arg(i+1));
    }
    for (int i=0;i<FRNums;i++)
    {
        cmb->addItem(QString("FlexRay-%1").arg(i+1));
    }
}

void pythonIDE::updateLIN(int nums)
{
    LINNums = nums;
    cmb->clear();
    for (int i = 0;i<CANNums;i++)
    {
        cmb->addItem(QString("CAN-%1").arg(i+1));
    }
    for (int i = 0;i<LINNums;i++)
    {
        cmb->addItem(QString("LIN-%1").arg(i+1));
    }
    for (int i=0;i<FRNums;i++)
    {
        cmb->addItem(QString("FlexRay-%1").arg(i+1));
    }
}

void pythonIDE::updateFr(int nums)
{
    FRNums = nums;
    cmb->clear();
    for (int i = 0;i<CANNums;i++)
    {
        cmb->addItem(QString("CAN-%1").arg(i+1));
    }
    for (int i = 0;i<LINNums;i++)
    {
        cmb->addItem(QString("LIN-%1").arg(i+1));
    }
    for (int i = 0;i < FRNums;i++)
    {
        cmb->addItem(QString("FlexRay-%1").arg(i+1));
    }
}

//python语法自动补全
QsciScintilla *pythonIDE::creatOneCodeEdit()
{
    qDebug() << "Creating code editor...";

    // 创建 QsciScintilla 对象
    QsciScintilla *codeEdit = new QsciScintilla();

    // 设置 Python 语法高亮
    QsciLexerPython *textLexer = new QsciLexerPython; // 创建一个词法分析器
    codeEdit->setLexer(textLexer); // 设置词法分析器

    // 启用常用快捷键
    codeEdit->setShortcutEnabled(QKeySequence::Copy, true);
    codeEdit->setShortcutEnabled(QKeySequence::Paste, true);
    codeEdit->setShortcutEnabled(QKeySequence::Save, true);
    codeEdit->setShortcutEnabled(QKeySequence::Cut, true);
    codeEdit->setShortcutEnabled(QKeySequence::Undo, true);
    codeEdit->setShortcutEnabled(QKeySequence::Redo, true);
    codeEdit->setShortcutEnabled(QKeySequence::ZoomIn, true);
    codeEdit->setShortcutEnabled(QKeySequence::ZoomOut, true);
    codeEdit->setShortcutEnabled(QKeySequence::Find, true);
    codeEdit->setShortcutEnabled(QKeySequence::SelectAll, true);

    qDebug() << "Shortcuts enabled.";

    // 设置行号提示
    codeEdit->setMarginType(0, QsciScintilla::NumberMargin); // 设置编号为0的页边显示行号
    codeEdit->setMarginType(1, QsciScintilla::TextMargin);
    codeEdit->setMarginsFont(QFont("Courier New"));
    codeEdit->setMarginLineNumbers(0, true); // 启用行号

    // 设置页边宽度
    codeEdit->setMarginWidth(0, 15 + fontMetrics().horizontalAdvance('9'));

    // 设置页边字体
    QFont margin_font;
    margin_font.setFamily("SimSun");
    margin_font.setPointSize(11);
    codeEdit->setMarginsFont(margin_font);

    // 设置代码编辑器字体
    codeEdit->setFont(QFont("Courier New"));

    // 设置自动补全
    codeEdit->setAutoCompletionSource(QsciScintilla::AcsAll); // 自动补全所有地方出现的
    codeEdit->setAutoCompletionCaseSensitivity(false); // 不区分大小写
    codeEdit->setAutoCompletionThreshold(1); // 每输入一个字符就出现自动补全提示

    // 设置编码为 UTF-8
    codeEdit->SendScintilla(QsciScintilla::SCI_SETCODEPAGE, QsciScintilla::SC_CP_UTF8);

    // 设置代码折叠
    codeEdit->setFolding(QsciScintilla::CircledTreeFoldStyle);
    codeEdit->setFoldMarginColors(Qt::gray, Qt::lightGray);

    // 设置 Tab 宽度
    codeEdit->SendScintilla(QsciScintilla::SCI_SETTABWIDTH, 4);

    // 添加编码注释
    codeEdit->append("#coding = utf-8\n");

    // 设置代码提示
    QsciAPIs *pythonApis = new QsciAPIs(textLexer);
    pythonApis->load(":/resource/python_tips/Python-3.8.api");
    pythonApis->prepare();
    updateApisDatabase(pythonApis);

    // 连接信号和槽
    connect(codeEdit, &QsciScintilla::linesChanged, this, &pythonIDE::updateLineNumberWidth);
    connect(codeEdit, &QsciScintilla::textChanged, this, &pythonIDE::textModified);
    connect(&AppSingleton<DataBaseManager>::instance(), &DataBaseManager::networkDbUpdated, this, &pythonIDE::handleDatabaseUpdated);

    qDebug() << "Code editor created successfully.";

    return codeEdit;
}

QString pythonIDE::LoadFile(const QString &fileName)
{
    QFile file(fileName);
    qInfo() << fileName;

    // 检查文件是否可以打开
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        QMessageBox::warning(this, tr("pythonIDE"), tr("Cannot read file %1:\n%2.")
                                                 .arg(fileName, file.errorString()));
        return QByteArray(); // 返回空的 QByteArray
    }

    QTextStream in(&file);

    // 设置等待光标
    QApplication::setOverrideCursor(Qt::WaitCursor);
    QString text = in.readAll(); // 读取所有文件内容
    QApplication::restoreOverrideCursor();

    // 关闭文件
    file.close();

    // 使用 UTF-8 编码将 QString 转换为 QByteArray
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    QByteArray encodedString = codec->fromUnicode(text);

    return encodedString; // 返回编码后的 QByteArray
}

bool pythonIDE::loadPythonFile(const QString &filePath, QsciAPIs *apis)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    while (!file.atEnd()) {
        QByteArray line = file.readLine().simplified();
        if (line.startsWith("def")) {
            QString lineStr = QString::fromUtf8(line);
            int startIndex = lineStr.indexOf("def") + 4;
            int endIndex = lineStr.indexOf('(', startIndex);
            if (endIndex > startIndex) {
                QString funcName = lineStr.mid(startIndex, endIndex - startIndex);
                apis->add(funcName.trimmed());
            }
        }
    }
    file.close();
    return true;
}

QString pythonIDE::removeTempPy(const QString &fileName)
{
    QFileInfo fileInfo(fileName);
    if (fileInfo.exists() && fileInfo.isFile()) {
        if (QFile::remove(fileName)) {
            return QString("File %1 removed successfully.").arg(fileName);
        } else {
            return QString("Failed to remove file %1.").arg(fileName);
        }
    } else {
        return QString("File %1 does not exist.").arg(fileName);
    }
}

void pythonIDE::setText(QString filePath)
{
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");//或者"GBK",不分大小写
    QTextCodec::setCodecForLocale(codec);
    QStringList filePathList = filePath.split('/');
    QString fileName = filePathList.at(filePathList.size() - 1);
    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
    for (int i = 0; i < ui->twCodeWindow->count(); i++) {
       QString tabText = ui->twCodeWindow->tabText(i);
        if (tabText.at(tabText.size() - 1) == '*') {
            tabText.chop(1);
        }
        if (tabText == fileName) {   //如果文件已经打开
            ui->twCodeWindow->setCurrentIndex(i);
            return;
        }
    }
    //设置文件标题
    if (codeEdit->text() == "#coding = utf-8\n")
    {
        ui->twCodeWindow->setTabText(ui->twCodeWindow->currentIndex(), fileName);
    } else {
        codeEdit = creatOneCodeEdit();
        int index = ui->twCodeWindow->addTab(codeEdit, fileName);
        ui->twCodeWindow->setCurrentIndex(index);
    }
    codeEdit->clear();
    codeEdit->setFilePath(filePath);
    QString text = LoadFile(filePath);
    if (!text.startsWith("#coding")) {
        codeEdit->append("#coding = utf-8\n");
    }
    codeEdit->append(text);
    if (fileName.endsWith(".py")) {
        codeEdit->SendScintilla(QsciScintilla::SCI_SETREADONLY, true);
    } else {
        bool isReadOnly = codeEdit->SendScintilla(QsciScintilla::SCI_GETREADONLY);
        if (isReadOnly)
            codeEdit->SendScintilla(QsciScintilla::SCI_SETREADONLY, false);
    }
}

void pythonIDE::closeOneTabWidget(int index)
{

    saveFile(ui->twCodeWindow->currentIndex());
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << ui->twCodeWindow->tabBar()->count();
    deleteItem(index);
    if (ui->twCodeWindow->tabBar()->count() == 1) {
        QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(index));
        codeEdit->clear();
        codeEdit->setFilePath("");
        ui->twCodeWindow->setTabText(0, "new0.sapy");
        codeEdit->append("#coding = utf-8\n");
    } else {
        ui->twCodeWindow->removeTab(index);
    }
}

void pythonIDE::deleteItem(int index)
{
    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(index));
    QString filePath = codeEdit->getFilePath(); // 获取当前要关闭的标签页的文件路径
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << filePath;
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << ui->lwImport->count();
    for (int i = 0; i < ui->lwImport->count(); ++i) {
        QListWidgetItem* item = ui->lwImport->item(i);
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << item->text();
        if(filePath.contains(item->text()))
        {
            if (item != nullptr) {
                qInfo()<<item->data(Qt::UserRole).toString();
                QFile file(item->data(Qt::UserRole).toString());
                file.close();
                file.remove();
                ui->lwImport->takeItem(ui->lwImport->row(item));
            }
        }
    }
}

void pythonIDE::loadCompleteFile(QString filePath)
{
    QFile file(filePath);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        qInfo() << "打开失败: " << filePath;
        return;
    }
    qInfo() << "打开成功: " << filePath;

    QColor color;
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

    while (!file.atEnd()) {
        QString line = QString::fromUtf8(file.readLine()).trimmed();
        if (line.startsWith("#")) {
            color = QColor(line.mid(1));
            continue;
        }
        if (!line.isEmpty()) {
            m_keyWords << line;
            m_keyWordsColor.insert(line, color);
        }
    }
    file.close();
    QApplication::restoreOverrideCursor();

    pythonCodeTextEdit *codeEdit = dynamic_cast<pythonCodeTextEdit *>(ui->twCodeWindow->currentWidget());
    if (codeEdit) {
        codeEdit->setKeyWords(m_keyWordsColor, m_keyWords);
    }

    qInfo() << "关键字: " << m_keyWords;
}

/*
//void pythonIDE::completeDatabase(QString wordUnderCursor)
//{
//    //先测试CAN1;

//    Vector::DBC::Network *DBCNetwork = DataBaseManager::Instance()->getDbcNetwork(0);
//    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
//    QsciAPIs *apisDatabase = reinterpret_cast<QsciAPIs *>(codeEdit->lex()->getApiSetDatabase());
//    apisDatabase->clear();
////    codeEdit-
//    if (wordUnderCursor.startsWith("$") && !wordUnderCursor.contains('.')){
//        QString word = wordUnderCursor.mid(1);
//        for (auto node : DBCNetwork->nodes) {
//            apisDatabase->add('$' + node.name);
//        }
//    } else if (wordUnderCursor.startsWith("$") && wordUnderCursor.contains('.')) {
//        QStringList temp = wordUnderCursor.split('.');
//        if (temp.size() == 2) {  //message
//            Vector::DBC::Node node;
//            if (isNodeName(temp[0].mid(1), node)) {
//                for (auto message : node.messages) {
//                    apisDatabase->add(message.name);
//                }
//            }
//        } else if (temp.size() == 3) { //signal
//            Vector::DBC::Node node;
//            Vector::DBC::Message message;
//            if (!isNodeName(temp[0].mid(1), node))
//                return;
//            if (!isMsgName(temp[1], node, message))
//                return;
//            for (auto sig : message.m_signals) {
//                apisDatabase->add(sig.name);
//            }
//        }
//    }
//    apisDatabase->prepare();
//}
*/

bool pythonIDE::isNodeName(QString name, Vector::DBC::Node &node)
{
    Vector::DBC::Network *DBCNetwork = AppSingleton<DataBaseManager>::instance().getDbcNetwork("CAN-1");//DataBaseManager::Instance()->getDbcNetwork(0);
    for (auto &nodeElem : DBCNetwork->nodes) {
        if (nodeElem.name == name) {
            node = nodeElem;
            return true;
        }
    }
    return false;
}

bool pythonIDE::isMsgName(QString name, Vector::DBC::Node &node, Vector::DBC::Message &message)
{

    for (auto &messageElem : node.messages) {
        if (messageElem.name == name) {
            message = messageElem;
            return true;
        }
    }
    return false;
}

pythonIDE::~pythonIDE()
{
    QDir dir(appsk::utils::execPyDir);
    if (dir.exists()) {
        dir.removeRecursively();
    }
    delete ui;
}

void pythonIDE::on_actionNew_File_triggered()
{
//    pythonCodeTextEdit *codeEdit = new pythonCodeTextEdit(/*m_completer,*/ this);
//    int index = ui->twCodeWindow->addTab(codeEdit, "new" + QString::number(newFileCount) + ".py");
//    qInfo()<<index;

    ui->twCodeWindow->addTab(creatOneCodeEdit(), "new" + QString::number(newFileCount) + ".sapy");
    newFileCount++;
}

void pythonIDE::updateLineNumberWidth()
{
    QsciScintilla *codeEdit = dynamic_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
    if (!codeEdit) {
        qWarning() << "Current widget is not a QsciScintilla instance.";
        return;
    }

    int lineCount = codeEdit->lines();
    int digits = 1;
    while (lineCount >= 10) {
        lineCount /= 10;
        ++digits;
    }

    int space = 15 + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;
    codeEdit->setMarginWidth(0, space);
}

void pythonIDE::textModified(/*bool isModified*/)
{
    QString currentText = ui->twCodeWindow->tabText(ui->twCodeWindow->currentIndex());
    if (!currentText.endsWith('*')) {
        int currentIndex = ui->twCodeWindow->currentIndex();
        ui->twCodeWindow->setTabText(currentIndex, currentText + "*");
    }

    QsciScintilla *codeEdit = dynamic_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
    if (!codeEdit) {
        qWarning() << "Current widget is not a QsciScintilla instance.";
        return;
    }

    // 这里可以添加需要的其他操作，例如：codeEdit->SendScintilla()

}

void pythonIDE::handleCursorChanged(int line, int index)
{
    if (line == m_line) {
        QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
        codeEdit->markerDelete(line);
    }
}

void pythonIDE::handleItemClicked(QListWidgetItem *item)
{
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "click" << item->toolTip();
    setText(item->toolTip());
}

void pythonIDE::handleDatabaseUpdated(void *file,const Channel & chn)
{
    if (file == nullptr)
        return;
    qInfo()<<"解析触发";
    if (chn.type == Channel::CanChannel)
    {
        Vector::DBC::File *dbcFile = reinterpret_cast<Vector::DBC::File *>(file);
        Vector::DBC::Network *canNet = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chn.name);
//        Vector::DBC::Network *canNet = DataBaseManager::Instance()->getDbcNetwork(bus);
        QMap<QString, Vector::DBC::Node> nodes = canNet->nodes;
        for(auto nodeIter = nodes.cbegin(); nodeIter != nodes.cend(); nodeIter++)
        {
            QMap<unsigned int, Vector::DBC::Message> messages = nodeIter.value().messages;
            for(auto msgIter = messages.cbegin(); msgIter != messages.cend(); msgIter++)
            {
                Vector::DBC::Message *msg = canNet->findMsgByID(msgIter.key());
                if (msg == nullptr)
                    continue;
                QMap<QString, Vector::DBC::Signal> sig = msg->m_signals;
                for(auto sigIter = sig.cbegin(); sigIter != sig.cend(); sigIter++)
                {
                    m_database[nodeIter.key()][msgIter.value().name].append(sigIter.value().name);
                }
            }
        }
    }
//    else if (IS_BUS_FLEXRAY(bus))
//    {  //wj 下面的程序有问题**************************
//        ASAM::FIBEX::Fibex *frNet = DataBaseManager::Instance()->getFibexNetwork(bus);
//        QHash<QString, ASAM::FIBEX::FBChannel*> channels = frNet->m_channels;
//        for (auto channel : channels)
//        {
//            QHash<QString, ASAM::FIBEX::FBEcu*> nodes = channel->m_ecus;
//            for(auto nodeIter = nodes.cbegin(); nodeIter != nodes.cend(); nodeIter++)
//            {
//                QHash<QString, ASAM::FIBEX::FBFrame*> messages= nodeIter.value()->m_outputFrames;
//                for(auto msgIter = messages.cbegin(); msgIter != messages.cend(); msgIter++)
//                {
//                    ASAM::FIBEX::FBFrame* msg = msgIter.value();
//                    if (msg == nullptr)
//                        continue;
//                    QHash<QString, ASAM::FIBEX::FBSignal*> sig = msg->m_signals;
//                    if (sig.size() == 0)
//                    {
//                        m_database[nodeIter.value()->name()][msg->name()].append("");
//                        continue;
//                    }
//                    for(auto sigIter = sig.cbegin(); sigIter != sig.cend(); sigIter++)
//                    {
//                        m_database[nodeIter.value()->name()][msg->name()].append(sigIter.value()->name());
//                    }
//                }
//            }
//        }
//    }
    for (int i = 0; i < ui->twCodeWindow->count(); i++)
        updateTabDatabase(i);
}

void pythonIDE::on_actionOpen_triggered()
{
    AppConfig &appconfig = AppSingleton<AppConfig>::instance();
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open file"), appconfig.m_pythonFilePath, tr("File(*.sapy)"));
    if (filePath.isEmpty()) {
        return;
    }

    appconfig.m_pythonFilePath = filePath;
    setText(filePath);

    QFileInfo fileInfo(filePath);
    QListWidgetItem *item = new QListWidgetItem(QIcon(":/resource/python/tb_fileNew.png"), fileInfo.fileName(), ui->lwImport);
    item->setToolTip(filePath);

    QString pyPath = appsk::utils::convertSapyToPy(filePath, appsk::utils::execPyDir);
    if (pyPath.isEmpty()) {
        delete item;  // 清理未添加到列表的 item
        qWarning() << "Failed to convert .sapy file to .py: " << filePath;
        return;
    }

    item->setData(Qt::UserRole, pyPath);
    ui->lwImport->addItem(item);
}

void pythonIDE::testRunSapy(int tabIndex)
{
    if (ui->twCodeWindow->tabText(tabIndex).endsWith("*")) {
        saveFile(tabIndex);
    }
    ui->twCodeWindow->setCurrentIndex(tabIndex);
    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(tabIndex));
    QString filePath = codeEdit->getFilePath();
    if (filePath.isEmpty())
        return;
    codeEdit->markerDeleteAll();
    m_testConsole->clear();
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    appsk::utils::convertSapyDependentFilesToLogPath(filePath);
    QString pyPath = appsk::utils::convertSapyToPy(filePath, appsk::utils::execPyDir);
    if (pyPath.isEmpty())
        return;

    bsCore.addNodeFile(pyPath,cmb->currentText());
//    bsCore.container()->deleteModule(cmb->currentText());
}

void pythonIDE::on_actionSave_triggered()
{
    saveFile(ui->twCodeWindow->currentIndex());
}

void pythonIDE::updateTabDatabase(int index)
{
    if (m_database.size() == 0) {
        return;
    }
    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(index));
    QsciAPIs* apis = reinterpret_cast<QsciAPIs *>(codeEdit->lexer()->apis());

    for(auto nodeIter = m_database.cbegin(); nodeIter != m_database.cend(); nodeIter++) {
        for (auto iter = nodeIter.value().cbegin(); iter != nodeIter.value().cend(); iter++) {
            for(auto& sigName : iter.value())
                apis->addDatabaseWord(nodeIter.key(), iter.key(), sigName);
        }
    }
    apis->prepare();
}

void pythonIDE::updateApisDatabase(QsciAPIs *apis)
{
    if (m_database.size() == 0) {
        return;
    }
    for(auto nodeIter = m_database.cbegin(); nodeIter != m_database.cend(); nodeIter++) {
        for (auto iter = nodeIter.value().cbegin(); iter != nodeIter.value().cend(); iter++) {
            for(auto& sigName : iter.value())
                apis->addDatabaseWord(nodeIter.key(), iter.key(), sigName);
        }
    }
    apis->prepare();
}

void pythonIDE::saveFile(int tabIndex)
{
    qInfo() << "save file";
    QsciScintilla *codeEdit = dynamic_cast<QsciScintilla *>(ui->twCodeWindow->widget(tabIndex));
    if (!codeEdit) {
        qWarning() << "Widget at tabIndex" << tabIndex << "is not a QsciScintilla instance.";
        return;
    }

    QString filePath = codeEdit->getFilePath();
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << filePath;
    QString title = tr("Save File");
    QString content = tr("Will you save the current file?");
    ButtonNames btnNames;

    if (isChinese) {
        title = tr("文件保存");
        content = tr("是否保存当前文件？");
        btnNames << qMakePair(tr("是"), ButtonValue::Yes) << qMakePair(tr("否"), ButtonValue::Cacel);
    } else {
        btnNames << qMakePair(tr("Yes"), ButtonValue::Yes) << qMakePair(tr("No"), ButtonValue::Cacel);
    }

    auto ret = AppMessageBox::question(this, title, content, btnNames);
    if (ret != ButtonValue::Yes) return;

    if (filePath.isEmpty()) {
        on_actionSave_As_triggered();
        return;
    }

    QFile file(filePath);
    qInfo() << __LINE__ << filePath;
    if (!file.open(QFile::WriteOnly)) {
        qWarning() << "Failed to open file for writing:" << filePath;
        return;
    }

    QString text = codeEdit->text();
    file.write(text.toUtf8());
    file.close();

    QStringList list = filePath.split("/");
    ui->twCodeWindow->setTabText(tabIndex, list.at(list.size() - 1));

    if (filePath.isEmpty()) {
        ui->twCodeWindow->setCurrentIndex(tabIndex);
        filePath = QFileDialog::getSaveFileName(this, tr("Save file"), QDir::currentPath(), tr("File(*.sapy)"));
        codeEdit->setFilePath(filePath);
    }

    emit saveCurFile(filePath);
}

void pythonIDE::on_actionTest_Run_triggered()
{
    testRunSapy(ui->twCodeWindow->currentIndex());
}

void pythonIDE::on_actionTest_Run_All_Files_triggered()
{
    m_testConsole->clearError();
    for(int index = 0; index < ui->twCodeWindow->count(); index++) {
        if (m_testConsole->hadError())
            break;
        testRunSapy(index);
    }
}

void pythonIDE::notifyErrorLine(const QString& error)
{
    QString err = error;
    int start = err.indexOf("line");
    if (start == -1)
        return;

    start += 5; // Move to the character after "line "
    if (start >= err.length()) {
        qWarning() << "Error message does not contain a valid line number.";
        return;
    }

    int end = start;
    while (end < err.length() && err[end] != '\n') {
        end++;
    }

    if (end == start) {
        qWarning() << "No line number found after 'line'.";
        return;
    }

    QString lineStr = err.mid(start, end - start).simplified();
    bool ok = false;
    m_line = lineStr.toUInt(&ok);
    if (!ok) {
        qWarning() << "Failed to convert line number to unsigned int:" << lineStr;
        return;
    }

    QsciScintilla *codeEdit = dynamic_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
    if (!codeEdit) {
        qWarning() << "Current widget is not a QsciScintilla instance.";
        return;
    }

    codeEdit->SendScintilla(QsciScintilla::SCI_GOTOLINE, m_line - 1);
    int mark = codeEdit->markerDefine(QsciScintilla::RightArrow);
    codeEdit->setMarginMarkerMask(0, mark);
    codeEdit->setMarkerBackgroundColor(QColor("red"));
    codeEdit->markerAdd(m_line - 1, 0);
}

void pythonIDE::on_pushButton_clicked()
{
    m_testConsole->clear();
}

void pythonIDE::on_actionSave_As_triggered()
{
    QsciScintilla *codeEdit = dynamic_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
    if (!codeEdit) {
        qWarning() << "Current widget is not a QsciScintilla instance.";
        return;
    }

    QString tabName = ui->twCodeWindow->tabText(ui->twCodeWindow->currentIndex());
    ui->twCodeWindow->setCurrentIndex(ui->twCodeWindow->currentIndex());

    QString filePath = QFileDialog::getSaveFileName(this, tr("Save file as"), QDir::currentPath(), tr("File(*.sapy)"));
    if (filePath.isEmpty()) {
        qInfo() << "Save as operation canceled.";
        return;
    }

    codeEdit->setFilePath(filePath);

    QFile file(filePath);
    if (!file.open(QFile::WriteOnly)) {
        qWarning() << "Failed to open file for writing:" << filePath;
        return;
    }

    QString text = codeEdit->text();
    file.write(text.toUtf8());
    file.close();

    QStringList list = filePath.split("/");
    ui->twCodeWindow->setTabText(ui->twCodeWindow->currentIndex(), list.at(list.size() - 1));
}

void pythonIDE::openDemos()
{
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open Demo"), QDir::currentPath() + "/Demos", tr("*.sapy"));
    if (filePath.isEmpty()) {
        qInfo() << "Open demo operation canceled.";
        return;
    }

    setText(filePath);

    QFileInfo fileInfo(filePath);
    QListWidgetItem *item = new QListWidgetItem(QIcon(":/resource/python/tb_fileNew.png"), fileInfo.fileName(), ui->lwImport);
    if (!item) {
        qWarning() << "Failed to create QListWidgetItem.";
        return;
    }

    item->setToolTip(filePath);

    QString pyPath = appsk::utils::convertSapyToPy(filePath, appsk::utils::execPyDir);
    if (pyPath.isEmpty()) {
        qWarning() << "Conversion from .sapy to .py failed for file:" << filePath;
        return;
    }

    item->setData(Qt::UserRole, pyPath);
    ui->lwImport->addItem(item);
}


void pythonIDE::on_lwImport_customContextMenuRequested(const QPoint &pos)
{
    QMenu *menu = new QMenu(this);
    QAction *addAction = new QAction(tr("Add"), ui->lwImport);
    QAction *delAction = new QAction(tr("Delete"), ui->lwImport);
    menu->addAction(addAction);
    menu->addAction(delAction);

    connect(addAction, &QAction::triggered, this, &pythonIDE::addImportFile);
    connect(delAction, &QAction::triggered, this, [=]() {
        QListWidgetItem *item = ui->lwImport->itemAt(pos);
        if (item != nullptr) {
            qInfo() << item->data(Qt::UserRole).toString();
            // removeTempPy(item->data(Qt::UserRole).toString());
            // QFile file(item->data(Qt::UserRole).toString());
            // file.close();
            // file.remove();
            // ui->lwImport->takeItem(ui->lwImport->row(item));
            for (int i = 0; i < ui->twCodeWindow->count(); ++i) {
                QWidget *widget = ui->twCodeWindow->widget(i);
                if (widget) {
                    QsciScintilla *codeEdit = dynamic_cast<QsciScintilla *>(widget);
                    if (codeEdit && codeEdit->getFilePath().contains(item->text())) {
                        closeOneTabWidget(i);
                    }
                }
            }
        }
    });

    menu->exec(QCursor::pos());
    delete menu;
}

void pythonIDE::addImportFile()
{
    AppConfig &appconfig = AppSingleton<AppConfig>::instance();
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open File"), appconfig.m_importFilePath, tr("(*.sapy *.py)"));

    if (filePath.isEmpty()) {
        qInfo() << "File selection was canceled.";
        return;
    }

    appconfig.m_importFilePath = filePath;
    QFileInfo fileInfo(filePath);
    if (!fileInfo.isFile()) {
        qWarning() << "Selected path is not a file:" << filePath;
        return;
    }

    for (int i = 0; i < ui->lwImport->count(); ++i) {
        if (ui->lwImport->item(i)->toolTip() == filePath) {
            qInfo() << "File already imported:" << filePath;
            return;
        }
    }

    QListWidgetItem *item = new QListWidgetItem(QIcon(":/resource/python/tb_fileNew.png"), fileInfo.fileName(), ui->lwImport);
    if (!item) {
        qWarning() << "Failed to create QListWidgetItem.";
        return;
    }

    item->setToolTip(filePath);

    QString pyPath = appsk::utils::convertSapyToPy(filePath, appsk::utils::execPyDir);
    if (pyPath.isEmpty()) {
        qWarning() << "Conversion from .sapy to .py failed for file:" << filePath;
        delete item;
        return;
    }

    item->setData(Qt::UserRole, pyPath);
    ui->lwImport->addItem(item);
    qInfo() << "File successfully imported:" << filePath;
}

void pythonIDE::changeActionStatus(int action) {
    if (action == 1 || action == 2) {
        ui->actionSave->setEnabled(false);
        ui->actionTest_Run->setEnabled(false);
        ui->actionTest_Run_All_Files->setEnabled(false);
    } else {
        ui->actionSave->setEnabled(true);
        ui->actionTest_Run->setEnabled(true);
        ui->actionTest_Run_All_Files->setEnabled(true);
    }
}

void pythonIDE::on_actionactionTest_Stop_triggered()
{
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    bsCore.deleTest(cmb->currentText());
}

