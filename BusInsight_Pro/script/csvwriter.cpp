#include "csvwriter.h"

CsvWriter::CsvWriter(const QString& filePath, const QChar& separator)
    : m_file(filePath), m_separator(separator), m_isOpen(false)
{
    // 设置文本流编码为 UTF-8，确保中文等特殊字符正常处理
    m_stream.setCodec("UTF-8");
}

CsvWriter::~CsvWriter()
{
    close();
}

bool CsvWriter::open()
{
    if (m_isOpen) return true;

    // 以写入模式打开文件，若文件已存在则覆盖
    if (m_file.open(QIODevice::Append | QIODevice::Text)) {
        m_stream.setDevice(&m_file);
        m_isOpen = true;
        return true;
    }
    return false;
}

void CsvWriter::close()
{
    if (m_isOpen) {
        m_file.close();
        m_isOpen = false;
    }
}

bool CsvWriter::writeRow(const QStringList& fields)
{
    if (!m_isOpen) return false;

    QStringList escapedFields;
    foreach (const QString& field, fields) {
        escapedFields << escapeField(field);
    }

    // 用分隔符连接所有字段并写入
    m_stream << escapedFields.join(m_separator) << "\n";
    // 确保数据立即写入文件
    m_stream.flush();
    return true;
}

bool CsvWriter::isOpen() const
{
    return m_isOpen;
}

QString CsvWriter::escapeField(const QString& field)
{
    // 如果字段包含分隔符、引号或换行符，需要用双引号包裹
    if (field.contains(m_separator) || field.contains('"') || field.contains('\n') || field.contains('\r')) {
        // 替换字段中的双引号为两个双引号（CSV 转义规则）
        QString escaped = field;
        escaped.replace("\"", "\"\"");
        return "\"" + escaped + "\"";
    }
    return field;
}
