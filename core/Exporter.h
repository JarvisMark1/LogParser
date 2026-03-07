#ifndef EXPORTER_H
#define EXPORTER_H

#include "ParsedRecord.h"
#include <QVector>
#include <QString>

class Exporter {
public:
    Exporter() = default;

    // Export all parsed records to CSV with dynamic columns
    bool exportCsv(const QString &path, const QVector<ParsedRecord> &records) const;

    // Legacy compatibility wrappers (both call exportCsv now)
    bool exportAllCsv(const QString &path, const QVector<ParsedRecord> &records) const { return exportCsv(path, records); }
};

#endif // EXPORTER_H
