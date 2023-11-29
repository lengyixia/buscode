#include "log2csv.h"
#include "ui_log2csv.h"
#include "utils.h"
#include "logparser.h"
#include <QFileDialog>
#include <QDir>
#include <QMessageBox>
#include <QMetaType>

Log2Csv::Log2Csv(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Log2Csv)
{
    ui->setupUi(this);
    qRegisterMetaType<ConvertFinishedState>("ConvertFinishedState");

    m_convertor = new LogToCsvConvertor(m_pro, this);
    connect(m_convertor, &LogToCsvConvertor::sigCurrentParseProgress, this, &Log2Csv::currentParseProgress);
    connect(m_convertor, &LogToCsvConvertor::sigCollectingFrameProgress, this, &Log2Csv::currentCollectingFrameProgress);
    connect(m_convertor, &LogToCsvConvertor::sigCurrentWriteProgress, this, &Log2Csv::currentWriteProgress);
    connect(m_convertor, &LogToCsvConvertor::sigConvertFinished, this, &Log2Csv::convertFinished);
}

Log2Csv::~Log2Csv()
{
    delete ui;
}

void Log2Csv::on_pbImportBinLogFile_clicked()
{
//    m_logFileInputName = QFileDialog::getOpenFileName(this,
//                                                  tr("Open Log file"),
//                                                  QDir::currentPath(),
//                                                  tr("BusInsight Log Files(*.bin *.asc *.blf)"));
//    if (m_logFileInputName.isEmpty()) {
//        return;
//    }

    QFileDialog dialog(this);
        dialog.setFileMode(QFileDialog::ExistingFile);
        dialog.setNameFilter(tr("BusInsight Log Files (*.bin *.asc *.blf)"));
        dialog.setOption(QFileDialog::DontUseNativeDialog); // 禁用原生对话框以便手动控制关闭事件

        if (dialog.exec()) {
            m_logFileInputName = dialog.selectedFiles().at(0);
            // 其他操作...
            QFileInfo fileInfo(m_logFileInputName);
            m_logFileOutputName = fileInfo.absolutePath() +"/"+ fileInfo.baseName() + SUFFIX_CSV;


            m_convertor->setInputLogName(m_logFileInputName);
            m_convertor->startConvert();
            qInfo()<<"output file"<<m_logFileOutputName;
        } else {
            // 用户选择取消，执行相应处理...
            return;
        }

//    QFileInfo fileInfo(m_logFileInputName);
//    m_logFileOutputName = fileInfo.absolutePath() +"/"+ fileInfo.baseName() + SUFFIX_CSV;
//    qInfo()<<"output file"<<m_logFileOutputName;

//    m_convertor->setInputLogName(m_logFileInputName);
//    m_convertor->startConvert();
}

void Log2Csv::on_pbClose_clicked()
{
    this->close();
}

void Log2Csv::convertFinished(const ConvertFinishedState &state)
{
    QString info;
    switch(state) {
    case ConvertStoppedParsing:
        info = "Stopped Parsing!";
        break;
    case ConvertStoppedCollecting:
        info = "Stopped Collecting!";
        break;
    case ConvertStoppedWriting:
        info = "Stopped Writing!";
        break;
    case ConvertWriteFailed:
        info = "Write Csv Failed! Please check if this file is currently in use or if you have the access permissions";
        break;
    case ConvertSuccess:
        info = QString("Output file is %1").arg(m_logFileOutputName);
        break;
    default:
        break;
    }
    QMessageBox::information(this, tr("Convert Info:"), info);
}

void Log2Csv::currentParseProgress(int value)
{
    QString format = QString("Parsing log file ... %1%").arg(QString::number(value));
    qDebug() << format;
    setProgressFormat(format, value);
}

void Log2Csv::currentCollectingFrameProgress(int value)
{
    QString format = QString("Collecting log Frame ... %1%").arg(QString::number(value));
    setProgressFormat(format, value);
}

void Log2Csv::currentWriteProgress(int value)
{
    QString format = QString("Writing to file ... %1%").arg(QString::number(value));
    setProgressFormat(format, value);
}

void Log2Csv::setProgressFormat(QString format, int value)
{
    ui->progressBar->setFormat(format);
    ui->progressBar->setValue(value);
}


void Log2Csv::on_pbCancelConvert_clicked()
{
    m_convertor->cancelConvert();
}
