#ifndef LOG2CSV_H
#define LOG2CSV_H

#include <QDialog>
#include <QVector>
#include "xtrigger.h"
#include "logtocsvconvertor.h"

namespace Ui {
class Log2Csv;
}

namespace Ui {
class Log2Csv;
}

class Log2Csv : public QDialog
{
    Q_OBJECT

public:
    explicit Log2Csv(QWidget *parent = 0);
    ~Log2Csv();

private slots:
    void on_pbImportBinLogFile_clicked();

    void on_pbClose_clicked();

    void convertFinished(const ConvertFinishedState &state);

    void currentParseProgress(int value);
    void currentCollectingFrameProgress(int value);
    void currentWriteProgress(int value);
    void on_pbCancelConvert_clicked();

private:
    void setProgressFormat(QString format, int value);
    const QString SUFFIX_CSV = ".csv";
    Ui::Log2Csv *ui;
    QString m_logFileInputName;
    QString m_logFileOutputName;
    LogToCsvConvertor *m_convertor = nullptr;
    IProject *m_pro = nullptr ;
};

#endif // LOG2CSV_H
