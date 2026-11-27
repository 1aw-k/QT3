#include "patientmodel.h"

#include <QSqlRecord>

PatientTableModel::PatientTableModel(const QSqlDatabase &database, QObject *parent)
    : QSqlTableModel(parent, database)
{
    setTable(QStringLiteral("patients"));
    setEditStrategy(QSqlTableModel::OnManualSubmit);
    setSort(fieldIndex(QStringLiteral("id")), Qt::DescendingOrder);
}

bool PatientTableModel::refresh()
{
    return select();
}

QVariant PatientTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid()) {
        return QVariant();
    }

    const int sexColumn = fieldIndex(QStringLiteral("sex"));
    if (index.column() == sexColumn) {
        if (role == Qt::DisplayRole) {
            switch (QSqlTableModel::data(index, Qt::DisplayRole).toInt()) {
            case 0:
                return QString::fromUtf8(u8"男");
            case 1:
                return QString::fromUtf8(u8"女");
            default:
                return QString::fromUtf8(u8"未知");
            }
        }
        if (role == Qt::TextAlignmentRole) {
            return static_cast<int>(Qt::AlignCenter);
        }
    }

    if (role == Qt::TextAlignmentRole) {
        const QString fieldName = record(index.row()).fieldName(index.column());
        if (fieldName == QStringLiteral("id")
            || fieldName == QStringLiteral("height")
            || fieldName == QStringLiteral("weight")
            || fieldName == QStringLiteral("age")) {
            return static_cast<int>(Qt::AlignCenter);
        }
    }

    return QSqlTableModel::data(index, role);
}

QVariant PatientTableModel::headerData(int section,
                                       Qt::Orientation orientation,
                                       int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        static const QStringList headers = {
            QString::fromUtf8(u8"编号"),
            QString::fromUtf8(u8"姓名"),
            QString::fromUtf8(u8"身份证号"),
            QString::fromUtf8(u8"性别"),
            QString::fromUtf8(u8"出生日期"),
            QString::fromUtf8(u8"身高(cm)"),
            QString::fromUtf8(u8"体重(kg)"),
            QString::fromUtf8(u8"手机号"),
            QString::fromUtf8(u8"年龄"),
            QString::fromUtf8(u8"创建时间")
        };
        if (section >= 0 && section < headers.size()) {
            return headers.at(section);
        }
    }

    return QSqlTableModel::headerData(section, orientation, role);
}

int PatientTableModel::fieldIndex(const QString &fieldName) const
{
    return record().indexOf(fieldName);
}
