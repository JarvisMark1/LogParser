#ifndef RULEBUILDERWIDGET_H
#define RULEBUILDERWIDGET_H

#include <QWidget>
#include "RegexBuilder.h"

class QLineEdit;
class QComboBox;
class QCheckBox;
class QSpinBox;
class QPlainTextEdit;
class QPushButton;
class QLabel;
class FlowLayout;

// ─── A clickable "chip" representing one block in the pipeline ───
class PipelineChip : public QWidget {
    Q_OBJECT
public:
    explicit PipelineChip(int index, const RegexBlock &block, QWidget *parent = nullptr);
    void setSelected(bool sel);
    bool isSelected() const { return m_selected; }
    int blockIndex() const { return m_index; }
    QSize sizeHint() const override;

signals:
    void clicked(int index);
    void removeClicked(int index);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    int m_index;
    RegexBlock m_block;
    bool m_selected = false;
    QPushButton *m_removeBtn;
};

// ─── Main Widget ─────────────────────────────────────
class RuleBuilderWidget : public QWidget {
    Q_OBJECT
public:
    explicit RuleBuilderWidget(QWidget *parent = nullptr);

    QString ruleName() const;
    bool caseInsensitive() const;
    bool multiline() const;
    int skipFirstNLines() const;
    QString regexPattern() const;
    QString topicName() const;

    void setRuleName(const QString &name);
    void setCaseInsensitive(bool v);
    void setMultiline(bool v);
    void setSkipFirstNLines(int n);
    void setRegexPattern(const QString &pattern);

    const RegexBuilder &regexBuilder() const { return m_builder; }

signals:
    void regexChanged(const QString &pattern);
    void configChanged();

private slots:
    void onCandidateClicked(RegexBlock::Type type);
    void onChipClicked(int index);
    void onChipRemove(int index);
    void onMoveLeft();
    void onMoveRight();
    void onClearPipeline();
    void refreshDisplay(bool updateRegexEdit = true);

private:
    void setupUi();
    void rebuildPipelineChips();
    QString buildReadableText() const;

    // Rule settings
    QLineEdit    *m_ruleNameEdit;
    QCheckBox    *m_caseInsensitiveCheck;
    QCheckBox    *m_multilineCheck;
    QSpinBox     *m_skipLinesSpinBox;

    // Pipeline display
    QLabel       *m_readableLabel;       // human-readable format line
    QWidget      *m_pipelineContainer;
    FlowLayout   *m_pipelineFlow;
    QPlainTextEdit *m_regexEdit;         // regex line (editable)

    // Pipeline controls
    QPushButton  *m_btnMoveLeft;
    QPushButton  *m_btnMoveRight;
    QPushButton  *m_btnClear;

    RegexBuilder m_builder;
    int m_selectedChip = -1;
};

#endif // RULEBUILDERWIDGET_H
