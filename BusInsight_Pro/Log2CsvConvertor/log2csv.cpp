#include "log2csv.h"
#include "ui_log2csv.h"
#include "utils.h"
#include <QFileDialog>
#include <QDir>
#include <QMessageBox>
#include <QMetaType>
#include <QRegularExpression>

Log2Csv::Log2Csv(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Log2Csv)
{
    ui->setupUi(this);
    qRegisterMetaType<ConvertFinishedState>("ConvertFinishedState");
}

Log2Csv::~Log2Csv()
{
    delete ui;
}

void Log2Csv::on_pbImportBinLogFile_clicked()
{
    QFileDialog dialog(this);
    dialog.setFileMode(QFileDialog::ExistingFile);
    dialog.setNameFilter(tr("Log Files (*.blf *.asc)"));

    if (dialog.exec()) {
        QRegularExpression re("[\u4e00-\u9fa5]");
        QRegularExpressionMatch match = re.match(dialog.selectedFiles().at(0));
        if(match.hasMatch())
        {
            QMessageBox::information(this, tr("Warning"),tr("There should be no Chinese characters in the path!"));
            return;
        }

        m_logFileInputName = dialog.selectedFiles().at(0);

        QFileInfo fileInfo(m_logFileInputName);
        m_logFileOutputName = fileInfo.absolutePath() +"/"+ fileInfo.baseName() + SUFFIX_CSV;

        if(!m_convertor)
        {
            m_replayInfo.filePath = m_logFileInputName;
            m_replayInfo.dir = 3;
            m_replayInfo.isInclude = false;
            m_replayInfo.isOnline = false;
            m_convertor = new LogToCsvConvertor(m_replayInfo,this);

            connect(m_convertor, &LogToCsvConvertor::sigCurrentWriteProgress, this, &Log2Csv::currentWriteProgress);
            connect(m_convertor, &LogToCsvConvertor::sigConvertFinished, this, &Log2Csv::convertFinished);

            connect(m_convertor,&LogToCsvConvertor::replayOver,this,&Log2Csv::onReplayOver,Qt::QueuedConnection);
        }
        QString format = QString(tr("%1%")).arg(QString::number(0));
        setProgressFormat(format, 0);
        m_convertor->setInputLogName(m_logFileInputName);
        m_convertor->startConvert();
        qInfo()<<"output file"<<m_logFileOutputName;
    } else {
        return;
    }
}

void Log2Csv::on_pbClose_clicked()
{
    if(m_convertor)
        m_convertor->stopSend();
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
        info = tr("Write Csv Failed! Please check if this file is currently in use or if you have the access permissions");
        break;
    case ConvertSuccess:
        info = QString(tr("Output file is %1")).arg(m_logFileOutputName);
        break;
    default:
        break;
    }
    QMessageBox::information(this, tr("Convert Info:"), info);
}

void Log2Csv::currentWriteProgress(int value)
{
    if(value > 100) value = 100;
    QString format = QString(tr("Writing to file ... %1%")).arg(QString::number(value));
    setProgressFormat(format, value);
}

void Log2Csv::setProgressFormat(QString format, int value)
{
    ui->progressBar->setFormat(format);
    ui->progressBar->setValue(value);
}

void Log2Csv::on_pbCancelConvert_clicked()
{
    if(!m_convertor) return;

    if(m_convertor->isRunning())
    {
        m_convertor->stopSend();
        ui->pbCancelConvert->setText(tr("continue"));
    }
    else
    {
        m_convertor->startConvert();
        ui->pbCancelConvert->setText(tr("pause"));
    }
}

void Log2Csv::onReplayOver(bool)
{
    int value = 100;
    QString format = QString(tr("Writing to file ... %1%")).arg(QString::number(value));
    setProgressFormat(format, value);
    convertFinished(ConvertSuccess);
    qDebug() << "转换结束";
}
