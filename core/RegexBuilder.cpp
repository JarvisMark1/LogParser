#include "RegexBuilder.h"
#include <QRegularExpression>

// ─── RegexBlock ───────────────────────────────────────────

QString RegexBlock::toRegex() const
{
    QString pattern;
    switch (type) {
    case Literal:
        pattern = QRegularExpression::escape(value);
        break;
    case Timestamp:
        // Pure numeric timestamp capture — user adds surrounding literals (like [ ]) themselves
        pattern = R"((?<timestamp>[-+]?\d+(?:\.\d+)?))";
        break;
    case Number:
        if (!value.isEmpty())
            pattern = QString(R"((?<%1>[-+]?\d+(?:\.\d+)?))").arg(value);
        else
            pattern = R"([-+]?\d+(?:\.\d+)?)";
        break;
    case KeyValue:
        // Generates ax=(?<ax>...) style
        pattern = QRegularExpression::escape(value)
                  + R"(\s*[=:]\s*(?<)" + value + R"(>[-+]?\d+(?:\.\d+)?))";
        break;
    case Separator:
        pattern = R"(\s*)" + QRegularExpression::escape(value) + R"(\s*)";
        break;
    case OptionalGroup:
        pattern = "(?:" + value + ")?";
        break;
    case CustomRegex:
        pattern = value;
        break;
    case Whitespace:
        pattern = R"(\s+)";
        break;
    case Topic:
        // Captures the topic literal text as a named group
        pattern = QString(R"((?<topic>%1))").arg(QRegularExpression::escape(value));
        break;
    }

    if (optional && type != OptionalGroup)
        pattern = "(?:" + pattern + ")?";

    return pattern;
}

QString RegexBlock::displayText() const
{
    switch (type) {
    case Literal:       return QString("Literal(\"%1\")").arg(value);
    case Timestamp:     return "Timestamp";
    case Number:        return value.isEmpty() ? "Number" : QString("Number(%1)").arg(value);
    case KeyValue:      return QString("KeyValue(\"%1\")").arg(value);
    case Separator:     return QString("Separator(\"%1\")").arg(value);
    case OptionalGroup: return QString("Optional(%1)").arg(value);
    case CustomRegex:   return QString("Custom(\"%1\")").arg(value);
    case Whitespace:    return "Whitespace";
    case Topic:         return QString("Topic(\"%1\")").arg(value);
    }
    return "Unknown";
}

// ─── RegexBuilder ─────────────────────────────────────────

void RegexBuilder::addBlock(const RegexBlock &block)
{
    m_blocks.append(block);
}

void RegexBuilder::removeBlock(int index)
{
    if (index >= 0 && index < m_blocks.size())
        m_blocks.removeAt(index);
}

void RegexBuilder::moveBlockUp(int index)
{
    if (index > 0 && index < m_blocks.size())
        m_blocks.swapItemsAt(index, index - 1);
}

void RegexBuilder::moveBlockDown(int index)
{
    if (index >= 0 && index < m_blocks.size() - 1)
        m_blocks.swapItemsAt(index, index + 1);
}

void RegexBuilder::clear()
{
    m_blocks.clear();
}

int RegexBuilder::blockCount() const
{
    return m_blocks.size();
}

RegexBlock RegexBuilder::block(int index) const
{
    return m_blocks.value(index);
}

QString RegexBuilder::buildRegex() const
{
    QString pattern;
    for (const auto &b : m_blocks)
        pattern += b.toRegex();
    return pattern;
}

QStringList RegexBuilder::namedGroups() const
{
    QString pattern = buildRegex();
    QStringList groups;
    QRegularExpression groupRe(R"(\(\?<([a-zA-Z_]\w*)>)");
    auto it = groupRe.globalMatch(pattern);
    while (it.hasNext()) {
        auto match = it.next();
        groups << match.captured(1);
    }
    return groups;
}

// ─── Reverse parser: regex string → blocks ───────────

static QString unescapeRegex(const QString &escaped)
{
    QString result;
    for (int i = 0; i < escaped.size(); ++i) {
        if (escaped[i] == '\\' && i + 1 < escaped.size()) {
            result += escaped[i + 1];
            ++i;
        } else {
            result += escaped[i];
        }
    }
    return result;
}

// Find the matching closing ')' starting from pos (which is right after the opening '(')
static int findMatchingParen(const QString &s, int pos)
{
    int depth = 1;
    while (pos < s.size() && depth > 0) {
        if (s[pos] == '\\' && pos + 1 < s.size()) {
            pos += 2; // skip escaped char
            continue;
        }
        if (s[pos] == '(') depth++;
        else if (s[pos] == ')') {
            depth--;
            if (depth == 0) return pos;
        }
        pos++;
    }
    return -1; // unmatched
}

QVector<RegexBlock> RegexBuilder::parseRegex(const QString &regex)
{
    QVector<RegexBlock> blocks;
    const int len = regex.size();
    int pos = 0;
    QString literalAccum;

    // The number pattern as it appears in regex text
    static const QString numPat = "[-+]?\\d+(?:\\.\\d+)?";

    auto flushLiteral = [&]() {
        if (!literalAccum.isEmpty()) {
            RegexBlock b;
            b.type = RegexBlock::Literal;
            b.value = literalAccum;
            blocks.append(b);
            literalAccum.clear();
        }
    };

    while (pos < len) {
        QStringView rem = QStringView(regex).mid(pos);

        // 1. \s+ → Whitespace
        if (rem.startsWith(u"\\s+")) {
            flushLiteral();
            blocks.append({RegexBlock::Whitespace, {}, false});
            pos += 3;
            continue;
        }

        // 2. Named capture group: (?<NAME>...)
        if (rem.startsWith(u"(?<")) {
            int nameStart = pos + 3;
            int nameEnd = regex.indexOf('>', nameStart);
            if (nameEnd > nameStart) {
                QString name = regex.mid(nameStart, nameEnd - nameStart);
                int contentStart = nameEnd + 1;
                int closeParen = findMatchingParen(regex, contentStart);
                if (closeParen > contentStart) {
                    QString content = regex.mid(contentStart, closeParen - contentStart);
                    flushLiteral();

                    if (name == "timestamp") {
                        blocks.append({RegexBlock::Timestamp, {}, false});
                    } else if (name == "topic") {
                        blocks.append({RegexBlock::Topic, unescapeRegex(content), false});
                    } else {
                        // Named number
                        blocks.append({RegexBlock::Number, name, false});
                    }
                    pos = closeParen + 1;
                    continue;
                }
            }
        }

        // 3. Non-capturing optional group: (?:...)?
        if (rem.startsWith(u"(?:")) {
            int contentStart = pos + 3;
            int closeParen = findMatchingParen(regex, contentStart);
            if (closeParen >= 0 && closeParen + 1 < len && regex[closeParen + 1] == '?') {
                QString content = regex.mid(contentStart, closeParen - contentStart);
                flushLiteral();
                blocks.append({RegexBlock::OptionalGroup, content, false});
                pos = closeParen + 2; // skip )? 
                continue;
            }
        }

        // 4. Anonymous number pattern: [-+]?\d+(?:\.\d+)?
        if (rem.startsWith(QStringView(numPat))) {
            flushLiteral();
            blocks.append({RegexBlock::Number, {}, false});
            pos += numPat.size();
            continue;
        }

        // 5. \s* followed by a single (possibly escaped) char, then \s* → Separator
        {
            static const QRegularExpression sepRe(
                R"(^\\s\*(.|\\.?)\\s\*)");
            auto m = sepRe.match(regex.mid(pos));
            if (m.hasMatch()) {
                flushLiteral();
                QString sepChar = unescapeRegex(m.captured(1));
                blocks.append({RegexBlock::Separator, sepChar, false});
                pos += m.capturedLength();
                continue;
            }
        }

        // 6. Escaped special char → accumulate as literal
        if (regex[pos] == '\\' && pos + 1 < len) {
            QChar next = regex[pos + 1];
            // Regex special chars that QRegularExpression::escape() would produce
            static const QString specials = R"(\.[](){}*+?|^$:=!/-#)";
            if (specials.contains(next)) {
                literalAccum += next;
                pos += 2;
                continue;
            }
        }

        // 7. Regular character → accumulate as literal
        literalAccum += regex[pos];
        pos++;
    }

    flushLiteral();
    return blocks;
}
