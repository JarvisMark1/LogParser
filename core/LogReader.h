#ifndef LOGREADER_H
#define LOGREADER_H

#include <QString>
#include <QStringList>

class LogReader {
public:
    LogReader() = default;

    bool open(const QString &filePath);

    QString filePath() const { return m_filePath; }
    int lineCount() const { return m_lines.size(); }
    const QStringList &lines() const { return m_lines; }
    QString line(int index) const;

    // Returns lines after skipping the first N
    QStringList effectiveLines(int skipN) const;

    QString detectedEncoding() const { return m_encoding; }

private:
    bool tryReadWithEncoding(const QString &filePath, const QByteArray &codecName);

    QString m_filePath;
    QStringList m_lines;
    QString m_encoding;
};

#endif // LOGREADER_H
