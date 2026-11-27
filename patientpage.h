#ifndef PATIENTPAGE_H
#define PATIENTPAGE_H

#include <QWidget>

class QLabel;
class QLineEdit;
class QSortFilterProxyModel;
class QTableView;
class PatientTableModel;

class PatientPage : public QWidget
{
    Q_OBJECT

public:
    explicit PatientPage(QWidget *parent = nullptr);

    void setCurrentUser(int userId, const QString &username);
    void refreshData();

signals:
    void backRequested();

private slots:
    void addPatient();
    void editSelectedPatient();
    void deleteSelectedPatient();
    void applyFilter();
    void clearFilter();

private:
    void updateResultStatus();
    int selectedPatientId() const;
    void logAction(const QString &event, const QString &details);

    PatientTableModel *m_model;
    QSortFilterProxyModel *m_proxyModel;
    QTableView *m_tableView;
    QLineEdit *m_searchEdit;
    QLabel *m_resultLabel;
    int m_currentUserId;
    QString m_currentUsername;
};

#endif // PATIENTPAGE_H
