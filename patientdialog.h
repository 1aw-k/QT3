#ifndef PATIENTDIALOG_H
#define PATIENTDIALOG_H

#include <QDialog>
#include <QSqlDatabase>

class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;

class PatientDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PatientDialog(const QSqlDatabase &database,
                           int patientId = -1,
                           QWidget *parent = nullptr);

    int patientId() const;

private slots:
    void savePatient();
    void updateAgeFromBirthDate();

private:
    void loadPatient();
    void showValidationError(const QString &message, QWidget *focusWidget = nullptr);
    bool validatePatientData();
    bool patientIdCardExists(const QString &idCard);
    int calculateAge(const QDate &birthDate) const;

    QSqlDatabase m_database;
    int m_patientId;

    QLineEdit *m_nameEdit;
    QLineEdit *m_idCardEdit;
    QComboBox *m_sexCombo;
    QDateEdit *m_birthDateEdit;
    QDoubleSpinBox *m_heightSpinBox;
    QDoubleSpinBox *m_weightSpinBox;
    QLineEdit *m_mobileEdit;
    QSpinBox *m_ageSpinBox;
    QLabel *m_errorLabel;
    QPushButton *m_saveButton;
};

#endif // PATIENTDIALOG_H
