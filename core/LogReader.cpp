#include "LogReader.h"
#include <QFile>
#include <QTextStream>
#include <QStringConverter>

bool LogReader::open(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly))
        return false;

    QByteArray raw = file.readAll();
    file.close();

    // Try UTF-8 first, fallback to Latin1 (which never fails)
    auto toUtf8 = QStringDecoder(QStringDecoder::Utf8);
    QString text = toUtf8(raw);
    if (!toUtf8.hasError()) {
        m_encoding = "UTF-8";
    } else {
        // Fallback to Latin1
        text = QString::fromLatin1(raw);
        m_encoding = "Latin1";
    }

    m_lines = text.split('\n');
    // Remove trailing empty line if the file ended with a newline
    if (!m_lines.isEmpty() && m_lines.last().isEmpty())
        m_lines.removeLast();

    m_filePath = filePath;
    return true;
}

QString LogReader::line(int index) const
{
    if (index >= 0 && index < m_lines.size())
        return m_lines.at(index);
    return {};
}

QStringList LogReader::effectiveLines(int skipN) const
{
    if (skipN <= 0)
        return m_lines;
    if (skipN >= m_lines.size())
        return {};
    return m_lines.mid(skipN);
}

bool LogReader::tryReadWithEncoding(const QString &/*filePath*/, const QByteArray &/*codecName*/)
{
    // Reserved for future encoding support
    return false;
}
