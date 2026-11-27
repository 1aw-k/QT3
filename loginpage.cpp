#include "loginpage.h"

#include "appconfig.h"

#include <QFormLayout>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpacerItem>
#include <QVBoxLayout>

LoginPage::LoginPage(QWidget *parent)
    : QWidget(parent)
    , m_usernameEdit(nullptr)
    , m_passwordEdit(nullptr)
    , m_errorLabel(nullptr)
    , m_loginButton(nullptr)
{
    setObjectName(QStringLiteral("AppBackground"));

    QVBoxLayout *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(48, 28, 48, 28);
    rootLayout->setSpacing(16);

    QLabel *brandLabel = new QLabel(AppConfig::applicationTitle(), this);
    brandLabel->setObjectName(QStringLiteral("BrandLabel"));
    rootLayout->addWidget(brandLabel);

    rootLayout->addStretch(1);

    QFrame *loginCard = new QFrame(this);
    loginCard->setObjectName(QStringLiteral("LoginCard"));
    loginCard->setFixedWidth(460);

    QVBoxLayout *cardLayout = new QVBoxLayout(loginCard);
    cardLayout->setContentsMargins(34, 30, 34, 30);
    cardLayout->setSpacing(16);

    QLabel *titleLabel = new QLabel(QString::fromUtf8(u8"账户登录"), loginCard);
    titleLabel->setObjectName(QStringLiteral("SectionTitle"));
    cardLayout->addWidget(titleLabel);

    QLabel *subtitleLabel = new QLabel(
        QString::fromUtf8(u8"使用管理员账号进入患者信息管理界面。"), loginCard);
    subtitleLabel->setObjectName(QStringLiteral("MutedLabel"));
    subtitleLabel->setWordWrap(true);
    cardLayout->addWidget(subtitleLabel);

    QFormLayout *formLayout = new QFormLayout();
    formLayout->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    formLayout->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
    formLayout->setHorizontalSpacing(14);
    formLayout->setVerticalSpacing(12);

    m_usernameEdit = new QLineEdit(loginCard);
    m_usernameEdit->setPlaceholderText(QString::fromUtf8(u8"请输入用户名"));
    m_usernameEdit->setClearButtonEnabled(true);
    formLayout->addRow(QString::fromUtf8(u8"用户名"), m_usernameEdit);

    m_passwordEdit = new QLineEdit(loginCard);
    m_passwordEdit->setPlaceholderText(QString::fromUtf8(u8"请输入密码"));
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    formLayout->addRow(QString::fromUtf8(u8"密码"), m_passwordEdit);

    cardLayout->addLayout(formLayout);

    m_errorLabel = new QLabel(loginCard);
    m_errorLabel->setObjectName(QStringLiteral("ErrorLabel"));
    m_errorLabel->setWordWrap(true);
    m_errorLabel->hide();
    cardLayout->addWidget(m_errorLabel);

    m_loginButton = new QPushButton(QString::fromUtf8(u8"登录"), loginCard);
    m_loginButton->setProperty("role", QStringLiteral("primary"));
    m_loginButton->setMinimumHeight(42);
    cardLayout->addWidget(m_loginButton);

    QLabel *demoLabel = new QLabel(
        QString::fromUtf8(u8"初始管理员：admin    初始密码：123456"), loginCard);
    demoLabel->setObjectName(QStringLiteral("MutedLabel"));
    demoLabel->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(demoLabel);

    rootLayout->addWidget(loginCard, 0, Qt::AlignHCenter);
    rootLayout->addStretch(1);

    QLabel *identityLabel = new QLabel(
        QString::fromUtf8(u8"开发人员：%1    学号：%2")
            .arg(AppConfig::studentName(), AppConfig::studentNumber()),
        this);
    identityLabel->setObjectName(QStringLiteral("MutedLabel"));
    identityLabel->setAlignment(Qt::AlignCenter);
    rootLayout->addWidget(identityLabel);

    connect(m_loginButton, &QPushButton::clicked, this, &LoginPage::submitLogin);
    connect(m_usernameEdit, &QLineEdit::returnPressed, this, &LoginPage::submitLogin);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginPage::submitLogin);
    connect(m_usernameEdit, &QLineEdit::textEdited, this, &LoginPage::clearError);
    connect(m_passwordEdit, &QLineEdit::textEdited, this, &LoginPage::clearError);

    setTabOrder(m_usernameEdit, m_passwordEdit);
    setTabOrder(m_passwordEdit, m_loginButton);
    m_usernameEdit->setFocus();
}

void LoginPage::setBusy(bool busy)
{
    m_loginButton->setEnabled(!busy);
    m_usernameEdit->setEnabled(!busy);
    m_passwordEdit->setEnabled(!busy);
    m_loginButton->setText(
        busy ? QString::fromUtf8(u8"正在登录...") : QString::fromUtf8(u8"登录"));
}

void LoginPage::showError(const QString &message)
{
    m_errorLabel->setText(message);
    m_errorLabel->show();
}

void LoginPage::clearError()
{
    m_errorLabel->clear();
    m_errorLabel->hide();
}

void LoginPage::clearPassword()
{
    m_passwordEdit->clear();
}

void LoginPage::submitLogin()
{
    clearError();
    const QString username = m_usernameEdit->text().trimmed();
    const QString password = m_passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        showError(QString::fromUtf8(u8"请输入用户名和密码。"));
        if (username.isEmpty()) {
            m_usernameEdit->setFocus();
        } else {
            m_passwordEdit->setFocus();
        }
        return;
    }

    emit loginRequested(username, password);
}
