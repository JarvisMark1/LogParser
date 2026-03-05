#include "Profile.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QFile>

QJsonObject Profile::toJson() const
{
    QJsonObject obj;
    obj["schema_version"] = schemaVersion;
    obj["name"] = name;
    obj["skip_first_lines"] = skipFirstLines;

    QJsonObject flags;
    flags["case_insensitive"] = caseInsensitive;
    flags["multiline"] = multiline;
    obj["regex_flags"] = flags;

    QJsonObject regex;
    regex["pattern"] = regexPattern;
    obj["regex"] = regex;

    QJsonObject mapObj;
    for (auto it = mapping.cbegin(); it != mapping.cend(); ++it) {
        QJsonObject entry;
        entry["target"] = it.value().target;
        entry["unit_in"] = it.value().unitIn;
        if (!it.value().unitOut.isEmpty())
            entry["unit_out"] = it.value().unitOut;
        mapObj[it.key()] = entry;
    }
    obj["mapping"] = mapObj;
    return obj;
}

Profile Profile::fromJson(const QJsonObject &obj)
{
    Profile p;
    p.schemaVersion = obj["schema_version"].toInt(1);
    p.name = obj["name"].toString();
    p.skipFirstLines = obj["skip_first_lines"].toInt(0);

    auto flags = obj["regex_flags"].toObject();
    p.caseInsensitive = flags["case_insensitive"].toBool(true);
    p.multiline = flags["multiline"].toBool(false);

    auto regex = obj["regex"].toObject();
    p.regexPattern = regex["pattern"].toString();

    auto mapObj = obj["mapping"].toObject();
    for (auto it = mapObj.begin(); it != mapObj.end(); ++it) {
        auto entry = it.value().toObject();
        FieldMapping fm;
        fm.target = entry["target"].toString();
        fm.unitIn = entry["unit_in"].toString();
        fm.unitOut = entry["unit_out"].toString();
        p.mapping[it.key()] = fm;
    }
    return p;
}

bool Profile::saveToFile(const QString &path) const
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return false;
    QJsonDocument doc(toJson());
    file.write(doc.toJson(QJsonDocument::Indented));
    return true;
}

Profile Profile::loadFromFile(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    auto doc = QJsonDocument::fromJson(file.readAll());
    return fromJson(doc.object());
}
