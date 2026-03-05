#ifndef PARSEOUTPUTWIDGET_H
#define PARSEOUTPUTWIDGET_H

#include <QWidget>
#include "ParsedRecordModel.h"

class QTableView;
class QLabel;
class QTabWidget;
class QTreeWidget;

class ParseOutputWidget : public QWidget {
    Q_OBJECT
public:
    explicit ParseOutputWidget(QWidget *parent = nullptr);

    ParsedRecordModel *model() const { return m_model; }

    void updateStatistics(int totalLines, int matchedLines);
    void setFieldMapping(const QMap<QString, struct FieldMapping> &mapping);

private:
    void setupUi();

    QTabWidget        *m_tabWidget;
    QTableView        *m_tableView;
    QTreeWidget       *m_mappingTree;
    ParsedRecordModel *m_model;

    // Statistics labels
    QLabel *m_lblMatched;
    QLabel *m_lblFailed;
    QLabel *m_lblRate;
};

#endif // PARSEOUTPUTWIDGET_H
