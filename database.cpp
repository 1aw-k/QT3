#include "database.h"

#include <QCryptographicHash>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace {
void setError(QString *target, const QString &message)
{
    if (target) {
        *target = message;
    }
}
}

DatabaseManager &DatabaseManager::instance()
{
    static DatabaseManager manager;
    return manager;
}

QString DatabaseManager::defaultDatabasePath()
{
    const QDir appDirectory(QCoreApplication::applicationDirPath());
    return QDir(appDirectory.filePath(QStringLiteral("data")))
        .filePath(QStringLiteral("hospital.db"));
}

bool DatabaseManager::initialize(const QString &databasePath, QString *errorMessage)
{
    if (m_database.isValid()) {
        m_database.close();
    }

    if (!QSqlDatabase::isDriverAvailable(QStringLiteral("QSQLITE"))) {
        setError(errorMessage,
                 QString::fromUtf8(u8"Qt SQLite 驱动不可用，请检查 Qt 安装中的 qsqlite 插件。"));
        return false;
    }

    const QFileInfo databaseFile(databasePath);
    if (!QDir().mkpath(databaseFile.absolutePath())) {
        setError(errorMessage,
                 QString::fromUtf8(u8"无法创建数据库目录：%1").arg(databaseFile.absolutePath()));
        return false;
    }

    m_database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"));
    m_database.setDatabaseName(databasePath);
    m_databasePath = databasePath;

    if (!m_database.open()) {
        setError(errorMessage,
                 QString::fromUtf8(u8"数据库连接失败：%1").arg(m_database.lastError().text()));
        return false;
    }

    if (!executeStatement(QStringLiteral("PRAGMA foreign_keys = ON"), errorMessage)
        || !executeStatement(QStringLiteral("PRAGMA journal_mode = WAL"), errorMessage)
        || !createTables(errorMessage)
        || !seedData(errorMessage)) {
        m_database.close();
        return false;
    }

    return true;
}

bool DatabaseManager::isOpen() const
{
    return m_database.isValid() && m_database.isOpen();
}

QSqlDatabase DatabaseManager::database() const
{
    return m_database;
}

QString DatabaseManager::databasePath() const
{
    return m_databasePath;
}

bool DatabaseManager::verifyUser(const QString &username,
                                 const QString &password,
                                 int *userId,
                                 QString *fullName,
                                 QString *errorMessage) const
{
    if (!isOpen()) {
        setError(errorMessage, QString::fromUtf8(u8"数据库尚未连接。"));
        return false;
    }

    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(
        "SELECT id, fullname, password_hash FROM users WHERE username = ?"));
    query.addBindValue(username.trimmed());

    if (!query.exec()) {
        setError(errorMessage,
                 QString::fromUtf8(u8"登录查询失败：%1").arg(query.lastError().text()));
        return false;
    }

    if (!query.next()
        || query.value(2).toString() != passwordHash(username.trimmed(), password)) {
        setError(errorMessage, QString::fromUtf8(u8"用户名或密码错误。"));
        return false;
    }

    if (userId) {
        *userId = query.value(0).toInt();
    }
    if (fullName) {
        *fullName = query.value(1).toString();
    }
    return true;
}

bool DatabaseManager::logOperation(int userId,
                                   const QString &username,
                                   const QString &event,
                                   const QString &details)
{
    if (!isOpen()) {
        return false;
    }

    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(
        "INSERT INTO operation_logs(user_id, username, event, details, timestamp) "
        "VALUES (?, ?, ?, ?, ?)"));
    if (userId > 0) {
        query.addBindValue(userId);
    } else {
        query.addBindValue(QVariant());
    }
    query.addBindValue(username.trimmed());
    query.addBindValue(event);
    query.addBindValue(details);
    query.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));
    return query.exec();
}

int DatabaseManager::patientCount(bool *ok) const
{
    return countRows(QStringLiteral("patients"), ok);
}

int DatabaseManager::operationLogCount(bool *ok) const
{
    return countRows(QStringLiteral("operation_logs"), ok);
}

bool DatabaseManager::createTables(QString *errorMessage)
{
    const QStringList statements = {
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS users ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "fullname TEXT NOT NULL,"
            "username TEXT NOT NULL UNIQUE,"
            "password_hash TEXT NOT NULL,"
            "created_timestamp TEXT NOT NULL)"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS patients ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "id_card TEXT NOT NULL UNIQUE,"
            "name TEXT NOT NULL,"
            "sex INTEGER NOT NULL DEFAULT 0 CHECK(sex BETWEEN 0 AND 2),"
            "dob TEXT,"
            "height REAL,"
            "weight REAL,"
            "mobilephone TEXT,"
            "age INTEGER,"
            "created_timestamp TEXT NOT NULL)"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS operation_logs ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "user_id INTEGER,"
            "username TEXT NOT NULL,"
            "event TEXT NOT NULL,"
            "details TEXT,"
            "timestamp TEXT NOT NULL)"),
        QStringLiteral(
            "CREATE INDEX IF NOT EXISTS idx_patients_name ON patients(name)"),
        QStringLiteral(
            "CREATE INDEX IF NOT EXISTS idx_logs_timestamp ON operation_logs(timestamp)")
    };

    for (const QString &statement : statements) {
        if (!executeStatement(statement, errorMessage)) {
            return false;
        }
    }
    return true;
}

bool DatabaseManager::seedData(QString *errorMessage)
{
    QSqlQuery countQuery(m_database);
    if (!countQuery.exec(QStringLiteral("SELECT COUNT(*) FROM users"))
        || !countQuery.next()) {
        setError(errorMessage,
                 QString::fromUtf8(u8"检查管理员账号失败：%1")
                     .arg(countQuery.lastError().text()));
        return false;
    }

    if (countQuery.value(0).toInt() == 0) {
        QSqlQuery insertUser(m_database);
        insertUser.prepare(QStringLiteral(
            "INSERT INTO users(fullname, username, password_hash, created_timestamp) "
            "VALUES (?, ?, ?, ?)"));
        insertUser.addBindValue(QString::fromUtf8(u8"系统管理员"));
        insertUser.addBindValue(QStringLiteral("admin"));
        insertUser.addBindValue(passwordHash(QStringLiteral("admin"), QStringLiteral("123456")));
        insertUser.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));
        if (!insertUser.exec()) {
            setError(errorMessage,
                     QString::fromUtf8(u8"创建管理员账号失败：%1")
                         .arg(insertUser.lastError().text()));
            return false;
        }
    }

    QSqlQuery patientCountQuery(m_database);
    if (!patientCountQuery.exec(QStringLiteral("SELECT COUNT(*) FROM patients"))
        || !patientCountQuery.next()) {
        setError(errorMessage,
                 QString::fromUtf8(u8"检查患者数据失败：%1")
                     .arg(patientCountQuery.lastError().text()));
        return false;
    }

    if (patientCountQuery.value(0).toInt() == 0) {
        struct SeedPatient {
            const char *idCard;
            const char *name;
            int sex;
            const char *dob;
            double height;
            double weight;
            const char *mobile;
            int age;
        };

        const SeedPatient seeds[] = {
            {"110101199001010011", "张伟", 0, "1990-01-01", 176.0, 72.0, "13800000001", 36},
            {"110101199203030022", "李娜", 1, "1992-03-03", 164.0, 55.0, "13800000002", 34},
            {"110101198807070033", "王强", 0, "1988-07-07", 172.0, 70.0, "13800000003", 38},
            {"110101199511110044", "赵敏", 1, "1995-11-11", 168.0, 58.0, "13800000004", 31},
            {"110101200002020055", "陈晨", 0, "2000-02-02", 180.0, 76.0, "13800000005", 26}
        };

        m_database.transaction();
        for (const SeedPatient &seed : seeds) {
            QSqlQuery insertPatient(m_database);
            insertPatient.prepare(QStringLiteral(
                "INSERT INTO patients(id_card, name, sex, dob, height, weight, "
                "mobilephone, age, created_timestamp) "
                "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)"));
            insertPatient.addBindValue(QString::fromUtf8(seed.idCard));
            insertPatient.addBindValue(QString::fromUtf8(seed.name));
            insertPatient.addBindValue(seed.sex);
            insertPatient.addBindValue(QString::fromUtf8(seed.dob));
            insertPatient.addBindValue(seed.height);
            insertPatient.addBindValue(seed.weight);
            insertPatient.addBindValue(QString::fromUtf8(seed.mobile));
            insertPatient.addBindValue(seed.age);
            insertPatient.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));
            if (!insertPatient.exec()) {
                m_database.rollback();
                setError(errorMessage,
                         QString::fromUtf8(u8"写入测试患者数据失败：%1")
                             .arg(insertPatient.lastError().text()));
                return false;
            }
        }
        m_database.commit();
    }

    return true;
}

bool DatabaseManager::executeStatement(const QString &sql, QString *errorMessage)
{
    QSqlQuery query(m_database);
    if (!query.exec(sql)) {
        setError(errorMessage,
                 QString::fromUtf8(u8"数据库初始化失败：%1").arg(query.lastError().text()));
        return false;
    }
    return true;
}

int DatabaseManager::countRows(const QString &tableName, bool *ok) const
{
    static const QRegularExpression allowedTable(QStringLiteral("^[A-Za-z_]+$"));
    if (!allowedTable.match(tableName).hasMatch()) {
        if (ok) {
            *ok = false;
        }
        return -1;
    }

    QSqlQuery query(m_database);
    if (!query.exec(QStringLiteral("SELECT COUNT(*) FROM %1").arg(tableName))
        || !query.next()) {
        if (ok) {
            *ok = false;
        }
        return -1;
    }

    if (ok) {
        *ok = true;
    }
    return query.value(0).toInt();
}

QString DatabaseManager::passwordHash(const QString &username, const QString &password)
{
    const QByteArray source = username.toUtf8() + QByteArrayLiteral("|") + password.toUtf8();
    return QString::fromLatin1(
        QCryptographicHash::hash(source, QCryptographicHash::Sha256).toHex());
}
