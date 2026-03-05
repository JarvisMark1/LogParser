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
    auto tryDouble = [&](const QString &name) -> double {
        QString val = match.captured(name);
        if (val.isEmpty()) return std::nan("");
        bool ok = false;
        double d = val.toDouble(&ok);
        return ok ? d : std::nan("");
    };

    rec.timestamp = tryDouble("timestamp");
    if (std::isnan(rec.timestamp))
        rec.timestamp = tryDouble("t");

    rec.ax = tryDouble("ax");
    rec.ay = tryDouble("ay");
    rec.az = tryDouble("az");
    rec.gx = tryDouble("gx");
    rec.gy = tryDouble("gy");
    rec.gz = tryDouble("gz");

    rec.lat = tryDouble("lat");
    rec.lon = tryDouble("lon");
    rec.h   = tryDouble("h");
    rec.vn  = tryDouble("vn");
    rec.ve  = tryDouble("ve");
    rec.vd  = tryDouble("vd");

    QString statusVal = match.captured("status");
    if (!statusVal.isEmpty())
        rec.status = statusVal;

    // Capture topic from regex named group first
    QString topicVal = match.captured("topic");
    if (!topicVal.isEmpty())
        rec.topic = topicVal;

    // Auto-detect topic as fallback if not captured
    if (rec.topic.isEmpty()) {
        bool hasAcc = !std::isnan(rec.ax) || !std::isnan(rec.ay) || !std::isnan(rec.az);
        bool hasGyro = !std::isnan(rec.gx) || !std::isnan(rec.gy) || !std::isnan(rec.gz);
        bool hasGnss = !std::isnan(rec.lat) || !std::isnan(rec.lon);

        if (hasAcc && hasGyro)
            rec.topic = "IMU";
        else if (hasAcc)
            rec.topic = "ACC";
        else if (hasGyro)
            rec.topic = "GYRO";
        if (hasGnss)
            rec.topic = hasAcc || hasGyro ? "MIXED" : "GNSS";
    }
}
