#include "Exporter.h"
#include <QFile>
#include <QTextStream>

bool Exporter::exportCsv(const QString &path, const QVector<ParsedRecord> &records) const
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    // Discover all unique field names, preserving first-seen order
    QStringList columns;
    for (const auto &r : records) {
        for (auto it = r.fields.constBegin(); it != r.fields.constEnd(); ++it) {
            if (!columns.contains(it.key()))
                columns.append(it.key());
        }
    }

    // Put common fields first in a nice order
    static const QStringList preferredOrder = { "topic", "timestamp", "t" };
    QStringList orderedColumns;
    for (const QString &key : preferredOrder) {
        if (columns.contains(key)) {
            orderedColumns.append(key);
            columns.removeAll(key);
        }
    }
    orderedColumns.append(columns);  // remaining fields in discovery order

    QTextStream out(&file);
    out << orderedColumns.join(",") << "\n";

    for (const auto &r : records) {
        QStringList row;
        for (const QString &col : orderedColumns) {
            row << r.fields.value(col);
        }
        out << row.join(",") << "\n";
    }
    return true;
}
