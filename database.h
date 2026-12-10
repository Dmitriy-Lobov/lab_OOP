#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QString>
#include <QList>

class DatabaseManager : public QObject {
    Q_OBJECT
public:
    static DatabaseManager& instance();

    bool initialize();
    int insertShape(const QString& type, qreal width, qreal height, qreal x, qreal y);
    void deleteShape(int id);
    int insertConnection(int sourceId, int destId);
    void updateTypeCounts();
    QSqlTableModel* createModel(QObject* parent = nullptr);

private:
    DatabaseManager() = default;
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;
};

#endif
