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

    return fieldValue(m_records.at(index.row()), m_visibleColumns.at(index.column()));
}

QVariant ParsedRecordModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal)
        return {};
    if (section >= 0 && section < m_visibleColumns.size())
        return fieldHeader(m_visibleColumns.at(section));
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

    // Line column is always present
    m_visibleColumns.append(FLine);

    // Check which fields have any non-empty data across all records
    bool hasTopic = false, hasTimestamp = false;
    bool hasAx = false, hasAy = false, hasAz = false;
    bool hasGx = false, hasGy = false, hasGz = false;
    bool hasLat = false, hasLon = false, hasH = false;
    bool hasVn = false, hasVe = false, hasVd = false;
    bool hasStatus = false;

    for (const auto &r : m_records) {
        if (!r.topic.isEmpty())    hasTopic = true;
        if (!std::isnan(r.timestamp)) hasTimestamp = true;
        if (!std::isnan(r.ax))     hasAx = true;
        if (!std::isnan(r.ay))     hasAy = true;
        if (!std::isnan(r.az))     hasAz = true;
        if (!std::isnan(r.gx))     hasGx = true;
        if (!std::isnan(r.gy))     hasGy = true;
        if (!std::isnan(r.gz))     hasGz = true;
        if (!std::isnan(r.lat))    hasLat = true;
        if (!std::isnan(r.lon))    hasLon = true;
        if (!std::isnan(r.h))      hasH = true;
        if (!std::isnan(r.vn))     hasVn = true;
        if (!std::isnan(r.ve))     hasVe = true;
        if (!std::isnan(r.vd))     hasVd = true;
        if (!r.status.isEmpty())   hasStatus = true;
    }

    if (hasTopic)     m_visibleColumns.append(FTopic);
    if (hasTimestamp)  m_visibleColumns.append(FTimestamp);
    if (hasAx)        m_visibleColumns.append(FAx);
    if (hasAy)        m_visibleColumns.append(FAy);
    if (hasAz)        m_visibleColumns.append(FAz);
    if (hasGx)        m_visibleColumns.append(FGx);
    if (hasGy)        m_visibleColumns.append(FGy);
    if (hasGz)        m_visibleColumns.append(FGz);
    if (hasLat)       m_visibleColumns.append(FLat);
    if (hasLon)       m_visibleColumns.append(FLon);
    if (hasH)         m_visibleColumns.append(FH);
    if (hasVn)        m_visibleColumns.append(FVn);
    if (hasVe)        m_visibleColumns.append(FVe);
    if (hasVd)        m_visibleColumns.append(FVd);
    if (hasStatus)    m_visibleColumns.append(FStatus);
}

QVariant ParsedRecordModel::fieldValue(const ParsedRecord &r, FieldId fid) const
{
    auto fmtDbl = [](double v) -> QVariant {
        return std::isnan(v) ? QVariant() : QVariant(QString::number(v, 'g', 8));
    };

    switch (fid) {
    case FLine:      return r.lineNo;
    case FTopic:     return r.topic;
    case FTimestamp:  return fmtDbl(r.timestamp);
    case FAx:        return fmtDbl(r.ax);
    case FAy:        return fmtDbl(r.ay);
    case FAz:        return fmtDbl(r.az);
    case FGx:        return fmtDbl(r.gx);
    case FGy:        return fmtDbl(r.gy);
    case FGz:        return fmtDbl(r.gz);
    case FLat:       return fmtDbl(r.lat);
    case FLon:       return fmtDbl(r.lon);
    case FH:         return fmtDbl(r.h);
    case FVn:        return fmtDbl(r.vn);
    case FVe:        return fmtDbl(r.ve);
    case FVd:        return fmtDbl(r.vd);
    case FStatus:    return r.status;
    default:         return {};
    }
}

QString ParsedRecordModel::fieldHeader(FieldId fid)
{
    switch (fid) {
    case FLine:      return QStringLiteral("Line");
    case FTopic:     return QStringLiteral("Topic");
    case FTimestamp:  return QStringLiteral("Timestamp");
    case FAx:        return QStringLiteral("ax");
    case FAy:        return QStringLiteral("ay");
    case FAz:        return QStringLiteral("az");
    case FGx:        return QStringLiteral("gx");
    case FGy:        return QStringLiteral("gy");
    case FGz:        return QStringLiteral("gz");
    case FLat:       return QStringLiteral("lat");
    case FLon:       return QStringLiteral("lon");
    case FH:         return QStringLiteral("h");
    case FVn:        return QStringLiteral("vn");
    case FVe:        return QStringLiteral("ve");
    case FVd:        return QStringLiteral("vd");
    case FStatus:    return QStringLiteral("Status");
    default:         return QStringLiteral("?");
    }
}
