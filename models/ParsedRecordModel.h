#ifndef PARSEDRECORDMODEL_H
#define PARSEDRECORDMODEL_H

#include "ParsedRecord.h"
#include <QAbstractTableModel>
#include <QVector>
#include <QStringList>

class ParsedRecordModel : public QAbstractTableModel {
    Q_OBJECT
public:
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

    // Column names (for export etc.)
    const QStringList &visibleColumns() const { return m_visibleColumns; }

private:
    void rebuildVisibleColumns();

    QVector<ParsedRecord> m_records;
    QStringList m_visibleColumns;   // dynamic column names discovered from data
};

#endif // PARSEDRECORDMODEL_H
