#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>

class QLabel;

class HomePage : public QWidget
{
    Q_OBJECT

public:
    explicit HomePage(QWidget *parent = nullptr);

    void setUser(const QString &fullName, const QString &username);
    void setSummary(int patientCount, int operationLogCount);

signals:
    void patientManagementRequested();
    void operationLogRequested();

private:
    QLabel *m_welcomeLabel;
    QLabel *m_userLabel;
    QLabel *m_patientCountLabel;
    QLabel *m_logCountLabel;
};

#endif // HOMEPAGE_H
