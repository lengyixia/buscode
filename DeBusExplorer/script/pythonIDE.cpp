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
#include "lasaLog.h"
#include "DBCHelper.h"
#include "utils.h"
#include "appsingleton.h"
#include "qsciscintilla.h"
#include "appmessagebox.h"
#include "GlobalDefine.h"
#include "krecursivefilterproxymodel.h"
#include "devicelinkmanager.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QTextCodec>
#include <QAction>
#include <QDebug>
#include <QKeyEvent>
#include <QVBoxLayout>
#include <QFontMetrics>
#include <QClipboard>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMenu>
#include "globalconstants.h"
#include "Debus_Common.h"
extern bool isChinese;
pythonIDE::pythonIDE(QWidget *parent,int cannum,int linnum,int frnum) :
    QWidget(parent),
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

    QString rootPath = QDir::homePath() + Constants::APP_CONFIG_PATH+"python/";

    QDir dir(rootPath);
    if (!dir.exists()) {
        dir.mkpath(rootPath);
    }

    bool ok = QFile::copy(QCoreApplication::applicationDirPath()+"/PyFileLibs/PyLib.py", QDir::homePath() + Constants::APP_CONFIG_PATH+"python/PyLib.py");
    if (!ok) {
        qInfo()<<"Copy PyLib.py file fail!";
    }
    qDebug()<<QCoreApplication::applicationDirPath()+"/PyFileLibs/PyLib.py"<<QDir::homePath() + Constants::APP_CONFIG_PATH+"python/PyLib.py";
    auto &&sysVarFileFullName{QDir::homePath() + Constants::APP_CONFIG_PATH+"python/SysVar.py"};//检测用于存放系统变量名称的.py文件是否存在
    QFileInfo sysVarFileInfo{sysVarFileFullName};
    if(!QFileInfo::exists(sysVarFileFullName))
    {
        QFile sysVarFile{sysVarFileFullName};//如不存在则创建SysVar.py
        if(!sysVarFile.open(QIODevice::WriteOnly))
        {
            sawarn<<"Open "+sysVarFileFullName+"failed.";
        }
        sysVarFile.write("class SysVar:\n\t__private_str = 'SysVar'\n");
        sysVarFile.close();
    }
    BsCore &bscore = AppSingleton<BsCore>::instance();
    m_testConsole = bscore.container()->createNewConsole(this, Qt::WindowMinMaxButtonsHint);
    m_testConsole->setReadOnly(true);
    m_testConsole->setFocusPolicy(Qt::NoFocus);

    ui->gbConsole->layout()->addWidget(m_testConsole);
    //    ui->spCode->setStretchFactor(0, 1);
    //    ui->spCode->setStretchFactor(1, 4);
    //    ui->spCode->setStretchFactor(2, 1);

    ui->spAll->setStretchFactor(0, 4);
    ui->spAll->setStretchFactor(1, 1);
    updateChannelList();

    connect(m_testConsole, &PythonQtScriptingConsole::error, this, &pythonIDE::notifyErrorLine);
    connect(ui->twCodeWindow, &QTabWidget::tabCloseRequested, this, &pythonIDE::closeOneTabWidget);
    connect(ui->openDemo, &QPushButton::clicked, this, &pythonIDE::openDemos);
    connect(this, &pythonIDE::setAction, this, &pythonIDE::changeActionStatus);
    connect(ui->chanelList,&QComboBox::currentTextChanged,&bscore,&BsCore::getCurChannel);
    connect(&bscore,&BsCore::sigSysVarUpdated,this,&pythonIDE::onSysVarUpdated);
    ui->twCodeWindow->addTab(creatOneCodeEdit(), "new0.sapy");
    for(auto o:children())
        o->installEventFilter(this);

    initUi();
}

void pythonIDE::updateCAN(int nums)
{
    CANNums = nums;
    updateChannelList();
}

void pythonIDE::updateLIN(int nums)
{
    LINNums = nums;
    updateChannelList();
}

void pythonIDE::updateFr(int nums)
{
    FRNums = nums;
    updateChannelList();
}

void pythonIDE::onSysVarUpdated()
{
    buildModels();
}

void pythonIDE::showInfoOnConsole(const QString &info)
{
    m_testConsole->append(QString{"<span style='color:green;'>[%2]:%1</span>"}.arg(info).arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")));
}

void pythonIDE::showWarningOnConsole(const QString &warn)
{
    m_testConsole->append(QString{"<span style='color:orange;'>[%2]%1</span>"}.arg(warn).arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")));
}

void pythonIDE::showErrorOnConsole(const QString &error)
{
    m_testConsole->append(QString{"<font color='red'>[%2]%1</font>"}.arg(error).arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")));
}

QsciScintilla *pythonIDE::creatOneCodeEdit()
{
    QsciScintilla *codeEdit = new QsciScintilla();
    codeEdit->installEventFilter(this);
    //设置语法
    QsciLexerPython *textLexer = new QsciLexerPython;//创建一个词法分析器
    codeEdit->setLexer(textLexer);//给QsciScintilla设置词法分析器
    codeEdit->setShortcutEnabled(QKeySequence::Copy,true);
    codeEdit->setShortcutEnabled(QKeySequence::Paste,true);
    codeEdit->setShortcutEnabled(QKeySequence::Save,true);
    codeEdit->setShortcutEnabled(QKeySequence::Cut,true);
    codeEdit->setShortcutEnabled(QKeySequence::Undo,true);
    codeEdit->setShortcutEnabled(QKeySequence::Redo,true);
    codeEdit->setShortcutEnabled(QKeySequence::ZoomIn,true);
    codeEdit->setShortcutEnabled(QKeySequence::ZoomOut,true);
    codeEdit->setShortcutEnabled(QKeySequence::Find,true);
    codeEdit->setShortcutEnabled(QKeySequence::SelectAll,true);

    //行号提示
    codeEdit->setMarginType(0, QsciScintilla::NumberMargin);//设置编号为0的页边显示行号。
    codeEdit->setMarginType(1, QsciScintilla::TextMargin);
    codeEdit->setMarginsFont(QFont("Courier New"));
    codeEdit->setMarginLineNumbers(0, true);//对该页边启用行号
    /// @date: 2024.05.06 change by mahg
    /// @brief:mahg xiugai
    // codeEdit->setMarginWidth(0, 15 + fontMetrics().width(QLatin1Char('9')));//设置页边宽度
    //改为
    codeEdit->setMarginWidth(0, 15 + fontMetrics().horizontalAdvance('9'));//设置页边宽度


    QFont margin_font;
    margin_font.setFamily("SimSun");
    margin_font.setPointSize(11);
    codeEdit->setMarginsFont(margin_font);
    codeEdit->setFont(QFont("Courier New"));
    codeEdit->setAutoCompletionSource(QsciScintilla::AcsAll);   //设置源，自动补全所有地方出现的
    codeEdit->setAutoCompletionCaseSensitivity(false);   //设置自动补全大小写敏感
    codeEdit->setAutoCompletionThreshold(1);    //设置每输入一个字符就会出现自动补全的提示
    codeEdit->SendScintilla(QsciScintilla::SCI_SETCODEPAGE,QsciScintilla::SC_CP_UTF8);
    codeEdit->setFolding(QsciScintilla::CircledTreeFoldStyle);
    codeEdit->setFoldMarginColors(Qt::gray, Qt::lightGray);
    codeEdit->SendScintilla(QsciScintilla::SCI_SETTABWIDTH, 4);
    //codeEdit->setAutoCompletionUseSingle(QsciScintilla::AcusNever);
    codeEdit->append("#coding = utf-8\nimport sys\nif 'SysVar' in sys.modules:\n    del sys.modules['SysVar']\nfrom SysVar import *\nfrom PyLib import *\n");
    //代码提示
    QsciAPIs *pythonApis = new QsciAPIs(textLexer);
    pythonApis->load(":/resource/PyFiles/Python-3.8.api");
    pythonApis->prepare();
    updateApisDatabase(pythonApis);

    connect(codeEdit, SIGNAL(linesChanged()), this, SLOT(updateLineNumberWidth()));
    connect(codeEdit, SIGNAL(textChanged()), this, SLOT(textModified()));
    connect(&AppSingleton<DataBaseManager>::instance(), &DataBaseManager::networkDbUpdated, this, &pythonIDE::handleDatabaseUpdated);

    return codeEdit;
}

QString pythonIDE::LoadFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        QMessageBox::warning(this, tr("pythonIDE"), tr("Cannot read file %1:\n%2.")
                             .arg(fileName,file.errorString()));

        return QByteArray();
    }

    QTextStream in(&file);

    QApplication::setOverrideCursor(Qt::WaitCursor);
    QString text = in.readAll();
    QApplication::restoreOverrideCursor();
    in.flush();
    file.close();
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    QByteArray encodedString = codec->fromUnicode(text); //UTF-8是中文编码
    return encodedString;
}

bool pythonIDE::loadPythonFile(const QString &filePath, QsciAPIs *apis)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    while (!file.atEnd()) {
        QByteArray line = file.readLine().simplified();
        if (line.startsWith("def")) {
            QString funcName = line.mid(line.indexOf("def") + 4, line.lastIndexOf(')') - 3);
            apis->add(funcName);
        }
    }
    file.close();
    return true;
}

QString pythonIDE::removeTempPy(const QString &fileName)
{
    QFileInfo fileInfo(fileName);
    if (fileInfo.isFile())
        QFile::remove(fileName);
    return "";
}

void pythonIDE::setText(QString filePath)
{
    /// @date: 2023-12-13  14:04 change by ly
    /// @brief:使用utf-8编解码
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");//或者"GBK",不分大小写
    QTextCodec::setCodecForLocale(codec);
    QStringList filePathList = filePath.split('/');
    QString fileName = filePathList.at(filePathList.size() - 1);
    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
    for (int i = 0; i < ui->twCodeWindow->count(); i++) {
        QString tabText = ui->twCodeWindow->tabText(i);
        if (tabText.at(tabText.size() - 1) == '*') {
            tabText.chop(1);
            ui->twCodeWindow->setTabText(i,tabText);
        }
        if (tabText == fileName) {   //如果文件已经打开
            ui->twCodeWindow->setCurrentIndex(i);
            return;
        }
    }
    //设置文件标题
    if (codeEdit->text() == "#coding = utf-8\nimport sys\nif 'SysVar' in sys.modules:\n    del sys.modules['SysVar']\nfrom SysVar import *\nfrom PyLib import *\n")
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
    codeEdit->setReadOnly(false);
    codeEdit->append(text);
    ui->twCodeWindow->setTabText(ui->twCodeWindow->currentIndex(),fileName);

    if (fileName.endsWith(".py")) {
        codeEdit->SendScintilla(QsciScintilla::SCI_SETREADONLY, true);
    } else {
        bool isReadOnly = codeEdit->SendScintilla(QsciScintilla::SCI_GETREADONLY);
        if (isReadOnly)
            codeEdit->SendScintilla(QsciScintilla::SCI_SETREADONLY, false);
    }
    codeEdit->setReadOnly(false);
}

void pythonIDE::closeOneTabWidget(int index)
{
    int ret=saveFile(index);
    if(ret==2)//点击取消或者保存失败
        return;
    if (ui->twCodeWindow->tabBar()->count() == 1) //不保存
    {
        QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(index));
        codeEdit->clear();
        codeEdit->setFilePath("");
        ui->twCodeWindow->setTabText(0, "new0.sapy");
        codeEdit->append("#coding = utf-8\nimport sys\nif 'SysVar' in sys.modules:\n    del sys.modules['SysVar']\nfrom SysVar import *\nfrom PyLib import *\n");
    }
    else
    {
        ui->twCodeWindow->removeTab(index);
    }
}

/*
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
*/

void pythonIDE::loadCompleteFile(QString filePath)
{
    QFile file(filePath);
    if (!file.open(QFile::ReadOnly)) {
        qInfo()<<"打开失败";
        return;
    }
    qInfo()<<"打开成功";
    QColor color;
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    while (!file.atEnd()) {
        QString line = file.readLine();
        if (line.startsWith("#")) {
            color = QColor(line.mid(1));
            continue;
        }
        if (!line.isEmpty()) {
            m_keyWords << line.trimmed();
            m_keyWordsColor.insert(line.trimmed(), color);
        }
    }
    file.close();
    pythonCodeTextEdit *codeEdit = reinterpret_cast<pythonCodeTextEdit *>(ui->twCodeWindow->currentWidget());
    codeEdit->setKeyWords(m_keyWordsColor, m_keyWords);
    //    QStringListModel *model = (QStringListModel*)(m_completer->model());
    //    model->setStringList(m_keyWords);
    qInfo()<<m_keyWords;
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
        if (messageElem->name == name) {
            message = *messageElem;
            return true;
        }
    }
    return false;
}

pythonIDE::~pythonIDE()
{
    QDir dir(Constants::execPyDir);
    if (dir.exists()) {
        dir.removeRecursively();
    }
    if(nullptr!=m_sysVarTableDialog)
    {
        delete m_sysVarTableDialog;
        m_sysVarTableDialog=nullptr;
    }
    delete ui;
}

void pythonIDE::updateLineNumberWidth()
{
    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
    int digits = 1;
    int max = qMax(1, codeEdit->lines());
    while (max >= 10) {
        max /= 10;
        ++digits;
    }
    int space = 15 + fontMetrics().width(QLatin1Char('9')) * digits;
    codeEdit->setMarginWidth(0, space);
}

void pythonIDE::textModified(/*bool isModified*/)
{
    QString currentText = ui->twCodeWindow->tabText(ui->twCodeWindow->currentIndex());
    if (!currentText.endsWith('*')) {
        int currentIndex = ui->twCodeWindow->currentIndex();
        ui->twCodeWindow->setTabText(currentIndex, currentText + "*");
    }

}

void pythonIDE::handleCursorChanged(int line, int index)
{
    Q_UNUSED(index)
    if (line == m_line) {
        QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
        codeEdit->markerDelete(line);
    }
}

void pythonIDE::handleDatabaseUpdated(void *file,const Channel & chn)
{
    ui->treeViewSymbols->update();
    if (file == nullptr)
        return;
    if (chn.type == CAN)
    {
        Vector::DBC::Network *canNet = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chn.name);
        QMap<QString, Vector::DBC::Node> nodes = canNet->nodes;
        for(auto nodeIter = nodes.cbegin(); nodeIter != nodes.cend(); nodeIter++)
        {
            QMap<unsigned int, Vector::DBC::PMessage> messages = nodeIter.value().messages;
            for(auto msgIter = messages.cbegin(); msgIter != messages.cend(); msgIter++)
            {
                Vector::DBC::Message *msg = canNet->findMsgByID(msgIter.key());
                if (msg == nullptr)
                    continue;
                QMap<QString, Vector::DBC::PSignal> sig = msg->m_signals;
                for(auto sigIter = sig.cbegin(); sigIter != sig.cend(); sigIter++)
                {
                    m_database[nodeIter.key()][msgIter.value()->name].append(sigIter.value()->name);
                }
            }
        }
    }
    for (int i = 0; i < ui->twCodeWindow->count(); i++)
        updateTabDatabase(i);

    buildModels();
}


void pythonIDE::testRunSapy()
{
    m_testConsole->clear();
    for(int index{0};index!=ui->twCodeWindow->count();++index)
    {
        QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(index));
        if (ui->twCodeWindow->tabText(index).endsWith("*"))
        {
            saveFile(index);
            auto filePath{codeEdit->getFilePath()};
            QString pyPath = appsk::utils::convertSapyToPy(filePath, Constants::execPyDir);
            if (pyPath.isEmpty())
            {
                sawarn<<tr("Converting %1 to .py file failed.").arg(filePath);
                continue;
            }
        }
        codeEdit->markerDeleteAll();
        codeEdit->setReadOnly(true);
    }
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    auto filePathList{bsCore.getModuleInfoHash()[ui->chanelList->currentText()].m_scriptPathList};
    bsCore.addNodeFiles(filePathList,ui->chanelList->currentText());
}

void pythonIDE::testStopSapy()
{
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    bsCore.deleTest(ui->chanelList->currentText());
    bsCore.closeCsvFile();

    for(int index{0};index!=ui->twCodeWindow->count();++index)
    {
        QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(index));
        codeEdit->setReadOnly(false);
    }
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

void pythonIDE::closeAllFiles()
{
    for(int index{ui->twCodeWindow->count()-1};index>=0;--index)
    {
        closeOneTabWidget(index);
    }
}

void pythonIDE::openFiles(const QStringList &filePathList)
{
    for(auto const filePath:filePathList)
    {
        openFile(filePath);
    }
}

void pythonIDE::openFile(const QString &filePath)
{
    if (filePath.isEmpty())
        return;
    setText(filePath);
}

void pythonIDE::buildModels()
{
    m_symbolsModel->clear();
    m_symbolsModel->setHorizontalHeaderLabels(QStringList()<<tr("Symbol Name")/*<<tr("Tx Node")<<tr("Id")<<tr("Comment")*/);
    auto sysVarRootItem{new QStandardItem(tr("System Variables"))};
    m_symbolsModel->appendRow(sysVarRootItem);
    createSysVarItems(sysVarRootItem);

    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    for(int i{0};i!=ui->chanelList->count();++i)
    {
        auto &&channelName{ui->chanelList->itemText(i)};
        if(channelName.isEmpty())
        {
            continue;
        }
        auto chn{Channel{Channel::getTypeByStr(channelName),channelName}};
        DataBaseLoadState state=dbObj.getDataBaseLoadState(chn);
        if(state!=Loaded)
        {
            continue;
        }
        QStandardItem *chnNameItem = new QStandardItem(channelName);
        chnNameItem->setData(20,Qt::UserRole+20);
        m_symbolsModel->appendRow(chnNameItem);
        if(chn.type==CAN)
        {
            createCanMessagesItem(chnNameItem);
            //createCanNodesItem(chnNameItem);
        }
        else if(chn.type==FLEXRAY)
        {
            createFrxMessageItem(chnNameItem);
        }
        else if(chn.type==LIN)
        {
            createLinMessagesItem(chnNameItem);
        }
    }
    m_symbolSortModel->sort(0);
    ui->treeViewSymbols->expand(m_symbolSortModel->index(sysVarRootItem->row(),sysVarRootItem->column()));
}

void pythonIDE::initUi()
{
    m_symbolsModel = new QStandardItemModel(ui->treeViewSymbols);
    m_symbolSortModel = new Utils::KRecursiveFilterProxyModel(this);
    m_symbolSortModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_symbolSortModel->setFilterKeyColumn(-1);
    m_symbolSortModel->setSourceModel(m_symbolsModel);
    ui->treeViewSymbols->setModel(m_symbolSortModel);
    buildModels();
    ui->treeViewSymbols->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->treeWidgetContents->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->treeViewSymbols->expandAll();

    // 加载JSON文件
    QFile file(":/resource/PyFiles/help.json");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open JSON file.";
        return ;
    }
    QByteArray jsonData = file.readAll();
    file.close();
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
    QJsonObject bookObj = jsonDoc.object().value("book").toObject();
    // 填充QTreeWidget
    loadTableOfContents(bookObj, ui->treeWidgetContents);
    ui->splitter->setSizes(QList<int>()<<4000<<1000);
    ui->splitter->setStretchFactor(0,4);
    ui->splitter->setStretchFactor(1,1);
}

void pythonIDE::createCanMessagesItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for(auto &msg : network->messages)
    {
        QStandardItem *msgItem = new QStandardItem(msg->name);
        msgItem->setData(msg->id,Qt::UserRole);
        msgItem->setData(21,Qt::UserRole+20);
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(msg->id)));

        for(const auto &sig : std::as_const(msg->m_signals))
        {
            if(sig->getValueDescriptionTextAll().size() < 2)
            {
                QStandardItem *signalItem = new QStandardItem(sig->name);
                signalItem->setData(msg->id,Qt::UserRole+1);
                signalItem->setData(22,Qt::UserRole+20);
                signalItem->setData(ItemOfSignalType::signalContinuous,Qt::UserRole+2);
                msgItem->appendRow(signalItem);
            }else
            {
                QStandardItem *signalItem = new QStandardItem(sig->name);
                signalItem->setData(msg->id, Qt::UserRole+1);
                signalItem->setData(22,Qt::UserRole+20);
                signalItem->setData(ItemOfSignalType::signalDiscrete,Qt::UserRole+2);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

void pythonIDE::createCanNodesItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *nodesItem = new QStandardItem("Nodes");
    chnNameItem->appendRow(nodesItem);
    for(auto &node : network->nodes)
    {
        QStandardItem *nodeItem = new QStandardItem(node.name);
        nodesItem->appendRow(nodeItem);
        QStandardItem *txMsgItem = new QStandardItem("Tx Messages");
        nodeItem->appendRow(txMsgItem);
        QStandardItem *rxMsgItem = new QStandardItem("Rx Messages");
        nodeItem->appendRow(rxMsgItem);

        //tx
        for(auto &txMsg : DBCHelper::getTxMessages4Node(node.name,network))
        {
            QStandardItem *msgItem = new QStandardItem(txMsg->name);
            msgItem->setData(txMsg->id,Qt::UserRole);
            txMsgItem->appendRow(msgItem);
            txMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(txMsg->id)));
        }

        //rx
        for(auto &rxMsg : DBCHelper::getRxMessages4Node(node.name,network))
        {
            QStandardItem *msgItem = new QStandardItem(rxMsg->name);
            msgItem->setData(rxMsg->id,Qt::UserRole);
            rxMsgItem->appendRow(msgItem);
            rxMsgItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(rxMsg->id)));
        }
    }
}

void pythonIDE::createSysVarItems(QStandardItem *sysVarRootItem)
{
    auto &sysVarList{AppSingleton<BsCore>::instance().m_sysVarList};
    for(auto &var : sysVarList)
    {
        QStandardItem *msgItem = new QStandardItem(var.m_name);
        msgItem->setData(23,Qt::UserRole+20);
        sysVarRootItem->appendRow(msgItem);
    }
}

void pythonIDE::createFrxMessageItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for(const auto &message : std::as_const(network->m_frames))
    {
        QStandardItem *msgItem = new QStandardItem(message->name());
        msgItem->setData(24,Qt::UserRole+20);
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
        for(const auto &sig : std::as_const(message->m_signals))
        {
            if(sig->getValueDescriptionTextAll().size() < 2)
            {
                QStandardItem *signalItem = new QStandardItem(sig->name());
                signalItem->setData(25,Qt::UserRole+20);
                signalItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
                signalItem->setData(ItemOfSignalType::signalContinuous,Qt::UserRole+2);
                msgItem->appendRow(signalItem);
            }else
            {
                QStandardItem *signalItem = new QStandardItem(sig->name());
                signalItem->setData(25,Qt::UserRole+20);
                signalItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
                signalItem->setData(ItemOfSignalType::signalDiscrete,Qt::UserRole+2);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

void pythonIDE::createLinMessagesItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for(auto &msg : network->frames())
    {
        QStandardItem *msgItem = new QStandardItem(msg->name());
        msgItem->setData(msg->id(),Qt::UserRole);
        msgItem->setData(26,Qt::UserRole+20);
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(msg->id())));
        auto &&linSignals{msg->mySignals()};
        for(const auto &sig:linSignals)
        {
            QStandardItem *signalItem = new QStandardItem(sig.signal->name());
            signalItem->setData(msg->id(),Qt::UserRole+1);
            signalItem->setData(27,Qt::UserRole+20);
            signalItem->setData(ItemOfSignalType::signalDiscrete,Qt::UserRole+2);
            msgItem->appendRow(signalItem);
        }
    }
}

void pythonIDE::updateChannelList()
{
    ui->chanelList->clear();
    for (int i = 0;i<CANNums;i++)
    {
        ui->chanelList->addItem(QString("CAN-%1").arg(i+1));
    }
    for (int i = 0;i<LINNums;i++)
    {
        ui->chanelList->addItem(QString("LIN-%1").arg(i+1));
    }
    for( int i = 0;i<FRNums;i++)
    {
        ui->chanelList->addItem(QString("FlexRay-%1").arg(i+1));
    }
    for(int i{0};i!=ui->chanelList->count();++i)
    {
        auto &&chnName{ui->chanelList->itemText(i)};
        auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
        auto ret{EnableRecvByChn(realChannel.data(),true)};
        if(ReturnCode::SUCCESS!=ret)
        {
            sawarn<<"EnableRecvByChn:"<<ret<<"chnName:"<<chnName;
        }
    }
}

QString pythonIDE::getMessageIdByName(const QString &messageName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(ui->chanelList->currentText());
    if(!network) return "";
    auto msg{network->findMsgByName(messageName)};
    auto msgIdStr{QString::number(msg->id,16)}; //根据帧名获取id
    if(msgIdStr.size()%2==1)
    {
        msgIdStr.prepend('0');
    }
    msgIdStr.prepend("0x");
    return msgIdStr;
}

QString pythonIDE::getFrMessageIdByName(const QString &messageName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(ui->chanelList->currentText());
    if(!network) return "";
    auto msg{network->getFrameByName(messageName)};
    auto msgIdStr{QString::number(msg->m_slotId,16)}; //根据帧名获取id
    if(msgIdStr.size()%2==1)
    {
        msgIdStr.prepend('0');
    }
    msgIdStr.prepend("0x");
    return msgIdStr;
}

QString pythonIDE::getCodeEditorCursorWord(QsciScintilla *editor)
{
    // 获取当前光标位置
    int currentPosition = editor->SendScintilla(QsciScintilla::SCI_GETCURRENTPOS);

    // 根据光标位置获取当前行号
    int currentLine = editor->SendScintilla(QsciScintilla::SCI_LINEFROMPOSITION, currentPosition);

    // 获取当前行的文字
    QString lineText = editor->text(currentLine);

    // 根据当前光标位置获取所在列号
    int column = editor->SendScintilla(QsciScintilla::SCI_GETCOLUMN, currentPosition);
    return getIdentifierByIndex(lineText,column);

}

QString pythonIDE::getIdentifierByIndex(const QString &sourceCode, const int &index)
{
    // 确保给定的位置在字符串范围内
    if (index < 0 || index >= sourceCode.length())
    {
        return QString();
    }

    // 使用正则表达式匹配以提取包含字母、数字和下划线的子串
    QRegularExpression re("[a-zA-Z0-9_]+");
    QRegularExpressionMatchIterator i = re.globalMatch(sourceCode);

    while (i.hasNext())
    {
        QRegularExpressionMatch match = i.next();
        int start = match.capturedStart();
        int end = match.capturedEnd();

        // 检查光标位置是否在当前匹配的范围内
        if (start <= index && index < end)
        {
            return match.captured();
        }
    }

    // 如果没有找到符合条件的字符串，返回空字符串
    return QString();
}

void pythonIDE::showHelp(const QString &content)
{
    if(content.isEmpty())
    {
        return;
    }

    if(nullptr==m_helpDialog)
    {
        m_helpDialog=new HelpDialog{this};
    }
    //    auto &&helpText{ m_helpDialog->getHelpContent()};
    //    if(!helpText.contains(content))
    //    {
    //        return;
    //    }
    m_helpDialog->show();
    m_helpDialog->scrollToStr(content);
}

void pythonIDE::loadTableOfContents(const QJsonObject &bookObj, QTreeWidget *treeWidget)
{
    QJsonArray tocArray = bookObj["tableOfContents"].toArray();

    for (const QJsonValue &chapterValue : std::as_const(tocArray)) {
        QJsonObject chapterObj = chapterValue.toObject();
        QString functionGroup = chapterObj["functionGroup"].toString();

        // 创建顶级项
        QTreeWidgetItem *chapterItem = new QTreeWidgetItem(treeWidget);
        chapterItem->setText(0, functionGroup);

        // 获取小节信息
        QJsonArray sectionsArray = chapterObj["sections"].toArray();
        for (const QJsonValue &sectionValue : std::as_const(sectionsArray))
        {
            // 创建子项
            QTreeWidgetItem *sectionItem = new QTreeWidgetItem(chapterItem);
            sectionItem->setIcon(0,QIcon{":/resource/images/python/function_.svg"});
            QJsonObject sectionObj = sectionValue.toObject();
            QString functionName = sectionObj["functionName"].toString();
            QString insertedCode = sectionObj["insertedCode"].toString();
            sectionItem->setText(0, functionName);
            sectionItem->setData(0,Qt::UserRole+1,insertedCode);
        }
    }
}

void pythonIDE::filterTreeWidget(const QString &filter, QTreeWidget *treeWidget)
{
    treeWidget->clearSelection();
    int topItemCount=treeWidget->topLevelItemCount();
    for(int i=0;i<topItemCount;++i)
    {
        auto rootItem{treeWidget->topLevelItem(i)};
        int childCount=rootItem->childCount();
        for(int j=0;j<childCount;j++)
        {
            auto childItem{rootItem->child(j)};
            if(!childItem->text(0).contains(filter,Qt::CaseInsensitive))
            {
                childItem->setHidden(true);
            }
            else
            {
                childItem->setHidden(false);
            }
        }
    }
}

int pythonIDE::saveFile(int tabIndex)
{
    QString tabName = ui->twCodeWindow->tabText(tabIndex);
    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(tabIndex));
    QString filePath = codeEdit->getFilePath();

    if(filePath == "")
    {
        if(codeEdit->text()!="#coding = utf-8\nimport sys\nif 'SysVar' in sys.modules:\n    del sys.modules['SysVar']\nfrom SysVar import *\nfrom PyLib import *\n")
        {
            QString title = "Save File";
            QString content = "Will you save the current file?";
            ButtonNames btnNames;
            if(isChinese)
            {
                title = "文件保存";
                content = "是否保存当前文件？";
                btnNames<<qMakePair(QString("是"),ButtonValue::Yes)<<qMakePair(QString("否"),ButtonValue::NoSave)<<qMakePair(QString("取消"),ButtonValue::Cacel);//将不保存设置值为2，直接关闭值为1
            }
            else
                btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("No"),ButtonValue::NoSave)<<qMakePair(QString("cancel"),ButtonValue::Cacel);

            int ret = AppMessageBox::question(this,title,content,btnNames);
            if(ret == ButtonValue::Cacel)
                return 2;
            if(ret==ButtonValue::NoSave)
                return 1;

            if(!saveFileAs(tabIndex))
            {
                return 2;
            }
            else
            {
                auto filePath{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(tabIndex))->getFilePath()};
                QString pyPath = appsk::utils::convertSapyToPy(filePath, Constants::execPyDir);
                BsCore &bsCore = AppSingleton<BsCore>::instance();
                bsCore.addSapyFile(filePath,ui->chanelList->currentText());
                bsCore.addNodeFile(pyPath,ui->chanelList->currentText());
            }
        }
        else
        {
            return 0;
        }
    }
    else
    {
        QFile file(filePath);
        if (!file.open(QFile::WriteOnly))
        {
            QString msg=isChinese?"保存文件失败，请检查文件是否为只读属性！":"Save file fail! Please check whetherif the file is read only!";
            AppMessageBox::critical(this,"Error",msg);
            return 0;
        }
        QString text = codeEdit->text();
        file.write(text.toUtf8());
        file.close();
        QString pyPath = appsk::utils::convertSapyToPy(filePath, Constants::execPyDir);
        /// @date: 2024.10.17 change by mahg
        /// @brief:使用保存时的文件名来给tab重新命名
        QStringList list = filePath.split("/");
        ui->twCodeWindow->setTabText(tabIndex, list.at(list.size() - 1));
    }
    return 0;
}

bool pythonIDE::saveFileAs(int tabIndex)
{
    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(tabIndex));
    QString filePath =  QFileDialog::getSaveFileName(this, tr("Save %1 file as").arg(ui->twCodeWindow->tabText(tabIndex)), QDir::currentPath(), tr("File(*.sapy)"));
    QFile file(filePath);
    if (!file.open(QFile::WriteOnly))
    {
        qInfo()<<"文件打开失败.......";
        return false;
    }
    QString text = codeEdit->text();
    file.write(text.toUtf8());
    file.close();
    auto &&lastFilePath{codeEdit->getFilePath()};
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    QString pyPath = appsk::utils::convertSapyToPy(lastFilePath, Constants::execPyDir);
    bsCore.removeSapyFile(filePath,ui->chanelList->currentText());
    bsCore.removeNodeFile(pyPath,ui->chanelList->currentText());

    pyPath = appsk::utils::convertSapyToPy(filePath, Constants::execPyDir);
    bsCore.addSapyFile(filePath,ui->chanelList->currentText());
    bsCore.addNodeFile(pyPath,ui->chanelList->currentText());
    codeEdit->setFilePath(filePath);
    //使用保存的文件名来给tab重新命名
    QStringList list = filePath.split("/");
    ui->twCodeWindow->setTabText(tabIndex, list.at(list.size() - 1));
    return true;
}

//void pythonIDE::on_actionTest_Run_All_Files_triggered()
//{
//    m_testConsole->clearError();
//    for(int index = 0; index < ui->twCodeWindow->count(); index++) {
//        if (m_testConsole->hadError())
//            break;
//        testRunSapy(index);
//    }
//}

void pythonIDE::notifyErrorLine(const QString& error)
{
    QString err = error;
    int start = err.indexOf("line") + 5;
    if (start == -1 + 5)
        return;
    int end = start;
    while(err[end] != '\n')
        end++;
    //    qInfo()<<error<<start<<end<<err.mid(start, end - start);
    bool ok = false;
    m_line = err.mid(start, end - start).simplified().toUInt(&ok);
    if (!ok)
        return;
    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget());
    codeEdit->SendScintilla(QsciScintilla::SCI_GOTOLINE, m_line - 1);
    int mark = codeEdit->markerDefine(QsciScintilla::RightArrow);
    codeEdit->setMarginMarkerMask(0, mark);
    codeEdit->setMarkerBackgroundColor(QColor("red")/*, mark*/);
    codeEdit->markerAdd(m_line - 1, 0);
}

void pythonIDE::on_pushButton_clicked()
{
    m_testConsole->clear();
}

void pythonIDE::openDemos()
{
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open Demo"), QDir::currentPath() + "/Demos", tr("*.sapy"));
    if (filePath.isEmpty())
        return;
    setText(filePath);
    QFileInfo fileInfo(filePath);
    QString pyPath = appsk::utils::convertSapyToPy(filePath, Constants::execPyDir);
    if (pyPath.isEmpty())
        return;
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    bsCore.addSapyFile(filePath,ui->chanelList->currentText());
    bsCore.addNodeFile(pyPath,ui->chanelList->currentText());
}

void pythonIDE::changeActionStatus(int action) {
    if (action == 1 || action == 2) {
        ui->saveFile->setEnabled(false);
        ui->testRun->setEnabled(false);
    } else {
        ui->saveFile->setEnabled(true);
        ui->testRun->setEnabled(true);
    }
}

void pythonIDE::keyPressEvent(QKeyEvent *event)
{
    BsCore &bscore = AppSingleton<BsCore>::instance();
    emit bscore.eventTrigger(BsCore::eKey, QString::number(event->key(),16));
}

bool pythonIDE::eventFilter(QObject *watched, QEvent *event)
{
    if(event->type()==QEvent::KeyPress)
    {
        auto keyEvent{static_cast<QKeyEvent *>(event)};
        if(runState)
        {
            keyPressEvent(keyEvent);
            event->accept();
            return true;
        }
        if (keyEvent->key() == Qt::Key_F1)
        {
            auto codeEditor{qobject_cast<QsciScintilla*>(watched)};
            if(nullptr==codeEditor)
            {
                return false;
            }
            auto cursorWord{getCodeEditorCursorWord(codeEditor)};
            if(cursorWord.isEmpty())
            {
                return true;
            }
            showHelp(cursorWord);
            return true; // 表示事件已经被处理
        }
    }
    return watched->event(event);
}

void pythonIDE::on_newFile_clicked()
{
    QString filePath =  QFileDialog::getSaveFileName(this, tr("New File"), QDir::currentPath(), tr("File(*.sapy)"));
    auto codeEditor{creatOneCodeEdit()};
    codeEditor->setFilePath(filePath);
    QFile file(filePath);
    if (!file.open(QFile::WriteOnly)) {
        qInfo()<<"文件打开失败.......";
        return ;
    }
    QString text = codeEditor->text();
    file.write(text.toUtf8());
    file.close();
    QString pyPath = appsk::utils::convertSapyToPy(filePath, Constants::execPyDir);
    QFileInfo info{pyPath};
    ui->twCodeWindow->addTab(codeEditor, info.fileName());
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    bsCore.addSapyFile(filePath,ui->chanelList->currentText());
    bsCore.addNodeFile(pyPath,ui->chanelList->currentText());
    newFileCount++;
    for (int i = ui->twCodeWindow->count()-1; i>=0; i--)
    {
        QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(i));
        if(codeEdit->getFilePath().isEmpty())
        {
            closeOneTabWidget(i);
        }
    }
}

void pythonIDE::on_openFile_clicked()
{
    AppConfig &appconfig = AppSingleton<AppConfig>::instance();
    QString filePath = QFileDialog::getOpenFileName(this, "Open file", appconfig.m_pythonFilePath, tr("File(*.sapy)"));
    if (filePath.isEmpty())
    {
        return;
    }
    else
    {
        appconfig.m_pythonFilePath = filePath;
    }
    appconfig.writeConfig();
    openFile(filePath);
    QString pyPath = appsk::utils::convertSapyToPy(filePath, Constants::execPyDir);
    if (pyPath.isEmpty())
        return;
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    bsCore.addSapyFile(filePath,ui->chanelList->currentText());
    bsCore.addNodeFile(pyPath,ui->chanelList->currentText());
}

void pythonIDE::on_saveFile_clicked()
{
    saveFile(ui->twCodeWindow->currentIndex());
}

void pythonIDE::on_saveAs_clicked()
{
    saveFileAs(ui->twCodeWindow->currentIndex());
}

void pythonIDE::on_testRun_clicked()
{
    runState=!runState;
    if(runState)
    {
        ui->testRun->setIcon(QIcon{":/resource/images/mainwindow/stop.svg"});
        ui->testRun->setToolTip(tr("Stop"));
        testRunSapy();
        ui->twCodeWindow->setTabsClosable(false);
    }
    else
    {
        ui->testRun->setIcon(QIcon{":/resource/images/mainwindow/start.svg"});
        ui->testRun->setToolTip(tr("Run"));
        testStopSapy();
        ui->twCodeWindow->setTabsClosable(true);
    }
}

void pythonIDE::on_chanelList_currentIndexChanged(const QString &arg1)
{
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    auto moduleInfo{bsCore.getModuleInfoHash().value(arg1)};
    if(moduleInfo.m_isInstalled)
    {
        runState=true;
        ui->testRun->setIcon(QIcon{":/resource/images/mainwindow/stop.svg"});
        ui->testRun->setToolTip(tr("Stop"));
    }
    else
    {
        runState=false;
        ui->testRun->setIcon(QIcon{":/resource/images/mainwindow/start.svg"});
        ui->testRun->setToolTip(tr("Run"));
    }
    closeAllFiles();
    for(auto const &filePath:std::as_const(moduleInfo.m_sapyPathList))
    {
        openFile(filePath);
    }
}

void pythonIDE::on_twCodeWindow_tabCloseRequested(int index)
{
    QsciScintilla *codeEdit = reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->widget(index));
    QString filePath = codeEdit->getFilePath();
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    QString pyPath = appsk::utils::convertSapyToPy(filePath, Constants::execPyDir);
    bsCore.removeSapyFile(filePath,ui->chanelList->currentText());
    bsCore.removeNodeFile(pyPath,ui->chanelList->currentText());
}

void pythonIDE::on_lineEditFilter_textChanged(const QString &arg1)
{
    if(1==ui->tabWidgetAssistant->currentIndex())//symbols
    {
        m_symbolSortModel->setFilterFixedString(arg1);
        ui->treeViewSymbols->expandAll();
    }
    else if(0==ui->tabWidgetAssistant->currentIndex())//functions
    {

    }
}


void pythonIDE::on_treeViewSymbols_customContextMenuRequested(const QPoint &pos)
{
    auto index{ui->treeViewSymbols->indexAt(pos)};
    if(!index.isValid())
    {
        return;
    }
    auto trueIndex{m_symbolSortModel->mapToSource(index)};
    auto item{m_symbolsModel->itemFromIndex(trueIndex)};
    if(item==nullptr)
    {
        return;
    }
    switch (item->data(Qt::UserRole+20).toInt())
    {
    case 20://channel
    {
        QMenu menu;
        menu.addAction(tr("Send Message"),[=]()
        {
            auto code{QString{"sendMsg(__name__,0x66,bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88]))"}};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);

        });
        menu.addAction(tr("Copy Name"),[=]()
        {
            auto clipboard{QApplication::clipboard()};
            clipboard->setText(item->text());
        });
        menu.exec(QCursor::pos());
        break;
    }
    case 21://msg
    {
        QMenu menu;
        menu.addAction(tr("Update Message by Name"),[=]()
        {
            auto code{QString{"updateCanMsgeByMsgeName('%1',bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88]),__name__)"}.arg(item->text())};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);

        });
        menu.addAction(tr("Update Message by ID"),[=]()
        {
            auto &&msgIdStr{getMessageIdByName(item->text())};
            auto code{QString{"updateCanMsgeByMsgeId(%1, bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88]), __name__)"}.arg(msgIdStr)};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);
        });
        menu.addAction(tr("On Receiving"),[=]()
        {
            auto &&messageName{item->text()};
            auto &&msgIdStr{getMessageIdByName(messageName)};

            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(ui->chanelList->currentText());
            if(!network) return;
            auto msg{network->findMsgByName(messageName)};
            QString firstSignalName{"signal name"};
            if(msg->m_signals.size()>0)
            {
                firstSignalName=msg->m_signals.begin().key();
            }
            auto code{QString{"def onReceive%1(message):\n\tprint(message.data())\n\tprint(message.getSignalRawValue('%3'))\nregisterFuc(EventType.eMessage, 'onReceive%1', '%2')\n"}.arg(messageName).arg(msgIdStr).arg(firstSignalName)};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);
        });
        menu.addAction(tr("Copy Name"),[=]()
        {
            auto clipboard{QApplication::clipboard()};
            clipboard->setText(item->text());
        });
        menu.exec(QCursor::pos());
        break;
    }
    case 22://signal
    {
        QMenu menu;
        menu.addAction(tr("Update Signal by Name"),[=]()
        {
            auto code{QString{"updateCanSignalByMsgeName('%1','%2', 1, __name__)"}.arg(item->parent()->text()).arg(item->text())};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);
        });
        menu.addAction(tr("Update Signal by ID"),[=]()
        {
            auto &&msgIdStr{getMessageIdByName(item->parent()->text())};
            auto code{QString{"updateCanMsgeByMsgeId(%1, bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88]), __name__)"}.arg(msgIdStr)};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);

        });
        menu.addAction(tr("On Receiving"),[=]()
        {
            auto code{QString{"def onReceive%1(signal):\n\tprint(signal.getName())\n\tprint(signal.getRawValue())\n\tprint(signal.getPhyValue())\nregisterFuc(EventType.eSignal, 'onReceive%1', '%1')\n"}.arg(item->text())};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);
        });
        menu.addAction(tr("Copy Name"),[=]()
        {
            auto clipboard{QApplication::clipboard()};
            clipboard->setText(item->text());
        });
        menu.exec(QCursor::pos());
        break;
    }
    case 23://sys var
    {
        QMenu menu;
        menu.addAction(tr("Set System Variable"),[=]()
        {
            auto code{QString{"setSysVarValue('%1',9.99)"}.arg(item->text())};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);
        });
        menu.addAction(tr("Get System Variable"),[=]()
        {
            auto code{QString{"%1=getSysVarValue('%2')"}.arg(item->text().toLower()).arg(item->text())};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);
        });
        menu.addAction(tr("Variable Changed Event"),[=]()
        {
            auto code{QString{"def on%1Changed(value):\n\tprint(value)\nregisterFuc(EventType.eSysVar,'on%1Changed','%1')\n"}.arg(item->text()).arg(item->text())};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);
        });
        menu.addAction(tr("Copy"),[=]()
        {
            auto clipboard{QApplication::clipboard()};
            clipboard->setText(item->text());
        });
        menu.exec(QCursor::pos());
        break;
    }
    case 24://fr message
    {
        QMenu menu;
        menu.addAction(tr("Update Message by Name"),[=]()
        {
            auto code{QString{"updateFlexrayMsgeByMsgeName('%1', bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88]), __name__)"}.arg(item->text())};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);

        });
        menu.addAction(tr("Update Message by ID"),[=]()
        {
            auto &&msgIdStr{getFrMessageIdByName(item->text())};

            auto code{QString{"updateFlexrayMsgeByMsgeId(%1, 0, 1, bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88]), __name__)"}.arg(msgIdStr)};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);
        });
        //        menu.addAction(tr("On Receiving"),[=]()
        //        {
        //            auto &&messageName{item->text()};
        //            auto &&msgIdStr{getMessageIdByName(messageName)};

        //            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(ui->chanelList->currentText());
        //            if(!network) return;
        //            auto msg{network->findMsgByName(messageName)};
        //            QString firstSignalName{"signal name"};
        //            if(msg->m_signals.size()>0)
        //            {
        //                firstSignalName=msg->m_signals.begin().key();
        //            }
        //            auto code{QString{"def onReceive%1(message):\n\tprint(message.data())\n\tprint(message.getSignalRawValue('%3'))\nregisterFuc(EventType.eMessage, 'onReceive%1', '%2')\n"}.arg(messageName).arg(msgIdStr).arg(firstSignalName)};
        //            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
        //            codeEdit->insert(code);
        //        });
        menu.addAction(tr("Copy Name"),[=]()
        {
            auto clipboard{QApplication::clipboard()};
            clipboard->setText(item->text());
        });
        menu.exec(QCursor::pos());
        break;
    }
    case 25://fr signal
    {
        QMenu menu;
        menu.addAction(tr("Update Signal by Name"),[=]()
        {
            auto code{QString{"updateFlexraySignalByMsgeName('%1','%2', 2, __name__)"}.arg(item->parent()->text()).arg(item->text())};
            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
            codeEdit->insert(code);
        });
        //        menu.addAction(tr("Update Signal by ID"),[=]()
        //        {
        //            auto &&msgIdStr{getFrMessageIdByName(item->parent()->text())};
        //            auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(ui->chanelList->currentText());
        //            if(!network) return "";
        //            auto msg{network->getFrameByName(item->parent()->text())};
        //            msg-
        //            auto code{QString{"updateFlexrayMsgeByMsgeId(%1, 0, 1, bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88]), __name__)"}.arg(msgIdStr)};
        //            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
        //            codeEdit->insert(code);

        //        });
        //        menu.addAction(tr("On Receiving"),[=]()
        //        {
        //            auto code{QString{"def onReceive%1(signal):\n\tprint(signal.getName())\n\tprint(signal.getRawValue())\n\tprint(signal.getPhyValue())\nregisterFuc(EventType.eSignal, 'onReceive%1', '%1')\n"}.arg(item->text())};
        //            auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
        //            codeEdit->insert(code);
        //        });
        menu.addAction(tr("Copy Name"),[=]()
        {
            auto clipboard{QApplication::clipboard()};
            clipboard->setText(item->text());
        });
        menu.exec(QCursor::pos());
        break;
    }
    default:
    {
        //sawarn<<"Invalid type.";
    }
    }
}


void pythonIDE::on_lineEditFunctionsFilter_editingFinished()
{
    //ui->textBrowserHelp->find(ui->lineEditFunctionsFilter->text());
}

void pythonIDE::on_treeWidgetContents_itemDoubleClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column);
    if(nullptr==item)
    {
        return;
    }
    auto sourceCode{item->data(0,Qt::UserRole+1).toString()};
    auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
    codeEdit->insert(sourceCode);
}

void pythonIDE::on_treeWidgetContents_customContextMenuRequested(const QPoint &pos)
{
    auto item{ui->treeWidgetContents->itemAt(pos)};
    if(item==nullptr)
    {
        return;
    }

    QMenu menu;
    auto sourceCode{item->data(0,Qt::UserRole+1).toString()};
    menu.addAction(tr("Help"),[=]()
    {
        showHelp(item->text(0));
    });
    menu.addAction(tr("Copy code"),[=]()
    {
        auto clipboard{QApplication::clipboard()};
        clipboard->setText(sourceCode);
    });
    menu.exec(QCursor::pos());
}

void pythonIDE::on_lineEditFunctionsFilter_textChanged(const QString &filter)
{
    filterTreeWidget(filter,ui->treeWidgetContents);
}

void pythonIDE::on_treeViewSymbols_doubleClicked(const QModelIndex &index)
{
    if(!index.isValid())
    {
        return;
    }
    auto trueIndex{m_symbolSortModel->mapToSource(index)};
    auto item{m_symbolsModel->itemFromIndex(trueIndex)};
    if(item==nullptr)
    {
        return;
    }
    switch (item->data(Qt::UserRole+20).toInt())
    {
    case 20://channel
    {
        auto code{QString{"sendMsg('%1',0x66,bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88]))"}.arg(item->text())};
        auto codeEdit{dynamic_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
        codeEdit->insert(code);
        break;
    }
    case 21://can msg
    {
        if(nullptr==item->parent()->parent())
        {
            return;
        }
        auto &&channel{item->parent()->parent()->text()};
        auto &&messageName{item->text()};
        auto &&msgIdStr{getMessageIdByName(messageName)};
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(channel);
        if(!network) return;
        auto msg{network->findMsgByName(messageName)};
        QString firstSignalName{"signal name"};
        if(msg->m_signals.size()>0)
        {
            firstSignalName=msg->m_signals.begin().key();
        }
        auto code{QString{"def onReceive%1(message):\n\tprint(message.data())\n\tprint(message.getSignalRawValue('%3'))\nregisterFuc(EventType.eMessage, 'onReceive%1', '%2')\n"}.arg(messageName).arg(msgIdStr).arg(firstSignalName)};
        auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
        codeEdit->insert(code);
        break;
    }
    case 22://can signal
    {
        auto code{QString{"def onReceive%1(signal):\n\tprint(signal.getName())\n\tprint(signal.getRawValue())\n\tprint(signal.getPhyValue())\nregisterFuc(EventType.eSignal, 'onReceive%1', '%1')\n"}.arg(item->text())};
        auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
        codeEdit->insert(code);
        break;
    }
    case 23://sys var
    {
        auto code{QString{"def on%1Changed(value):\n\tprint(value)\nregisterFuc(EventType.eSysVar,'on%1Changed','%1')\n"}.arg(item->text()).arg(item->text())};
        auto codeEdit{dynamic_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
        codeEdit->insert(code);
        break;
    }

    case 25://fr signal
    {
        auto code{QString{"def onReceive%1(signal):\n\tprint(signal.getName())\n\tprint(signal.getRawValue())\n\tprint(signal.getPhyValue())\nregisterFuc(EventType.eSignal, 'onReceive%1', '%1')\n"}.arg(item->text())};
        auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
        codeEdit->insert(code);
        break;
    }
    case 26://lin msg
    {
        if(nullptr==item->parent()->parent())
        {
            return;
        }
        auto &&channel{item->parent()->parent()->text()};
        auto &&messageName{item->text()};
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(channel);
        if(!network)
            return;
        auto msg{network->getFrameByName(messageName)};
        QString msgIdStr{"0x"+QString{"%1"}.arg(msg->id(),2,16,QChar{'0'}).toUpper()};
        auto code{QString{"def onReceive%1(message):\n\tprint(message.data())\nregisterFuc(EventType.eMessage, 'onReceive%1', '%2')\n"}.arg(messageName).arg(msgIdStr)};
        auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
        codeEdit->insert(code);
        break;
    }
    case 27://lin signal
    {
        auto code{QString{"def onReceive%1(signal):\n\tprint(signal.getName())\n\tprint(signal.getRawValue())\n\tprint(signal.getPhyValue())\nregisterFuc(EventType.eSignal, 'onReceive%1', '%1')\n"}.arg(item->text())};
        auto codeEdit{reinterpret_cast<QsciScintilla *>(ui->twCodeWindow->currentWidget())};
        codeEdit->insert(code);
        break;
    }
    default:
    {
        //sawarn<<"Invalid type.";
    }
    }
}

void pythonIDE::on_toolButtonAddSysVar_clicked()
{
    if(nullptr==m_sysVarTableDialog)
    {
        m_sysVarTableDialog=new SysVarTableDialog{this};
        connect(m_sysVarTableDialog,&SysVarTableDialog::destroyed,this,[&](){m_sysVarTableDialog=nullptr;});
    }
    m_sysVarTableDialog->exec();
}

