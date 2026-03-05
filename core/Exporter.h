#ifndef EXPORTER_H
#define EXPORTER_H

#include "ParsedRecord.h"
#include <QVector>
#include <QString>

class Exporter {
public:
    Exporter() = default;

    bool exportImuCsv(const QString &path, const QVector<ParsedRecord> &records) const;
    bool exportGnssCsv(const QString &path, const QVector<ParsedRecord> &records) const;
    bool exportAllCsv(const QString &path, const QVector<ParsedRecord> &records) const;

private:
    QString formatDouble(double v) const;
};

#endif // EXPORTER_H
