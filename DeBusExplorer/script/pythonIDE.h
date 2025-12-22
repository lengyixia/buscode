#ifndef PYTHONIDE_H
#define PYTHONIDE_H

#include <QWidget>
#include <QSplitter>
#include <QMap>
#include <QCompleter>
#include "databasemanager.h"
#include "utils/misc.h"
#include "QListWidgetItem"
#include "channel.h"
#include "HelpDialog.h"
#include "SysVarTableDialog.h"
#include <QComboBox>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QTreeWidget>
#include <QPointer>

class pythonCodeTextEdit;
class QsciScintilla;
class QsciAPIs;
class PythonQtScriptingConsole;

namespace Ui {
class pythonIDE;
}

class pythonIDE : public QWidget
{
    Q_OBJECT

public:
    explicit pythonIDE(QWidget *parent = nullptr,int cannum = 0,int linnum = 0,int frnum = 0);
    QsciScintilla *creatOneCodeEdit();
    void setText(QString filePath);
    ~pythonIDE();
    static void loadTableOfContents(const QJsonObject &bookObj, QTreeWidget *treeWidget);
    static void filterTreeWidget(const QString &filter, QTreeWidget *treeWidget);

signals:
    void updateInfo(int index, QsciAPIs* apis, QMap<QString, QMap<QString, QString>>& database);
    void setAction(int action);

public slots:
    void handleDatabaseUpdated(void *,const Channel &);
    void updateCAN(int nums);
    void updateLIN(int nums);
    void updateFr(int nums);
    void onSysVarUpdated();
    void showInfoOnConsole(const QString &info);
    void showWarningOnConsole(const QString &warn);
    void showErrorOnConsole(const QString &error);

private slots:
    void closeOneTabWidget(int index);
    void notifyErrorLine(const QString& error);
    void updateLineNumberWidth();
    void textModified(/*bool isModified*/);
    void handleCursorChanged(int line, int index);
    void openDemos();
    void changeActionStatus(int action);
    void on_pushButton_clicked();
    void keyPressEvent(QKeyEvent *event)override;
    bool eventFilter(QObject *watched, QEvent *event) override;
    void on_newFile_clicked();
    void on_openFile_clicked();
    void on_saveFile_clicked();
    void on_saveAs_clicked();
    void on_testRun_clicked();
    void on_chanelList_currentIndexChanged(const QString &arg1);
    void on_twCodeWindow_tabCloseRequested(int index);
    void on_lineEditFilter_textChanged(const QString &arg1);
    void on_treeViewSymbols_customContextMenuRequested(const QPoint &pos);
    void on_lineEditFunctionsFilter_editingFinished();
    void on_treeWidgetContents_itemDoubleClicked(QTreeWidgetItem *item, int column);
    void on_treeWidgetContents_customContextMenuRequested(const QPoint &pos);
    void on_lineEditFunctionsFilter_textChanged(const QString &filter);
    void on_treeViewSymbols_doubleClicked(const QModelIndex &index);
    void on_toolButtonAddSysVar_clicked();

protected:

private:
    QString LoadFile(const QString &fileName);
    QString removeTempPy(const QString &fileName);
    bool loadPythonFile(const QString &filePath, QsciAPIs *apis);
    void loadCompleteFile(QString filePath);
    bool isNodeName(QString name, Vector::DBC::Node &node);
    bool isMsgName(QString name, Vector::DBC::Node &node, Vector::DBC::Message &message);
    void testRunSapy();
    void testStopSapy();
    int saveFile(int tabIndex);
    bool saveFileAs(int tabIndex);
    void updateTabDatabase(int index);
    void updateApisDatabase(QsciAPIs *apis);
    void closeAllFiles();
    void openFiles(const QStringList &filePathList);
    void openFile(const QString& filePath);
    int CANNums;
    int LINNums;
    int FRNums;
    //assitant related
    void buildModels();
    void initUi();
    void createCanMessagesItem(QStandardItem *chnNameItem);
    void createCanNodesItem(QStandardItem *chnNameItem);
    void createSysVarItems(QStandardItem *sysVarRootItem);
    void createFrxMessageItem(QStandardItem *chnNameItem);
    void createLinMessagesItem(QStandardItem *chnNameItem);
    void updateChannelList();
    QString getMessageIdByName(const QString &messageName);
    QString getFrMessageIdByName(const QString &messageName);
    QString getCodeEditorCursorWord(QsciScintilla *editor);
    QString getIdentifierByIndex(const QString &sourceCode,const int &index);
    void showHelp(const QString &content);
    QStandardItemModel *m_symbolsModel{nullptr};
    QSortFilterProxyModel *m_symbolSortModel{nullptr};
    QPointer<HelpDialog> m_helpDialog{nullptr};
    QPointer<SysVarTableDialog> m_sysVarTableDialog{nullptr};

private:
    Ui::pythonIDE *ui;
    QString m_getJedi;
    int newFileCount = 1;
    QMap<QString, QColor> m_keyWordsColor;
    QStringList m_keyWords;
    int m_line;
    PythonQtScriptingConsole *m_testConsole;
    QMap<QString, QMap<QString, QStringList>> m_database; //???(jyq)
    int m_index = 0;
    QStringList m_tempFilePaths;
    bool runState=false;
};

#endif // PYTHONIDE_H
