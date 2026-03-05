#ifndef PARSEDRECORDMODEL_H
#define PARSEDRECORDMODEL_H

#include "ParsedRecord.h"
#include <QAbstractTableModel>
#include <QVector>
#include <QStringList>

class ParsedRecordModel : public QAbstractTableModel {
    Q_OBJECT
public:
    // All possible field identifiers
    enum FieldId {
        FLine = 0,
        FTopic,
        FTimestamp,
        FAx, FAy, FAz,
        FGx, FGy, FGz,
        FLat, FLon, FH,
        FVn, FVe, FVd,
        FStatus,
        FieldIdCount
    };

    explicit ParsedRecordModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = {}) const override;
    int columnCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void setRecords(const QVector<ParsedRecord> &records);
    const QVector<ParsedRecord> &records() const { return m_records; }
    void clear();

    // Statistics
    int matchedCount() const;

private:
    void rebuildVisibleColumns();
    QVariant fieldValue(const ParsedRecord &r, FieldId fid) const;
    static QString fieldHeader(FieldId fid);

    QVector<ParsedRecord> m_records;
    QVector<FieldId> m_visibleColumns;   // only columns with data
};

#endif // PARSEDRECORDMODEL_H
