#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    static DatabaseManager &instance();
    static QString defaultDatabasePath();

    bool initialize(const QString &databasePath, QString *errorMessage = nullptr);
    bool isOpen() const;
    QSqlDatabase database() const;
    QString databasePath() const;

    bool verifyUser(const QString &username,
                    const QString &password,
                    int *userId,
                    QString *fullName,
                    QString *errorMessage = nullptr) const;
    bool logOperation(int userId,
                      const QString &username,
                      const QString &event,
                      const QString &details = QString());

    int patientCount(bool *ok = nullptr) const;
    int operationLogCount(bool *ok = nullptr) const;

private:
    DatabaseManager() = default;
    DatabaseManager(const DatabaseManager &) = delete;
    DatabaseManager &operator=(const DatabaseManager &) = delete;

    bool createTables(QString *errorMessage);
    bool seedData(QString *errorMessage);
    bool executeStatement(const QString &sql, QString *errorMessage);
    int countRows(const QString &tableName, bool *ok) const;
    static QString passwordHash(const QString &username, const QString &password);

    QSqlDatabase m_database;
    QString m_databasePath;
};

#endif // DATABASE_H
