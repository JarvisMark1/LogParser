#include "Normalizer.h"
#include <QtMath>
#include <cmath>

void Normalizer::setMapping(const QMap<QString, FieldMapping> &mapping)
{
    m_mapping = mapping;
}

void Normalizer::normalize(QVector<ParsedRecord> &records) const
{
    for (auto &rec : records) {
        // Iterate over all fields in the record and apply conversions
        for (auto it = rec.fields.begin(); it != rec.fields.end(); ++it) {
            auto mappingIt = m_mapping.find(it.key());
            if (mappingIt == m_mapping.end() || mappingIt->unitOut.isEmpty())
                continue;

            bool ok = false;
            double value = it->toDouble(&ok);
            if (!ok) continue;

            double converted = convert(value, mappingIt->unitIn, mappingIt->unitOut);
            *it = QString::number(converted, 'g', 10);
        }
    }
}

double Normalizer::convert(double value, const QString &unitIn, const QString &unitOut) const
{
    // deg/s → rad/s
    if (unitIn == "deg/s" && unitOut == "rad/s")
        return qDegreesToRadians(value);
    // rad/s → deg/s
    if (unitIn == "rad/s" && unitOut == "deg/s")
        return qRadiansToDegrees(value);
    // g → m/s^2
    if (unitIn == "g" && unitOut == "m/s^2")
        return value * 9.80665;
    // m/s^2 → g
    if (unitIn == "m/s^2" && unitOut == "g")
        return value / 9.80665;
    // No conversion
    return value;
}
