#ifndef NORMALIZER_H
#define NORMALIZER_H

#include "ParsedRecord.h"
#include "Profile.h"
#include <QVector>

class Normalizer {
public:
    Normalizer() = default;

    void setMapping(const QMap<QString, FieldMapping> &mapping);

    // Apply unit conversions in-place
    void normalize(QVector<ParsedRecord> &records) const;

private:
    double convert(double value, const QString &unitIn, const QString &unitOut) const;

    QMap<QString, FieldMapping> m_mapping;
};

#endif // NORMALIZER_H
