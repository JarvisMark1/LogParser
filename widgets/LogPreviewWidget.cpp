#include "LogPreviewWidget.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPlainTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QTextCharFormat>
#include <QTextCursor>
#include <QRegularExpression>
#include <QScrollBar>
#include <QTextBlock>

LogPreviewWidget::LogPreviewWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void LogPreviewWidget::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);

    // Search row
    auto *searchRow = new QHBoxLayout;
    m_showMatchesOnly = new QCheckBox(tr("Show matches only"));
    searchRow->addWidget(m_showMatchesOnly);
    searchRow->addStretch();

    m_searchEdit = new QLineEdit;
    m_searchEdit->setPlaceholderText(tr("Search…"));
    m_searchEdit->setMaximumWidth(200);
    searchRow->addWidget(m_searchEdit);

    m_findNextBtn = new QPushButton(tr("Find Next"));
    connect(m_findNextBtn, &QPushButton::clicked, this, &LogPreviewWidget::onFindNext);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &LogPreviewWidget::onFindNext);
    connect(m_showMatchesOnly, &QCheckBox::toggled, this, &LogPreviewWidget::onShowMatchesToggled);
    searchRow->addWidget(m_findNextBtn);

    layout->addLayout(searchRow);

    // Text viewer
    m_textEdit = new QPlainTextEdit;
    m_textEdit->setReadOnly(true);
    m_textEdit->setLineWrapMode(QPlainTextEdit::NoWrap);
    QFont monoFont("Courier");
    monoFont.setStyleHint(QFont::Monospace);
    monoFont.setPointSize(10);
    m_textEdit->setFont(monoFont);
    layout->addWidget(m_textEdit, 1);

    // Line count
    m_lineCountLabel = new QLabel(tr("Lines: 0"));
    layout->addWidget(m_lineCountLabel);
}

void LogPreviewWidget::setLogLines(const QStringList &lines)
{
    m_allLines = lines;
    m_matchedLineIndices.clear();
    m_lastRegex.clear();
    m_lastCaseInsensitive = true;
    rebuildDisplay();
}

void LogPreviewWidget::rebuildDisplay()
{
    m_textEdit->clear();
    m_lastSearchPos = 0;

    bool matchOnly = m_showMatchesOnly->isChecked();

    if (matchOnly && !m_matchedLineIndices.isEmpty()) {
        // Show only matched lines
        QString text;
        text.reserve(m_matchedLineIndices.size() * 80);
        for (int idx : m_matchedLineIndices) {
            text += QString("%1: %2\n").arg(idx + 1, 6).arg(m_allLines.at(idx));
        }
        m_textEdit->setPlainText(text);
        m_lineCountLabel->setText(tr("Lines: %1 (showing %2 matched)")
                                      .arg(m_allLines.size())
                                      .arg(m_matchedLineIndices.size()));
        // Highlight all visible lines
        highlightAllVisibleLines();
    } else {
        // Show all lines
        QString text;
        text.reserve(m_allLines.size() * 80);
        for (int i = 0; i < m_allLines.size(); ++i) {
            text += QString("%1: %2\n").arg(i + 1, 6).arg(m_allLines.at(i));
        }
        m_textEdit->setPlainText(text);
        m_lineCountLabel->setText(tr("Lines: %1").arg(m_allLines.size()));
        // Re-apply highlights if we have a regex
        if (!m_lastRegex.isEmpty())
            applyHighlights();
    }
}

void LogPreviewWidget::highlightMatches(const QString &regexPattern, bool caseInsensitive)
{
    m_lastRegex = regexPattern;
    m_lastCaseInsensitive = caseInsensitive;
    m_matchedLineIndices.clear();

    if (regexPattern.isEmpty()) {
        rebuildDisplay();
        return;
    }

    QRegularExpression::PatternOptions opts;
    if (caseInsensitive)
        opts |= QRegularExpression::CaseInsensitiveOption;
    QRegularExpression re(regexPattern, opts);
    if (!re.isValid()) return;

    // Find matched line indices
    for (int i = 0; i < m_allLines.size(); ++i) {
        if (re.match(m_allLines.at(i)).hasMatch())
            m_matchedLineIndices.append(i);
    }

    rebuildDisplay();
}

void LogPreviewWidget::applyHighlights()
{
    if (m_lastRegex.isEmpty()) return;

    QRegularExpression::PatternOptions opts;
    if (m_lastCaseInsensitive)
        opts |= QRegularExpression::CaseInsensitiveOption;
    QRegularExpression re(m_lastRegex, opts);
    if (!re.isValid()) return;

    QTextCharFormat fmt;
    fmt.setBackground(QColor(255, 255, 0, 100));

    QTextCursor cursor(m_textEdit->document());
    cursor.beginEditBlock();

    // Iterate block by block (each block = one line in the text edit)
    QTextBlock block = m_textEdit->document()->begin();
    while (block.isValid()) {
        QString line = block.text();
        // Extract log part after "NNNNNN: "
        int colonPos = line.indexOf(':');
        QString logPart = colonPos >= 0 ? line.mid(colonPos + 2) : line;

        if (re.match(logPart).hasMatch()) {
            cursor.setPosition(block.position());
            cursor.setPosition(block.position() + block.length() - 1, QTextCursor::KeepAnchor);
            cursor.setCharFormat(fmt);
        }
        block = block.next();
    }

    cursor.endEditBlock();
}

void LogPreviewWidget::highlightAllVisibleLines()
{
    // In "show matches only" mode, highlight every visible line
    QTextCharFormat fmt;
    fmt.setBackground(QColor(255, 255, 0, 100));

    QTextCursor cursor(m_textEdit->document());
    cursor.beginEditBlock();

    QTextBlock block = m_textEdit->document()->begin();
    while (block.isValid()) {
        cursor.setPosition(block.position());
        cursor.setPosition(block.position() + block.length() - 1, QTextCursor::KeepAnchor);
        cursor.setCharFormat(fmt);
        block = block.next();
    }

    cursor.endEditBlock();
}

void LogPreviewWidget::clearHighlights()
{
    QTextCharFormat defaultFmt;
    QTextCursor cursor(m_textEdit->document());
    cursor.select(QTextCursor::Document);
    cursor.setCharFormat(defaultFmt);
}

void LogPreviewWidget::onShowMatchesToggled(bool)
{
    rebuildDisplay();
}

void LogPreviewWidget::onFindNext()
{
    QString searchText = m_searchEdit->text();
    if (searchText.isEmpty())
        return;

    QTextDocument *doc = m_textEdit->document();
    QTextCursor cursor = doc->find(searchText, m_lastSearchPos);

    if (cursor.isNull()) {
        // Wrap around
        cursor = doc->find(searchText, 0);
    }

    if (!cursor.isNull()) {
        m_textEdit->setTextCursor(cursor);
        m_textEdit->ensureCursorVisible();
        m_lastSearchPos = cursor.position();
    }
}
