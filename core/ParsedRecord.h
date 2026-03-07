#ifndef PARSEDRECORD_H
#define PARSEDRECORD_H

#include <QString>
#include <QMap>
#include <cmath>

struct ParsedRecord {
    int lineNo = -1;
    QString rawLine;

    // Dynamic fields captured by regex named groups
    QMap<QString, QString> fields;   // all captured named groups (raw string values)

    bool isValid() const { return lineNo >= 0; }

    // Convenience accessors
    QString topic() const { return fields.value("topic"); }
    void setTopic(const QString &t) { fields["topic"] = t; }

    double timestamp() const {
        QString v = fields.value("timestamp");
        if (v.isEmpty()) v = fields.value("t");
        if (v.isEmpty()) return std::nan("");
        bool ok; double d = v.toDouble(&ok);
        return ok ? d : std::nan("");
    }

    double numericField(const QString &name) const {
        auto it = fields.find(name);
        if (it == fields.end()) return std::nan("");
        bool ok; double d = it->toDouble(&ok);
        return ok ? d : std::nan("");
    }

    QString stringField(const QString &name) const {
        return fields.value(name);
    }

    // Get all field names that have values (preserving insertion order)
    QStringList fieldNames() const { return fields.keys(); }
};

#endif // PARSEDRECORD_H
