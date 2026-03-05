#ifndef PARSEDRECORD_H
#define PARSEDRECORD_H

#include <QString>
#include <cmath>

struct ParsedRecord {
    int lineNo = -1;
    QString rawLine;
    QString topic;       // "IMU", "GNSS", "ACC", "GYRO", etc.
    double timestamp = std::nan("");

    // IMU fields
    double ax = std::nan("");
    double ay = std::nan("");
    double az = std::nan("");
    double gx = std::nan("");
    double gy = std::nan("");
    double gz = std::nan("");

    // GNSS fields
    double lat = std::nan("");
    double lon = std::nan("");
    double h   = std::nan("");
    double vn  = std::nan("");
    double ve  = std::nan("");
    double vd  = std::nan("");

    QString status;

    bool isValid() const { return lineNo >= 0; }
};

#endif // PARSEDRECORD_H
