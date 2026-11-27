#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
class QAction;
class QLabel;
class QStackedWidget;
class QToolBar;
QT_END_NAMESPACE

class HomePage;
class LoginPage;
class LogPage;
class PatientPage;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const QString &databasePath = QString(),
                        QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleLogin(const QString &username, const QString &password);
    void logout();
    void showHomePage();
    void showPatientPage();
    void showLogPage();
    void refreshHomeSummary();

private:
    void buildToolBar();
    void buildStatusBar();
    void showPage(QWidget *page);

    QStackedWidget *m_stack;
    LoginPage *m_loginPage;
    HomePage *m_homePage;
    PatientPage *m_patientPage;
    LogPage *m_logPage;
    QToolBar *m_toolBar;
    QAction *m_homeAction;
    QAction *m_patientAction;
    QAction *m_logAction;
    QAction *m_logoutAction;
    QLabel *m_toolBarUserLabel;
    QLabel *m_databaseStatusLabel;

    QString m_databasePath;
    int m_currentUserId;
    QString m_currentFullName;
    QString m_currentUsername;
};

#endif // MAINWINDOW_H
