#ifndef LINEPARSER_H
#define LINEPARSER_H

#include "ParsedRecord.h"
#include <QString>
#include <QRegularExpression>
#include <QVector>

class LineParser {
public:
    LineParser() = default;

    void setPattern(const QString &pattern, bool caseInsensitive = true, bool multiline = false);
    QString pattern() const { return m_patternStr; }

    // Parse a single line; lineNo is 1-based
    ParsedRecord parseLine(const QString &line, int lineNo) const;

    // Parse multiple lines at once (skipping first skipN lines)
    QVector<ParsedRecord> parseAll(const QStringList &lines, int skipFirstN = 0) const;

    bool isValid() const { return m_regex.isValid(); }
    QString errorString() const { return m_regex.errorString(); }

private:
    void fillRecord(ParsedRecord &rec, const QRegularExpressionMatch &match) const;

    QString m_patternStr;
    QRegularExpression m_regex;
};

#endif // LINEPARSER_H
