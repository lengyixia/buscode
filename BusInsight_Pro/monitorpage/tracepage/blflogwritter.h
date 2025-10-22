#ifndef BLFLOGWRITTER_H
#define BLFLOGWRITTER_H

#include <QObject>
#include <vector>
#include <memory>
#include <QFile>
#include <QDateTime>
#include "busdataframe.h"
#include "binlog.h"

//用于trace中记录日志的类
//主要功能：将BusDataFrame对象以需要的格式保存到BLF文件
class BlfLogWritter : public QObject
{
    Q_OBJECT
public:
    BlfLogWritter(const QString &fileName,int maxLogFileNumber,int maxLogFileSize,QObject *parent = nullptr);
    ~BlfLogWritter();

    bool appendNewFrame(const std::shared_ptr<BusDataFrame> &frame);

private:
    bool initCanHead();
    bool setCurrentTime(qint64 startTime);
    bool openFile();
    void closeFile();

    void writeCanFrame(const std::shared_ptr<BusDataFrame> &frame,int chnIdx);
    void writeLinFrame(const std::shared_ptr<BusDataFrame> &frame,int chnIdx);
    void writeFxrFrame(const std::shared_ptr<BusDataFrame> &frame,int chnIdx);

private:
    QString m_fileName;
    int m_maxLogFileNumber; //日志个数（存满一个文件就往下一个文件存）
    int m_maxLogFileSize;   //每个日志文件的大小（单位：k）
    int m_curLogFileNumber = 0;

    bool m_bSuccess = true;
    HANDLE m_blfFile = INVALID_HANDLE_VALUE;
    qint64 m_firstTime = 0;
    //can
    VBLCANMessage1 m_canFrm;
    /// @date: 2025.10.22 change by mahg
    /// @brief:添加CAN错误帧的存储
    VBLCANErrorFrameExt m_canErrFrm;
    VBLCANFDMessage64_1 m_canFdFrm;
    /// @date: 2025.10.22 change by mahg
    /// @brief:添加CAN FD错误帧的存储
    VBLCANFDErrorFrame64 m_canFdErrFrm;
    //lin
    VBLLINMessage2 m_linFrm;
    VBLLINReceiveError_t m_LinRecvErrFrm;
    VBLLINSendError_t m_LinSendErrFrm;
    //fxr
    VBLFLEXRAYVFrReceiveMsgEx m_fxrFrm;
};

class AscLogWritter : public QObject
{
    Q_OBJECT
public:
    AscLogWritter(const QString &fileName,int maxLogFileNumber,int maxLogFileSize,QObject *parent = nullptr);
    ~AscLogWritter();

    bool appendNewFrame(const std::shared_ptr<BusDataFrame> &frame);


private:
    bool openFile();
    void closeFile();
    bool rollOver();

    void writeCanFrame(const std::shared_ptr<BusDataFrame> &frame,int chnIdx);
    void writeLinFrame(const std::shared_ptr<BusDataFrame> &frame,int chnIdx);
    void writeFxrFrame(const std::shared_ptr<BusDataFrame> &frame,int chnIdx);

    QString formatHexNumber(uint64_t input);
    QString formatByteArray(const QByteArray *pba);
    QString formatArray(const QByteArray* pba);
private:
    QString m_fileName;
    int m_maxLogFileNumber; //日志个数（存满一个文件就往下一个文件存）
    int m_maxLogFileSize;   //每个日志文件的大小（单位：k）
    int m_fileSize = 0;  //当前文件大小
    int m_curLogFileNumber = 0;
    bool m_bSuccess = true;
    qint64 m_firstTime = 0; //记录录制得第一帧时间
    bool m_isFirstWrite = true;
    quint32 m_curFileIndex;
    quint32 m_maxBackupFiles;

    void writeHead(int type);
    void writeTail();
    void writeWithFieldWidth(int width, QString content);
    void writeSpace();
    void writeNewLine();

    const int m_timeStampFieldWidth = 10;
    const int m_canFdBusFieldWidth = 7;
    const int m_channelFieldWidth = 1;
    const int m_dirFieldWidth = 2;
    const int m_canFdMsgIdFieldWidth = 10;
    const int m_symbolicNameFieldWidth = 32;
    const int m_canFdBRSFieldWidth = 1;
    const int m_canFdESIFieldWidth = 1;
    const int m_canFdDLCFieldWidth = 1;
    const int m_canFdDataLenFieldWidth = 2;
    const int m_stdMsgIdFieldWidth = 15;
    const int m_stdDFieldWidth = 15;
    const int m_stdDataLenFieldWidth = 2;
    const int m_canFdFlagsWidth = 4;
    const int m_singleCharFieldWidth = 1;
    const int m_canFdMsgDurationWidth = 6;
    const int m_canFdMsgLenWidth = 3;
    const QString m_space = " ";
    const QString m_newLine = "\n";
    const QString m_canFdBusFormat = "CANFD";

    QMap<int,QString> DLCMap;
protected:
    QIODevice::OpenMode m_mode;
    QTextStream *m_stream;
    QFile *m_file = nullptr;
};



#endif // BLFLOGWRITTER_H
