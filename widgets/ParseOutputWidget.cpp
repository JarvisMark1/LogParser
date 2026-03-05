#include "ParseOutputWidget.h"
#include "Profile.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QTableView>
#include <QHeaderView>
#include <QLabel>
#include <QTabWidget>
#include <QTreeWidget>
#include <QGroupBox>

ParseOutputWidget::ParseOutputWidget(QWidget *parent)
    : QWidget(parent)
    , m_model(new ParsedRecordModel(this))
{
    setupUi();
}

void ParseOutputWidget::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);

    m_tabWidget = new QTabWidget;

    // ─── Tab 1: Parsed Table ───
    auto *tableWidget = new QWidget;
    auto *tableLayout = new QVBoxLayout(tableWidget);
    tableLayout->setContentsMargins(0, 0, 0, 0);

    m_tableView = new QTableView;
    m_tableView->setModel(m_model);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    m_tableView->verticalHeader()->setDefaultSectionSize(22);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableLayout->addWidget(m_tableView);

    m_tabWidget->addTab(tableWidget, tr("Parsed Table"));

    // ─── Tab 2: Field Mapping ───
    m_mappingTree = new QTreeWidget;
    m_mappingTree->setHeaderLabels({tr("Source Field"), tr("Target Channel"), tr("Input Unit"), tr("Output Unit")});
    m_mappingTree->setRootIsDecorated(false);
    m_tabWidget->addTab(m_mappingTree, tr("Field Mapping"));

    // ─── Tab 3: Statistics ───
    auto *statsWidget = new QWidget;
    auto *statsLayout = new QFormLayout(statsWidget);

    m_lblMatched   = new QLabel("0");
    m_lblFailed    = new QLabel("0");
    m_lblRate      = new QLabel("0%");
    statsLayout->addRow(tr("Matched Lines:"),   m_lblMatched);
    statsLayout->addRow(tr("Parse Failures:"),   m_lblFailed);
    statsLayout->addRow(tr("Match Rate:"),       m_lblRate);

    m_tabWidget->addTab(statsWidget, tr("Statistics"));

    layout->addWidget(m_tabWidget);
}

void ParseOutputWidget::updateStatistics(int totalLines, int matchedLines)
{
    int failed = totalLines - matchedLines;
    double rate = totalLines > 0 ? 100.0 * matchedLines / totalLines : 0.0;

    m_lblMatched->setText(QString::number(matchedLines));
    m_lblFailed->setText(QString::number(failed));
    m_lblRate->setText(QString("%1%").arg(rate, 0, 'f', 1));
}

void ParseOutputWidget::setFieldMapping(const QMap<QString, FieldMapping> &mapping)
{
    m_mappingTree->clear();
    for (auto it = mapping.cbegin(); it != mapping.cend(); ++it) {
        auto *item = new QTreeWidgetItem;
        item->setText(0, it.key());
        item->setText(1, it.value().target);
        item->setText(2, it.value().unitIn);
        item->setText(3, it.value().unitOut);
        m_mappingTree->addTopLevelItem(item);
    }
}
