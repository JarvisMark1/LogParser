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
        auto applyField = [&](const QString &fieldName, double &value) {
            if (std::isnan(value)) return;
            auto it = m_mapping.find(fieldName);
            if (it != m_mapping.end() && !it->unitOut.isEmpty()) {
                value = convert(value, it->unitIn, it->unitOut);
            }
        };

        applyField("ax", rec.ax);
        applyField("ay", rec.ay);
        applyField("az", rec.az);
        applyField("gx", rec.gx);
        applyField("gy", rec.gy);
        applyField("gz", rec.gz);
        applyField("lat", rec.lat);
        applyField("lon", rec.lon);
        applyField("h", rec.h);
        applyField("vn", rec.vn);
        applyField("ve", rec.ve);
        applyField("vd", rec.vd);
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
