#ifndef LOGPARSERSTUDIOWINDOW_H
#define LOGPARSERSTUDIOWINDOW_H

#include <QMainWindow>
#include "LogReader.h"
#include "LineParser.h"
#include "Normalizer.h"
#include "Exporter.h"
#include "Profile.h"
#include "ParsedRecord.h"
#include <QVector>

class RuleBuilderWidget;
class LogPreviewWidget;
class ParseOutputWidget;
class QLabel;

class LogParserStudioWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit LogParserStudioWindow(QWidget *parent = nullptr);

private slots:
    void onOpenLog();
    void onLoadProfile();
    void onSaveProfile();
    void onExportCsv();
    void onReset();
    void onParse();
    void onRegexChanged(const QString &pattern);

private:
    void setupToolbar();
    void setupCentralWidget();
    void setupStatusBar();
    void applyProfileToUi(const Profile &profile);
    Profile buildProfileFromUi() const;
    void doParse();

    // Widgets
    RuleBuilderWidget  *m_ruleBuilder;
    LogPreviewWidget   *m_logPreview;
    ParseOutputWidget  *m_parseOutput;
    QLabel             *m_statusLabel;

    // Core
    LogReader   m_logReader;
    LineParser  m_lineParser;
    Normalizer  m_normalizer;
    Exporter    m_exporter;

    QVector<ParsedRecord> m_parsedRecords;
};

#endif // LOGPARSERSTUDIOWINDOW_H
