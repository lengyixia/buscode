#ifndef CSVWRITER_H
#define CSVWRITER_H
#include <QFile>
#include <QTextStream>
#include <QStringList>

class CsvWriter {
public:
    // 构造函数：接受文件路径和分隔符（默认为逗号）
    CsvWriter(const QString& filePath, const QChar& separator = ',');
    ~CsvWriter();

    // 打开文件
    bool open();
    // 关闭文件
    void close();
    // 写入一行数据
    bool writeRow(const QStringList& fields);
    // 检查文件是否处于打开状态
    bool isOpen() const;
    QString m_channelName;

private:
    // 处理需要转义的字段（包含分隔符、引号或换行符）
    QString escapeField(const QString& field);

    QFile m_file;
    QTextStream m_stream;
    QChar m_separator;
    bool m_isOpen;
};
#endif // CSVWRITER_H
