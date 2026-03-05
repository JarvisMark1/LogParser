#include "LogParserStudioWindow.h"
#include "RuleBuilderWidget.h"
#include "LogPreviewWidget.h"
#include "ParseOutputWidget.h"

#include <QToolBar>
#include <QAction>
#include <QSplitter>
#include <QFileDialog>
#include <QMessageBox>
#include <QStatusBar>
#include <QLabel>
#include <QApplication>
#include <cmath>

LogParserStudioWindow::LogParserStudioWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("Log Parser Studio"));
    resize(1400, 800);

    setupToolbar();
    setupCentralWidget();
    setupStatusBar();
}

// ─── Toolbar ───────────────────────────────────────────

void LogParserStudioWindow::setupToolbar()
{
    auto *toolbar = addToolBar(tr("Main"));
    toolbar->setMovable(false);
    toolbar->setIconSize(QSize(20, 20));

    auto *actOpen = toolbar->addAction(tr("Open Log"));
    connect(actOpen, &QAction::triggered, this, &LogParserStudioWindow::onOpenLog);

    toolbar->addSeparator();

    auto *actLoad = toolbar->addAction(tr("Load Profile"));
    connect(actLoad, &QAction::triggered, this, &LogParserStudioWindow::onLoadProfile);

    auto *actSave = toolbar->addAction(tr("Save Profile"));
    connect(actSave, &QAction::triggered, this, &LogParserStudioWindow::onSaveProfile);

    toolbar->addSeparator();

    auto *actParse = toolbar->addAction(tr("Parse"));
    connect(actParse, &QAction::triggered, this, &LogParserStudioWindow::onParse);

    auto *actExport = toolbar->addAction(tr("Export CSV"));
    connect(actExport, &QAction::triggered, this, &LogParserStudioWindow::onExportCsv);

    toolbar->addSeparator();

    auto *actReset = toolbar->addAction(tr("Reset"));
    connect(actReset, &QAction::triggered, this, &LogParserStudioWindow::onReset);
}

// ─── Central Widget ────────────────────────────────────

void LogParserStudioWindow::setupCentralWidget()
{
    m_ruleBuilder = new RuleBuilderWidget;
    m_logPreview  = new LogPreviewWidget;
    m_parseOutput = new ParseOutputWidget;

    // Three-panel splitter
    auto *splitter = new QSplitter(Qt::Horizontal, this);
    splitter->addWidget(m_ruleBuilder);
    splitter->addWidget(m_logPreview);
    splitter->addWidget(m_parseOutput);
    splitter->setStretchFactor(0, 1);  // Rule Builder
    splitter->setStretchFactor(1, 2);  // Log Preview
    splitter->setStretchFactor(2, 2);  // Parse Output
    splitter->setChildrenCollapsible(false);
    splitter->setHandleWidth(5);
    // Set initial sizes: rule builder ~300px, log preview and parse output share rest
    splitter->setSizes({300, 550, 550});

    setCentralWidget(splitter);

    // Connect signals
    connect(m_ruleBuilder, &RuleBuilderWidget::regexChanged,
            this, &LogParserStudioWindow::onRegexChanged);
}

// ─── Status Bar ────────────────────────────────────────

void LogParserStudioWindow::setupStatusBar()
{
    m_statusLabel = new QLabel(tr("Ready"));
    statusBar()->addWidget(m_statusLabel, 1);
}

// ─── Slots ─────────────────────────────────────────────

void LogParserStudioWindow::onOpenLog()
{
    QString path = QFileDialog::getOpenFileName(
        this, tr("Open Log File"), QString(),
        tr("Log Files (*.log *.txt *.csv);;All Files (*)"));

    if (path.isEmpty()) return;

    if (!m_logReader.open(path)) {
        QMessageBox::warning(this, tr("Error"),
                             tr("Failed to open file: %1").arg(path));
        return;
    }

    m_logPreview->setLogLines(m_logReader.lines());
    m_statusLabel->setText(tr("Loaded: %1 (%2 lines, %3)")
                               .arg(path)
                               .arg(m_logReader.lineCount())
                               .arg(m_logReader.detectedEncoding()));

    // Auto-parse if regex is set
    if (!m_ruleBuilder->regexPattern().isEmpty())
        doParse();
}

void LogParserStudioWindow::onLoadProfile()
{
    QString path = QFileDialog::getOpenFileName(
        this, tr("Load Profile"), QString(),
        tr("JSON Files (*.json);;All Files (*)"));

    if (path.isEmpty()) return;

    Profile profile = Profile::loadFromFile(path);
    if (profile.name.isEmpty() && profile.regexPattern.isEmpty()) {
        QMessageBox::warning(this, tr("Error"), tr("Invalid profile file."));
        return;
    }

    applyProfileToUi(profile);
    m_statusLabel->setText(tr("Profile loaded: %1").arg(profile.name));
}

void LogParserStudioWindow::onSaveProfile()
{
    QString path = QFileDialog::getSaveFileName(
        this, tr("Save Profile"), QString(),
        tr("JSON Files (*.json);;All Files (*)"));

    if (path.isEmpty()) return;

    Profile profile = buildProfileFromUi();
    if (!profile.saveToFile(path)) {
        QMessageBox::warning(this, tr("Error"), tr("Failed to save profile."));
        return;
    }
    m_statusLabel->setText(tr("Profile saved: %1").arg(path));
}

void LogParserStudioWindow::onExportCsv()
{
    if (m_parsedRecords.isEmpty()) {
        QMessageBox::information(this, tr("Export"), tr("No parsed data to export. Run Parse first."));
        return;
    }

    QString dir = QFileDialog::getExistingDirectory(this, tr("Select Export Directory"));
    if (dir.isEmpty()) return;

    int imuExported = 0, gnssExported = 0;

    // Count IMU and GNSS records
    for (const auto &r : m_parsedRecords) {
        bool hasAcc = !std::isnan(r.ax) || !std::isnan(r.ay) || !std::isnan(r.az);
        bool hasGyro = !std::isnan(r.gx) || !std::isnan(r.gy) || !std::isnan(r.gz);
        bool hasGnss = !std::isnan(r.lat) || !std::isnan(r.lon);
        if (hasAcc || hasGyro) imuExported++;
        if (hasGnss) gnssExported++;
    }

    // Export IMU
    if (imuExported > 0) {
        QString imuPath = dir + "/imu.csv";
        m_exporter.exportImuCsv(imuPath, m_parsedRecords);
    }

    // Export GNSS
    if (gnssExported > 0) {
        QString gnssPath = dir + "/gnss.csv";
        m_exporter.exportGnssCsv(gnssPath, m_parsedRecords);
    }

    // Export all
    QString allPath = dir + "/all_parsed.csv";
    m_exporter.exportAllCsv(allPath, m_parsedRecords);

    m_statusLabel->setText(tr("Exported to %1 (IMU: %2, GNSS: %3)")
                               .arg(dir)
                               .arg(imuExported)
                               .arg(gnssExported));
}

void LogParserStudioWindow::onReset()
{
    m_ruleBuilder->setRuleName("");
    m_ruleBuilder->setRegexPattern("");
    m_ruleBuilder->setSkipFirstNLines(0);
    m_ruleBuilder->setCaseInsensitive(true);
    m_ruleBuilder->setMultiline(false);

    m_parseOutput->model()->clear();
    m_parseOutput->updateStatistics(0, 0);
    m_parsedRecords.clear();

    m_statusLabel->setText(tr("Reset."));
}

void LogParserStudioWindow::onParse()
{
    if (m_logReader.lineCount() == 0) {
        QMessageBox::information(this, tr("Parse"), tr("No log file loaded."));
        return;
    }

    QString pattern = m_ruleBuilder->regexPattern();
    if (pattern.isEmpty()) {
        QMessageBox::information(this, tr("Parse"), tr("No regex pattern specified."));
        return;
    }

    doParse();
}

void LogParserStudioWindow::onRegexChanged(const QString &pattern)
{
    // Live highlight in log preview
    if (m_logReader.lineCount() > 0) {
        m_logPreview->highlightMatches(pattern, m_ruleBuilder->caseInsensitive());
    }
}

// ─── Internal ──────────────────────────────────────────

void LogParserStudioWindow::doParse()
{
    QApplication::setOverrideCursor(Qt::WaitCursor);

    QString pattern = m_ruleBuilder->regexPattern();
    int skipN = m_ruleBuilder->skipFirstNLines();

    m_lineParser.setPattern(pattern,
                            m_ruleBuilder->caseInsensitive(),
                            m_ruleBuilder->multiline());

    if (!m_lineParser.isValid()) {
        QApplication::restoreOverrideCursor();
        QMessageBox::warning(this, tr("Regex Error"), m_lineParser.errorString());
        return;
    }

    m_parsedRecords = m_lineParser.parseAll(m_logReader.lines(), skipN);

    // Apply normalization from current profile mapping
    Profile p = buildProfileFromUi();
    if (!p.mapping.isEmpty()) {
        m_normalizer.setMapping(p.mapping);
        m_normalizer.normalize(m_parsedRecords);
    }

    m_parseOutput->model()->setRecords(m_parsedRecords);

    int totalEffective = m_logReader.lineCount() - skipN;
    m_parseOutput->updateStatistics(totalEffective, m_parsedRecords.size());

    // Highlight matches in preview
    m_logPreview->highlightMatches(pattern, m_ruleBuilder->caseInsensitive());

    m_statusLabel->setText(tr("Parsed: %1 / %2 lines matched")
                               .arg(m_parsedRecords.size())
                               .arg(totalEffective));

    QApplication::restoreOverrideCursor();
}

void LogParserStudioWindow::applyProfileToUi(const Profile &profile)
{
    m_ruleBuilder->setRuleName(profile.name);
    m_ruleBuilder->setCaseInsensitive(profile.caseInsensitive);
    m_ruleBuilder->setMultiline(profile.multiline);
    m_ruleBuilder->setSkipFirstNLines(profile.skipFirstLines);
    m_ruleBuilder->setRegexPattern(profile.regexPattern);
    m_parseOutput->setFieldMapping(profile.mapping);
}

Profile LogParserStudioWindow::buildProfileFromUi() const
{
    Profile p;
    p.name = m_ruleBuilder->ruleName();
    p.caseInsensitive = m_ruleBuilder->caseInsensitive();
    p.multiline = m_ruleBuilder->multiline();
    p.skipFirstLines = m_ruleBuilder->skipFirstNLines();
    p.regexPattern = m_ruleBuilder->regexPattern();
    // mapping comes from profile load, not currently edited in UI
    return p;
}
