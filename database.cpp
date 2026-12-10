#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMap>

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager inst;
    return inst;
}

DatabaseManager::~DatabaseManager() {
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
}

bool DatabaseManager::initialize() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("rostelekom.db");

    if (!db.open()) {
        qCritical() << "Cannot open database:" << db.lastError().text();
        return false;
    }

    QSqlQuery q;
    q.exec("CREATE TABLE IF NOT EXISTS shapes ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "type TEXT NOT NULL, "
           "width REAL, "
           "height REAL, "
           "x REAL, "
           "y REAL, "
           "type_count INTEGER DEFAULT 0)");

    q.exec("CREATE TABLE IF NOT EXISTS connections ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT, "
           "source_id INTEGER, "
           "dest_id INTEGER, "
           "FOREIGN KEY(source_id) REFERENCES shapes(id) ON DELETE CASCADE, "
           "FOREIGN KEY(dest_id) REFERENCES shapes(id) ON DELETE CASCADE)");

    return true;
}

int DatabaseManager::insertShape(const QString& type, qreal width, qreal height, qreal x, qreal y) {
    QSqlQuery q;
    q.prepare("INSERT INTO shapes (type, width, height, x, y) VALUES (?, ?, ?, ?, ?)");
    q.addBindValue(type);
    q.addBindValue(width);
    q.addBindValue(height);
    q.addBindValue(x);
    q.addBindValue(y);

    if (!q.exec()) {
        qCritical() << "Insert shape failed:" << q.lastError().text();
        return -1;
    }

    int newId = q.lastInsertId().toInt();
    updateTypeCounts();
    return newId;
}

void DatabaseManager::deleteShape(int id) {
    // Каскадное удаление связей
    QSqlQuery q;
    q.prepare("DELETE FROM connections WHERE source_id = ? OR dest_id = ?");
    q.addBindValue(id);
    q.addBindValue(id);
    q.exec();

    q.prepare("DELETE FROM shapes WHERE id = ?");
    q.addBindValue(id);
    q.exec();

    updateTypeCounts();
}

int DatabaseManager::insertConnection(int sourceId, int destId) {
    QSqlQuery q;
    q.prepare("INSERT INTO connections (source_id, dest_id) VALUES (?, ?)");
    q.addBindValue(sourceId);
    q.addBindValue(destId);

    if (!q.exec()) {
        qCritical() << "Insert connection failed:" << q.lastError().text();
        return -1;
    }
    return q.lastInsertId().toInt();
}

void DatabaseManager::updateTypeCounts() {
    // Подсчитываем количество фигур каждого типа
    QSqlQuery q;
    q.exec("SELECT type, COUNT(*) FROM shapes GROUP BY type");
    QMap<QString, int> counts;
    while (q.next()) {
        counts[q.value(0).toString()] = q.value(1).toInt();
    }

    // Обновляем поле type_count для всех фигур
    for (auto it = counts.begin(); it != counts.end(); ++it) {
        QSqlQuery update;
        update.prepare("UPDATE shapes SET type_count = ? WHERE type = ?");
        update.addBindValue(it.value());
        update.addBindValue(it.key());
        update.exec();
    }
}

QSqlTableModel* DatabaseManager::createModel(QObject* parent) {
    auto* model = new QSqlTableModel(parent);
    model->setTable("shapes");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    model->select();
    return model;
}
