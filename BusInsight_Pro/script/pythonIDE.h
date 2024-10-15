#ifndef PYTHONIDE_H
#define PYTHONIDE_H

#include <QMainWindow>
#include <QSplitter>
#include <QMap>
#include <QCompleter>
#include "databasemanager.h"
#include "utils/misc.h"
#include "QListWidgetItem"
#include "channel.h"
#include <QComboBox>

class pythonCodeTextEdit;
class QsciScintilla;
class QsciAPIs;
class PythonQtScriptingConsole;

namespace Ui {
class pythonIDE;
}

class pythonIDE : public QMainWindow
{
    Q_OBJECT

public:
    explicit pythonIDE(QWidget *parent = nullptr,int cannum = 0,int linnum = 0,int frnum = 0);
    QsciScintilla *creatOneCodeEdit();
    void setText(QString filePath);
    ~pythonIDE();

signals:
    void updateInfo(int index, QsciAPIs* apis, QMap<QString, QMap<QString, QString>>& database);
    void saveCurFile(QString filePath);
    void setAction(int action);
public slots:
    void handleDatabaseUpdated(void *,const Channel &);
    void updateCAN(int nums);
    void updateLIN(int nums);
    void updateFr(int nums);

private slots:
    void closeOneTabWidget(int index);
    void deleteItem(int index);
    void notifyErrorLine(const QString& error);
    void on_actionNew_File_triggered();
    void updateLineNumberWidth();
    void textModified(/*bool isModified*/);
    void handleCursorChanged(int line, int index);
    void handleItemClicked(QListWidgetItem *item);

    void openDemos();
    void addImportFile();
    void changeActionStatus(int action);

    void on_actionOpen_triggered();

    void on_actionSave_triggered();

    void on_actionTest_Run_triggered();

    void on_actionTest_Run_All_Files_triggered();

    void on_pushButton_clicked();

    void on_actionSave_As_triggered();

    void on_lwImport_customContextMenuRequested(const QPoint &pos);

    void on_actionactionTest_Stop_triggered();

    void keyPressEvent(QKeyEvent *event)override;


protected:
//    void

private:
    QString LoadFile(const QString &fileName);
    QString removeTempPy(const QString &fileName);
    bool loadPythonFile(const QString &filePath, QsciAPIs *apis);
    void loadCompleteFile(QString filePath);
//    void completeDatabase(QString wordUnderCursor);
    bool isNodeName(QString name, Vector::DBC::Node &node);
    bool isMsgName(QString name, Vector::DBC::Node &node, Vector::DBC::Message &message);
    void testRunSapy(int tabIndex);
    void saveFile(int tabIndex);
    void updateTabDatabase(int index);
    void updateApisDatabase(QsciAPIs *apis);
    int CANNums;
    int LINNums;
    int FRNums;
    QComboBox *cmb;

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
};

#endif // PYTHONIDE_H
