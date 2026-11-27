#ifndef LOGINPAGE_H
#define LOGINPAGE_H

#include <QWidget>

class QLabel;
class QLineEdit;
class QPushButton;

class LoginPage : public QWidget
{
    Q_OBJECT

public:
    explicit LoginPage(QWidget *parent = nullptr);

    void setBusy(bool busy);
    void showError(const QString &message);
    void clearError();
    void clearPassword();

signals:
    void loginRequested(const QString &username, const QString &password);

private slots:
    void submitLogin();

private:
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QLabel *m_errorLabel;
    QPushButton *m_loginButton;
};

#endif // LOGINPAGE_H
