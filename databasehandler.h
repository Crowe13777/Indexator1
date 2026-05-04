#ifndef DATABASEHANDLER_H
#define DATABASEHANDLER_H

#include <QString>
#include <QMap>
#include <QSqlDatabase>

class DatabaseHandler {
public:
    DatabaseHandler();
    ~DatabaseHandler();

    bool SetupDatabase(const QString &dbName = "indexator.db");
    void SaveToDatabase(const QString &filePath, const QMap<QString, int> &wordFrequency);

private:
    void CreateDatabaseStructure();

    QSqlDatabase m_db;
    QString m_dbName;
};

#endif // DATABASEHANDLER_H
