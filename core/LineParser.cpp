#include "LineParser.h"
#include <cmath>

void LineParser::setPattern(const QString &pattern, bool caseInsensitive, bool multiline)
{
    m_patternStr = pattern;
    QRegularExpression::PatternOptions opts;
    if (caseInsensitive)
        opts |= QRegularExpression::CaseInsensitiveOption;
    if (multiline)
        opts |= QRegularExpression::MultilineOption;
    m_regex.setPattern(pattern);
    m_regex.setPatternOptions(opts);
}

ParsedRecord LineParser::parseLine(const QString &line, int lineNo) const
{
    ParsedRecord rec;
    rec.lineNo = lineNo;
    rec.rawLine = line;

    if (!m_regex.isValid() || m_patternStr.isEmpty())
        return rec;

    auto match = m_regex.match(line);
    if (!match.hasMatch()) {
        rec.lineNo = -1;  // mark invalid
        return rec;
    }

    fillRecord(rec, match);
    return rec;
}

QVector<ParsedRecord> LineParser::parseAll(const QStringList &lines, int skipFirstN) const
{
    QVector<ParsedRecord> results;
    results.reserve(lines.size());

    for (int i = skipFirstN; i < lines.size(); ++i) {
        auto rec = parseLine(lines.at(i), i + 1);  // 1-based line number
        if (rec.isValid())
            results.append(rec);
    }
    return results;
}

void LineParser::fillRecord(ParsedRecord &rec, const QRegularExpressionMatch &match) const
{
    // Dynamically extract all named capture groups from the regex match
    QStringList groupNames = m_regex.namedCaptureGroups();
    for (const QString &name : groupNames) {
        if (name.isEmpty()) continue;  // unnamed group
        QString val = match.captured(name);
        if (!val.isEmpty())
            rec.fields[name] = val;
    }

    // Auto-detect topic as fallback if not captured by regex
    if (rec.topic().isEmpty()) {
        bool hasAcc  = rec.fields.contains("ax") || rec.fields.contains("ay") || rec.fields.contains("az");
        bool hasGyro = rec.fields.contains("gx") || rec.fields.contains("gy") || rec.fields.contains("gz");
        bool hasGnss = rec.fields.contains("lat") || rec.fields.contains("lon");

        if (hasAcc && hasGyro)
            rec.setTopic("IMU");
        else if (hasAcc)
            rec.setTopic("ACC");
        else if (hasGyro)
            rec.setTopic("GYRO");
        if (hasGnss)
            rec.setTopic(hasAcc || hasGyro ? "MIXED" : "GNSS");
    }
}
