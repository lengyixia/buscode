#ifndef BLFLOGWRITTER_H
#define BLFLOGWRITTER_H

#include <QObject>
#include <vector>
#include <memory>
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
    VBLCANFDMessage64_1 m_canFdFrm;
    //lin
    VBLLINMessage2 m_linFrm;
    //fxr
    VBLFLEXRAYVFrReceiveMsgEx m_fxrFrm;
};

#endif // BLFLOGWRITTER_H
