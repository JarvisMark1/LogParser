#include "RuleBuilderWidget.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QSpinBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QInputDialog>
#include "FlowLayout.h"
#include <QMouseEvent>
#include <QPainter>
#include <QStyle>
#include <QToolButton>
#include <QFont>
#include <QScrollArea>

// ═══════════════════════════════════════════════════════
//  PipelineChip implementation
// ═══════════════════════════════════════════════════════

static QColor chipColor(RegexBlock::Type type)
{
    switch (type) {
    case RegexBlock::Literal:       return QColor(70, 130, 180);   // steel blue
    case RegexBlock::Timestamp:     return QColor(60, 179, 113);   // medium sea green
    case RegexBlock::Number:        return QColor(255, 165, 0);    // orange
    case RegexBlock::KeyValue:      return QColor(147, 112, 219);  // medium purple
    case RegexBlock::Separator:     return QColor(178, 34, 34);    // firebrick
    case RegexBlock::OptionalGroup: return QColor(100, 149, 237);  // cornflower
    case RegexBlock::CustomRegex:   return QColor(255, 99, 71);    // tomato
    case RegexBlock::Whitespace:    return QColor(119, 136, 153);  // light slate gray
    case RegexBlock::Topic:         return QColor(0, 128, 128);    // teal
    }
    return QColor(128, 128, 128);
}

PipelineChip::PipelineChip(int index, const RegexBlock &block, QWidget *parent)
    : QWidget(parent), m_index(index), m_block(block)
{
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(8, 4, 4, 4);
    layout->setSpacing(4);

    auto *label = new QLabel(block.displayText());
    label->setStyleSheet("color: white; font-size: 12px; background: transparent; border: none;");
    label->setAttribute(Qt::WA_TransparentForMouseEvents);
    layout->addWidget(label);

    m_removeBtn = new QPushButton("x");
    m_removeBtn->setFixedSize(18, 18);
    m_removeBtn->setStyleSheet(
        "QPushButton { color: white; background: rgba(0,0,0,0.3); border: none; "
        "border-radius: 9px; font-size: 12px; font-weight: bold; } "
        "QPushButton:hover { background: rgba(255,0,0,0.6); }");
    connect(m_removeBtn, &QPushButton::clicked, this, [this]() { emit removeClicked(m_index); });
    layout->addWidget(m_removeBtn);
}

QSize PipelineChip::sizeHint() const
{
    QSize s = QWidget::sizeHint();
    s.setHeight(32);
    return s;
}

void PipelineChip::setSelected(bool sel)
{
    m_selected = sel;
    update();
}

void PipelineChip::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        emit clicked(m_index);
    QWidget::mousePressEvent(event);
}

void PipelineChip::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QColor bg = chipColor(m_block.type);
    if (m_selected) bg = bg.lighter(130);

    p.setBrush(bg);
    p.setPen(m_selected ? QPen(Qt::white, 2) : QPen(bg.darker(120), 1));
    p.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 6, 6);
}

// ═══════════════════════════════════════════════════════
//  RuleBuilderWidget implementation
// ═══════════════════════════════════════════════════════

RuleBuilderWidget::RuleBuilderWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void RuleBuilderWidget::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(4, 4, 4, 4);
    mainLayout->setSpacing(6);

    // ─── Rule Settings Group ───
    auto *settingsGroup = new QGroupBox(tr("Rule Settings"));
    auto *formLayout = new QFormLayout(settingsGroup);

    m_ruleNameEdit = new QLineEdit;
    m_ruleNameEdit->setPlaceholderText(tr("Rule name"));
    formLayout->addRow(tr("Name:"), m_ruleNameEdit);

    m_caseInsensitiveCheck = new QCheckBox(tr("Case Insensitive"));
    m_caseInsensitiveCheck->setChecked(true);
    formLayout->addRow(m_caseInsensitiveCheck);

    m_multilineCheck = new QCheckBox(tr("Multi-line"));
    formLayout->addRow(m_multilineCheck);

    m_skipLinesSpinBox = new QSpinBox;
    m_skipLinesSpinBox->setRange(0, 100000);
    m_skipLinesSpinBox->setValue(0);
    formLayout->addRow(tr("Skip First N Lines:"), m_skipLinesSpinBox);

    mainLayout->addWidget(settingsGroup);

    // ─── Candidate Elements (clickable button grid) ───
    auto *candidateGroup = new QGroupBox(QStringLiteral("Click to Add Element"));
    auto *candidateGrid = new QGridLayout(candidateGroup);
    candidateGrid->setSpacing(4);
    candidateGrid->setContentsMargins(6, 6, 6, 6);

    struct CandidateInfo {
        QString label;
        QString tooltip;
        RegexBlock::Type type;
    };

    const CandidateInfo candidates[] = {
        { QStringLiteral("Literal"),    QStringLiteral("Match exact text"),               RegexBlock::Literal },
        { QStringLiteral("Timestamp"),  QStringLiteral("Match a numeric timestamp"),      RegexBlock::Timestamp },
        { QStringLiteral("Number"),     QStringLiteral("Match a number (int/float)"),     RegexBlock::Number },
        { QStringLiteral("Key=Value"),  QStringLiteral("Match key=value named capture"),  RegexBlock::KeyValue },
        { QStringLiteral("Separator"),  QStringLiteral("Match a separator character"),    RegexBlock::Separator },
        { QStringLiteral("Whitespace"), QStringLiteral("Match whitespace (\\s+)"),        RegexBlock::Whitespace },
        { QStringLiteral("Optional"),   QStringLiteral("Wrap regex in optional group"),   RegexBlock::OptionalGroup },
        { QStringLiteral("Custom"),     QStringLiteral("Enter a custom regex pattern"),   RegexBlock::CustomRegex },
        { QStringLiteral("Topic"),      QStringLiteral("Set topic name for matched lines"), RegexBlock::Topic },
    };

    const int cols = 4;  // 4 buttons per row
    int idx = 0;
    for (const auto &c : candidates) {
        auto *btn = new QPushButton(c.label);
        btn->setToolTip(c.tooltip);
        btn->setFixedHeight(30);
        btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        QColor bg = chipColor(c.type);
        btn->setStyleSheet(
            QString("QPushButton { background: %1; color: white; border: none; "
                    "border-radius: 4px; padding: 4px 6px; font-weight: bold; font-size: 11px; } "
                    "QPushButton:hover { background: %2; } "
                    "QPushButton:pressed { background: %3; }")
                .arg(bg.name(), bg.lighter(120).name(), bg.darker(120).name()));

        RegexBlock::Type type = c.type;
        connect(btn, &QPushButton::clicked, this, [this, type]() { onCandidateClicked(type); });
        candidateGrid->addWidget(btn, idx / cols, idx % cols);
        ++idx;
    }
    mainLayout->addWidget(candidateGroup);

    // ─── Readable Format Line ───
    auto *readableGroup = new QGroupBox(tr("Readable Pattern"));
    auto *readableLayout = new QVBoxLayout(readableGroup);
    readableLayout->setContentsMargins(6, 6, 6, 6);
    m_readableLabel = new QLabel(tr("<i>Click elements above to build pattern…</i>"));
    m_readableLabel->setWordWrap(true);
    m_readableLabel->setTextFormat(Qt::RichText);
    m_readableLabel->setStyleSheet("QLabel { font-size: 13px; padding: 4px; "
                                   "background: #f5f5f5; border: 1px solid #ddd; border-radius: 4px; }");
    m_readableLabel->setMinimumHeight(28);

    auto *readableScroll = new QScrollArea;
    readableScroll->setWidgetResizable(true);
    readableScroll->setWidget(m_readableLabel);
    readableScroll->setFrameShape(QFrame::NoFrame);
    readableLayout->addWidget(readableScroll);
    mainLayout->addWidget(readableGroup, 1);

    // ─── Pipeline Chip Strip ───
    auto *pipelineGroup = new QGroupBox(QStringLiteral("Pipeline"));
    auto *pipeGroupLayout = new QVBoxLayout(pipelineGroup);
    pipeGroupLayout->setContentsMargins(6, 6, 6, 6);
    pipeGroupLayout->setSpacing(4);

    m_pipelineContainer = new QWidget;
    m_pipelineContainer->setStyleSheet("background: #fafafa; border: 1px solid #ccc; border-radius: 4px;");
    m_pipelineContainer->setMinimumHeight(40);
    m_pipelineFlow = new FlowLayout(m_pipelineContainer, 6, 6, 6);

    auto *pipelineScroll = new QScrollArea;
    pipelineScroll->setWidgetResizable(true);
    pipelineScroll->setWidget(m_pipelineContainer);
    pipelineScroll->setFrameShape(QFrame::NoFrame);
    pipeGroupLayout->addWidget(pipelineScroll);

    // Pipeline control buttons
    auto *ctrlRow = new QHBoxLayout;
    m_btnMoveLeft  = new QPushButton(QStringLiteral("<< Move Left"));
    m_btnMoveRight = new QPushButton(QStringLiteral("Move Right >>"));
    m_btnClear     = new QPushButton(tr("Clear All"));
    m_btnMoveLeft->setEnabled(false);
    m_btnMoveRight->setEnabled(false);

    connect(m_btnMoveLeft,  &QPushButton::clicked, this, &RuleBuilderWidget::onMoveLeft);
    connect(m_btnMoveRight, &QPushButton::clicked, this, &RuleBuilderWidget::onMoveRight);
    connect(m_btnClear,     &QPushButton::clicked, this, &RuleBuilderWidget::onClearPipeline);
    ctrlRow->addWidget(m_btnMoveLeft);
    ctrlRow->addWidget(m_btnMoveRight);
    ctrlRow->addStretch();
    ctrlRow->addWidget(m_btnClear);
    pipeGroupLayout->addLayout(ctrlRow);

    mainLayout->addWidget(pipelineGroup, 2);

    // ─── Regex Line ───
    auto *regexGroup = new QGroupBox(tr("Regex Expression"));
    auto *regexLayout = new QVBoxLayout(regexGroup);
    regexLayout->setContentsMargins(6, 6, 6, 6);
    m_regexEdit = new QPlainTextEdit;
    m_regexEdit->setReadOnly(false);
    m_regexEdit->setPlaceholderText(tr("Generated regex (also editable)…"));
    m_regexEdit->setStyleSheet("QPlainTextEdit { font-family: 'Menlo', 'Courier New', monospace; font-size: 12px; }");
    regexLayout->addWidget(m_regexEdit);
    mainLayout->addWidget(regexGroup, 1);

    // ─── Connections ───
    connect(m_ruleNameEdit, &QLineEdit::textChanged, this, &RuleBuilderWidget::configChanged);
    connect(m_caseInsensitiveCheck, &QCheckBox::toggled, this, &RuleBuilderWidget::configChanged);
    connect(m_multilineCheck, &QCheckBox::toggled, this, &RuleBuilderWidget::configChanged);
    connect(m_skipLinesSpinBox, &QSpinBox::valueChanged, this, &RuleBuilderWidget::configChanged);
    connect(m_regexEdit, &QPlainTextEdit::textChanged, this, [this]() {
        QString regex = m_regexEdit->toPlainText();
        // Reverse-parse the regex text into pipeline blocks
        auto blocks = RegexBuilder::parseRegex(regex);
        m_builder.clear();                    // clear existing blocks
        for (const auto &b : blocks)
            m_builder.addBlock(b);
        m_selectedChip = -1;
        rebuildPipelineChips();
        refreshDisplay(false);              // update readable only, keep regex edit as-is
        emit regexChanged(regex);
    });
}

// ─── Candidate click → add block ─────────────────────

void RuleBuilderWidget::onCandidateClicked(RegexBlock::Type type)
{
    RegexBlock block;
    block.type = type;

    // Types that require user input
    bool needsInput = (type == RegexBlock::Literal ||
                       type == RegexBlock::KeyValue ||
                       type == RegexBlock::Separator ||
                       type == RegexBlock::OptionalGroup ||
                       type == RegexBlock::CustomRegex ||
                       type == RegexBlock::Topic);

    if (needsInput) {
        QString title, label;
        switch (type) {
        case RegexBlock::Literal:
            title = tr("Literal Text"); label = tr("Enter exact text to match:"); break;
        case RegexBlock::KeyValue:
            title = tr("Key Name"); label = tr("Enter key name (e.g. ax, gx, lat):"); break;
        case RegexBlock::Separator:
            title = tr("Separator"); label = tr("Enter separator character (e.g. , or ;):"); break;
        case RegexBlock::OptionalGroup:
            title = tr("Optional Group"); label = tr("Enter regex for optional group:"); break;
        case RegexBlock::CustomRegex:
            title = tr("Custom Regex"); label = tr("Enter custom regex pattern:"); break;
        case RegexBlock::Topic:
            title = tr("Topic Name"); label = tr("Enter topic name (e.g. IMU, GNSS):"); break;
        default: break;
        }

        bool ok = false;
        QString value = QInputDialog::getText(this, title, label, QLineEdit::Normal, "", &ok);
        if (!ok || value.isEmpty()) return;
        block.value = value;
    }

    // For Number blocks, optionally ask for a capture group name
    if (type == RegexBlock::Number) {
        bool ok = false;
        QString name = QInputDialog::getText(this,
            tr("Number Name (optional)"),
            tr("Enter capture name (e.g. ax, gy, lat) or leave empty:"),
            QLineEdit::Normal, "", &ok);
        if (!ok) return; // user cancelled
        block.value = name.trimmed(); // empty = anonymous, non-empty = named group
    }

    m_builder.addBlock(block);
    m_selectedChip = -1;
    rebuildPipelineChips();
    refreshDisplay();
}

// ─── Chip interaction ────────────────────────────────

void RuleBuilderWidget::onChipClicked(int index)
{
    m_selectedChip = (m_selectedChip == index) ? -1 : index;

    // Update selection visual on all chips
    for (int i = 0; i < m_pipelineFlow->count(); ++i) {
        auto *item = m_pipelineFlow->itemAt(i);
        if (!item || !item->widget()) continue;
        auto *chip = qobject_cast<PipelineChip*>(item->widget());
        if (chip) chip->setSelected(chip->blockIndex() == m_selectedChip);
    }

    m_btnMoveLeft->setEnabled(m_selectedChip > 0);
    m_btnMoveRight->setEnabled(m_selectedChip >= 0 && m_selectedChip < m_builder.blockCount() - 1);
}

void RuleBuilderWidget::onChipRemove(int index)
{
    m_builder.removeBlock(index);
    m_selectedChip = -1;
    rebuildPipelineChips();
    refreshDisplay();
}

void RuleBuilderWidget::onMoveLeft()
{
    if (m_selectedChip <= 0) return;
    m_builder.moveBlockUp(m_selectedChip);
    m_selectedChip--;
    rebuildPipelineChips();
    refreshDisplay();
    onChipClicked(m_selectedChip);
}

void RuleBuilderWidget::onMoveRight()
{
    if (m_selectedChip < 0 || m_selectedChip >= m_builder.blockCount() - 1) return;
    m_builder.moveBlockDown(m_selectedChip);
    m_selectedChip++;
    rebuildPipelineChips();
    refreshDisplay();
    onChipClicked(m_selectedChip);
}

void RuleBuilderWidget::onClearPipeline()
{
    m_builder.clear();
    m_selectedChip = -1;
    rebuildPipelineChips();
    refreshDisplay();
}

// ─── Rebuild chip strip ──────────────────────────────

void RuleBuilderWidget::rebuildPipelineChips()
{
    // Remove all existing chips
    while (m_pipelineFlow->count() > 0) {
        auto *item = m_pipelineFlow->takeAt(0);
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }

    // Add chips
    for (int i = 0; i < m_builder.blockCount(); ++i) {
        auto *chip = new PipelineChip(i, m_builder.block(i));
        chip->setSelected(i == m_selectedChip);
        connect(chip, &PipelineChip::clicked, this, &RuleBuilderWidget::onChipClicked);
        connect(chip, &PipelineChip::removeClicked, this, &RuleBuilderWidget::onChipRemove);
        m_pipelineFlow->addWidget(chip);
    }

    m_btnMoveLeft->setEnabled(m_selectedChip > 0);
    m_btnMoveRight->setEnabled(m_selectedChip >= 0 && m_selectedChip < m_builder.blockCount() - 1);
}

// ─── Refresh readable + regex lines ──────────────────

QString RuleBuilderWidget::buildReadableText() const
{
    if (m_builder.blockCount() == 0)
        return tr("<i>Click elements above to build pattern…</i>");

    QStringList parts;
    for (int i = 0; i < m_builder.blockCount(); ++i) {
        auto b = m_builder.block(i);
        QColor c = chipColor(b.type);
        QString html = QString("<span style='background:%1; color:white; padding:1px 6px; "
                               "border-radius:3px; font-size:12px;'>%2</span>")
                           .arg(c.name(), b.displayText().toHtmlEscaped());
        parts << html;
    }
    return parts.join(" ");
}

void RuleBuilderWidget::refreshDisplay(bool updateRegexEdit)
{
    // Update readable line
    m_readableLabel->setText(buildReadableText());

    if (updateRegexEdit) {
        // Update regex line
        QString regex = m_builder.buildRegex();
        m_regexEdit->blockSignals(true);
        m_regexEdit->setPlainText(regex);
        m_regexEdit->blockSignals(false);
        emit regexChanged(regex);
    }
}

// ─── Getters / Setters ──────────────────────────────

QString RuleBuilderWidget::ruleName() const { return m_ruleNameEdit->text(); }
bool RuleBuilderWidget::caseInsensitive() const { return m_caseInsensitiveCheck->isChecked(); }
bool RuleBuilderWidget::multiline() const { return m_multilineCheck->isChecked(); }
int RuleBuilderWidget::skipFirstNLines() const { return m_skipLinesSpinBox->value(); }
QString RuleBuilderWidget::regexPattern() const { return m_regexEdit->toPlainText(); }

QString RuleBuilderWidget::topicName() const
{
    for (int i = 0; i < m_builder.blockCount(); ++i) {
        auto b = m_builder.block(i);
        if (b.type == RegexBlock::Topic)
            return b.value;
    }
    return {};
}

void RuleBuilderWidget::setRuleName(const QString &name) { m_ruleNameEdit->setText(name); }
void RuleBuilderWidget::setCaseInsensitive(bool v) { m_caseInsensitiveCheck->setChecked(v); }
void RuleBuilderWidget::setMultiline(bool v) { m_multilineCheck->setChecked(v); }
void RuleBuilderWidget::setSkipFirstNLines(int n) { m_skipLinesSpinBox->setValue(n); }
void RuleBuilderWidget::setRegexPattern(const QString &pattern) {
    m_regexEdit->setPlainText(pattern);
}
