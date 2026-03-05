#ifndef PROFILE_H
#define PROFILE_H

#include <QString>
#include <QJsonObject>
#include <QMap>

struct FieldMapping {
    QString target;
    QString unitIn;
    QString unitOut;
};

struct Profile {
    int schemaVersion = 1;
    QString name;
    int skipFirstLines = 0;
    bool caseInsensitive = true;
    bool multiline = false;
    QString regexPattern;
    QMap<QString, FieldMapping> mapping;

    // Serialize / Deserialize
    QJsonObject toJson() const;
    static Profile fromJson(const QJsonObject &obj);

    bool saveToFile(const QString &path) const;
    static Profile loadFromFile(const QString &path);
};

#endif // PROFILE_H
