#include "mainwindow.h"
#include "theme.h"

#include <QApplication>
#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QFont>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QApplication::setOrganizationName(QString::fromUtf8(u8"东莞理工学院"));
    QApplication::setApplicationName(QString::fromUtf8(u8"医院患者信息管理"));
    QApplication::setApplicationVersion(QStringLiteral("1.0.0"));
    QApplication::setFont(QFont(QString::fromUtf8(u8"Microsoft YaHei UI"), 10));
    a.setStyleSheet(appStyleSheet());

    QCommandLineParser parser;
    parser.setApplicationDescription(QString::fromUtf8(u8"Qt SQL 医院患者信息管理实验"));
    parser.addHelpOption();
    parser.addVersionOption();
    QCommandLineOption databaseOption(
        QStringList() << QStringLiteral("d") << QStringLiteral("database"),
        QString::fromUtf8(u8"指定 SQLite 数据库文件路径。"),
        QStringLiteral("path"));
    parser.addOption(databaseOption);
    parser.process(a);

    MainWindow w(parser.value(databaseOption));
    w.show();
    return a.exec();
}
