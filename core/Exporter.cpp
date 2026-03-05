#include "Exporter.h"
#include <QFile>
#include <QTextStream>
#include <cmath>

bool Exporter::exportImuCsv(const QString &path, const QVector<ParsedRecord> &records) const
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);
    out << "t,ax,ay,az,gx,gy,gz,source_line\n";

    for (const auto &r : records) {
        bool hasAcc = !std::isnan(r.ax) || !std::isnan(r.ay) || !std::isnan(r.az);
        bool hasGyro = !std::isnan(r.gx) || !std::isnan(r.gy) || !std::isnan(r.gz);
        if (!hasAcc && !hasGyro)
            continue;
        out << formatDouble(r.timestamp) << ","
            << formatDouble(r.ax) << "," << formatDouble(r.ay) << "," << formatDouble(r.az) << ","
            << formatDouble(r.gx) << "," << formatDouble(r.gy) << "," << formatDouble(r.gz) << ","
            << r.lineNo << "\n";
    }
    return true;
}

bool Exporter::exportGnssCsv(const QString &path, const QVector<ParsedRecord> &records) const
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);
    out << "t,lat,lon,h,vn,ve,vd,status,source_line\n";

    for (const auto &r : records) {
        if (std::isnan(r.lat) && std::isnan(r.lon))
            continue;
        out << formatDouble(r.timestamp) << ","
            << formatDouble(r.lat) << "," << formatDouble(r.lon) << "," << formatDouble(r.h) << ","
            << formatDouble(r.vn) << "," << formatDouble(r.ve) << "," << formatDouble(r.vd) << ","
            << r.status << ","
            << r.lineNo << "\n";
    }
    return true;
}

bool Exporter::exportAllCsv(const QString &path, const QVector<ParsedRecord> &records) const
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    // Scan records to determine which columns have data
    bool hasTopic = false, hasT = false;
    bool hasAx = false, hasAy = false, hasAz = false;
    bool hasGx = false, hasGy = false, hasGz = false;
    bool hasLat = false, hasLon = false, hasH = false;
    bool hasVn = false, hasVe = false, hasVd = false;
    bool hasStatus = false;

    for (const auto &r : records) {
        if (!r.topic.isEmpty())   hasTopic = true;
        if (!std::isnan(r.timestamp)) hasT = true;
        if (!std::isnan(r.ax))  hasAx = true;
        if (!std::isnan(r.ay))  hasAy = true;
        if (!std::isnan(r.az))  hasAz = true;
        if (!std::isnan(r.gx))  hasGx = true;
        if (!std::isnan(r.gy))  hasGy = true;
        if (!std::isnan(r.gz))  hasGz = true;
        if (!std::isnan(r.lat)) hasLat = true;
        if (!std::isnan(r.lon)) hasLon = true;
        if (!std::isnan(r.h))   hasH = true;
        if (!std::isnan(r.vn))  hasVn = true;
        if (!std::isnan(r.ve))  hasVe = true;
        if (!std::isnan(r.vd))  hasVd = true;
        if (!r.status.isEmpty()) hasStatus = true;
    }

    // Build header dynamically
    QStringList header;
    if (hasTopic) header << "topic";
    if (hasT)     header << "t";
    if (hasAx) header << "ax";  if (hasAy) header << "ay";  if (hasAz) header << "az";
    if (hasGx) header << "gx";  if (hasGy) header << "gy";  if (hasGz) header << "gz";
    if (hasLat) header << "lat"; if (hasLon) header << "lon"; if (hasH) header << "h";
    if (hasVn) header << "vn";  if (hasVe) header << "ve";  if (hasVd) header << "vd";
    if (hasStatus) header << "status";

    QTextStream out(&file);
    out << header.join(",") << "\n";

    for (const auto &r : records) {
        QStringList row;
        if (hasTopic) row << r.topic;
        if (hasT)     row << formatDouble(r.timestamp);
        if (hasAx) row << formatDouble(r.ax);  if (hasAy) row << formatDouble(r.ay);  if (hasAz) row << formatDouble(r.az);
        if (hasGx) row << formatDouble(r.gx);  if (hasGy) row << formatDouble(r.gy);  if (hasGz) row << formatDouble(r.gz);
        if (hasLat) row << formatDouble(r.lat); if (hasLon) row << formatDouble(r.lon); if (hasH) row << formatDouble(r.h);
        if (hasVn) row << formatDouble(r.vn);  if (hasVe) row << formatDouble(r.ve);  if (hasVd) row << formatDouble(r.vd);
        if (hasStatus) row << r.status;
        out << row.join(",") << "\n";
    }
    return true;
}

QString Exporter::formatDouble(double v) const
{
    if (std::isnan(v)) return "";
    return QString::number(v, 'g', 10);
}
