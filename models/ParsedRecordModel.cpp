#include "ParsedRecordModel.h"
#include <cmath>

ParsedRecordModel::ParsedRecordModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int ParsedRecordModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return m_records.size();
}

int ParsedRecordModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return m_visibleColumns.size();
}

QVariant ParsedRecordModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || role != Qt::DisplayRole)
        return {};
    if (index.row() >= m_records.size() || index.column() >= m_visibleColumns.size())
        return {};

    const auto &rec = m_records.at(index.row());
    const QString &col = m_visibleColumns.at(index.column());

    if (col == "__line__")
        return rec.lineNo;

    return rec.fields.value(col);
}

QVariant ParsedRecordModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal)
        return {};
    if (section >= 0 && section < m_visibleColumns.size()) {
        const QString &col = m_visibleColumns.at(section);
        if (col == "__line__") return QStringLiteral("Line");
        return col;
    }
    return {};
}

void ParsedRecordModel::setRecords(const QVector<ParsedRecord> &records)
{
    beginResetModel();
    m_records = records;
    rebuildVisibleColumns();
    endResetModel();
}

void ParsedRecordModel::clear()
{
    beginResetModel();
    m_records.clear();
    m_visibleColumns.clear();
    endResetModel();
}

int ParsedRecordModel::matchedCount() const
{
    return m_records.size();
}

// ─── Determine which columns have data ───────────────

void ParsedRecordModel::rebuildVisibleColumns()
{
    m_visibleColumns.clear();

    // Line column is always first
    m_visibleColumns.append("__line__");

    // Collect all unique field names across all records, preserving first-seen order
    QStringList allKeys;
    for (const auto &r : m_records) {
        for (auto it = r.fields.constBegin(); it != r.fields.constEnd(); ++it) {
            if (!allKeys.contains(it.key()))
                allKeys.append(it.key());
        }
    }

    // Put common fields first in a nice order, then the rest
    static const QStringList preferredOrder = {
        "topic", "timestamp", "t"
    };
    for (const QString &key : preferredOrder) {
        if (allKeys.contains(key)) {
            m_visibleColumns.append(key);
            allKeys.removeAll(key);
        }
    }

    // Append remaining fields in discovery order
    for (const QString &key : allKeys) {
        m_visibleColumns.append(key);
    }
}
