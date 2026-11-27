#ifndef PATIENTMODEL_H
#define PATIENTMODEL_H

#include <QSqlTableModel>

class PatientTableModel : public QSqlTableModel
{
    Q_OBJECT

public:
    explicit PatientTableModel(const QSqlDatabase &database, QObject *parent = nullptr);

    bool refresh();
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section,
                        Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    int fieldIndex(const QString &fieldName) const;
};

#endif // PATIENTMODEL_H
