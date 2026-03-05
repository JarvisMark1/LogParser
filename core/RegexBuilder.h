#ifndef REGEXBUILDER_H
#define REGEXBUILDER_H

#include <QString>
#include <QStringList>
#include <QVector>

// Represents a single building block in the regex pipeline
struct RegexBlock {
    enum Type {
        Literal,
        Timestamp,
        Number,
        KeyValue,
        Separator,
        OptionalGroup,
        CustomRegex,
        Whitespace,
        Topic
    };

    Type type = Literal;
    QString value;       // For Literal: the text; KeyValue: the key name; Separator: the char; Custom: raw regex
    bool optional = false;

    QString toRegex() const;
    QString displayText() const;
};

class RegexBuilder {
public:
    RegexBuilder() = default;

    void addBlock(const RegexBlock &block);
    void removeBlock(int index);
    void moveBlockUp(int index);
    void moveBlockDown(int index);
    void clear();

    int blockCount() const;
    RegexBlock block(int index) const;

    QString buildRegex() const;
    QStringList namedGroups() const;

    // Reverse-parse a regex string back into blocks
    static QVector<RegexBlock> parseRegex(const QString &regex);

    const QVector<RegexBlock> &blocks() const { return m_blocks; }

private:
    QVector<RegexBlock> m_blocks;
};

#endif // REGEXBUILDER_H
