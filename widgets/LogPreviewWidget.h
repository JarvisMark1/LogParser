#ifndef LOGPREVIEWWIDGET_H
#define LOGPREVIEWWIDGET_H

#include <QWidget>
#include <QStringList>

class QPlainTextEdit;
class QLineEdit;
class QPushButton;
class QCheckBox;
class QLabel;

class LogPreviewWidget : public QWidget {
    Q_OBJECT
public:
    explicit LogPreviewWidget(QWidget *parent = nullptr);

    void setLogLines(const QStringList &lines);
    void highlightMatches(const QString &regexPattern, bool caseInsensitive);
    void clearHighlights();

signals:
    void searchRequested(const QString &text);

private slots:
    void onFindNext();
    void onShowMatchesToggled(bool checked);

private:
    void setupUi();
    void rebuildDisplay();
    void applyHighlights();
    void highlightAllVisibleLines();

    QPlainTextEdit *m_textEdit;
    QLineEdit      *m_searchEdit;
    QPushButton    *m_findNextBtn;
    QCheckBox      *m_showMatchesOnly;
    QLabel         *m_lineCountLabel;

    QStringList     m_allLines;
    QVector<int>    m_matchedLineIndices;
    QString         m_lastRegex;
    bool            m_lastCaseInsensitive = true;
    int             m_lastSearchPos = 0;
};

#endif // LOGPREVIEWWIDGET_H
