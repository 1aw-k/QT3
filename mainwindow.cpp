#include "mainwindow.h"

#include "appconfig.h"
#include "database.h"
#include "homepage.h"
#include "loginpage.h"
#include "logpage.h"
#include "patientpage.h"

#include <QAction>
#include <QLabel>
#include <QMessageBox>
#include <QSizePolicy>
#include <QStackedWidget>
#include <QStatusBar>
#include <QTimer>
#include <QToolBar>
#include <QWidget>

MainWindow::MainWindow(const QString &databasePath, QWidget *parent)
    : QMainWindow(parent)
    , m_stack(nullptr)
    , m_loginPage(nullptr)
    , m_homePage(nullptr)
    , m_patientPage(nullptr)
    , m_logPage(nullptr)
    , m_toolBar(nullptr)
    , m_homeAction(nullptr)
    , m_patientAction(nullptr)
    , m_logAction(nullptr)
    , m_logoutAction(nullptr)
    , m_toolBarUserLabel(nullptr)
    , m_databaseStatusLabel(nullptr)
    , m_currentUserId(-1)
{
    setWindowTitle(AppConfig::applicationTitle());
    resize(1180, 760);
    setMinimumSize(960, 640);

    m_databasePath =
        databasePath.trimmed().isEmpty()
            ? DatabaseManager::defaultDatabasePath()
            : databasePath;

    QString databaseError;
    const bool databaseReady =
        DatabaseManager::instance().initialize(m_databasePath, &databaseError);
    if (databaseReady) {
        m_databasePath = DatabaseManager::instance().databasePath();
    }

    m_stack = new QStackedWidget(this);
    m_loginPage = new LoginPage(this);
    m_homePage = new HomePage(this);
    m_patientPage = new PatientPage(this);
    m_logPage = new LogPage(this);

    m_stack->addWidget(m_loginPage);
    m_stack->addWidget(m_homePage);
    m_stack->addWidget(m_patientPage);
    m_stack->addWidget(m_logPage);
    setCentralWidget(m_stack);

    buildToolBar();
    buildStatusBar();

    connect(m_loginPage, &LoginPage::loginRequested,
            this, &MainWindow::handleLogin);
    connect(m_homePage, &HomePage::patientManagementRequested,
            this, &MainWindow::showPatientPage);
    connect(m_homePage, &HomePage::operationLogRequested,
            this, &MainWindow::showLogPage);
    connect(m_patientPage, &PatientPage::backRequested,
            this, &MainWindow::showHomePage);
    connect(m_logPage, &LogPage::backRequested,
            this, &MainWindow::showHomePage);

    showPage(m_loginPage);

    if (!databaseReady) {
        m_loginPage->showError(
            QString::fromUtf8(u8"数据库初始化失败：%1").arg(databaseError));
        statusBar()->showMessage(QString::fromUtf8(u8"数据库不可用"), 0);
        QTimer::singleShot(0, this, [this, databaseError]() {
            QMessageBox::critical(
                this,
                QString::fromUtf8(u8"数据库连接失败"),
                QString::fromUtf8(
                    u8"无法初始化数据库，请检查数据库路径和 SQLite 驱动。\n\n%1\n\n数据库路径：%2")
                    .arg(databaseError, m_databasePath));
        });
    }
}

MainWindow::~MainWindow()
{
}

void MainWindow::handleLogin(const QString &username, const QString &password)
{
    m_loginPage->setBusy(true);

    QString fullName;
    QString errorMessage;
    int userId = -1;
    const bool valid = DatabaseManager::instance().verifyUser(
        username, password, &userId, &fullName, &errorMessage);

    m_loginPage->setBusy(false);
    if (!valid) {
        DatabaseManager::instance().logOperation(
            -1,
            username,
            QString::fromUtf8(u8"登录失败"),
            errorMessage);
        m_loginPage->showError(errorMessage);
        m_loginPage->clearPassword();
        return;
    }

    m_currentUserId = userId;
    m_currentFullName = fullName;
    m_currentUsername = username;

    DatabaseManager::instance().logOperation(
        m_currentUserId,
        m_currentUsername,
        QString::fromUtf8(u8"登录系统"),
        QString::fromUtf8(u8"登录成功"));

    m_homePage->setUser(m_currentFullName, m_currentUsername);
    m_patientPage->setCurrentUser(m_currentUserId, m_currentUsername);
    m_toolBarUserLabel->setText(
        QString::fromUtf8(u8"%1  %2").arg(m_currentFullName, m_currentUsername));
    m_toolBar->show();
    refreshHomeSummary();
    showPage(m_homePage);
    m_loginPage->clearPassword();
    statusBar()->showMessage(
        QString::fromUtf8(u8"当前登录用户：%1").arg(m_currentUsername), 5000);
}

void MainWindow::logout()
{
    if (m_currentUserId > 0) {
        DatabaseManager::instance().logOperation(
            m_currentUserId,
            m_currentUsername,
            QString::fromUtf8(u8"退出登录"),
            QString());
    }

    m_currentUserId = -1;
    m_currentFullName.clear();
    m_currentUsername.clear();
    m_patientPage->setCurrentUser(-1, QString());
    m_toolBar->hide();
    m_toolBarUserLabel->clear();
    showPage(m_loginPage);
    m_loginPage->clearError();
    m_loginPage->clearPassword();
    statusBar()->showMessage(QString::fromUtf8(u8"已安全退出"), 3000);
}

void MainWindow::showHomePage()
{
    if (m_currentUserId <= 0) {
        showPage(m_loginPage);
        return;
    }
    refreshHomeSummary();
    showPage(m_homePage);
}

void MainWindow::showPatientPage()
{
    if (m_currentUserId <= 0) {
        showPage(m_loginPage);
        return;
    }
    m_patientPage->setCurrentUser(m_currentUserId, m_currentUsername);
    m_patientPage->refreshData();
    showPage(m_patientPage);
}

void MainWindow::showLogPage()
{
    if (m_currentUserId <= 0) {
        showPage(m_loginPage);
        return;
    }
    m_logPage->refreshData();
    showPage(m_logPage);
}

void MainWindow::refreshHomeSummary()
{
    bool patientCountOk = false;
    bool logCountOk = false;
    const int patientCount =
        DatabaseManager::instance().patientCount(&patientCountOk);
    const int logCount =
        DatabaseManager::instance().operationLogCount(&logCountOk);
    m_homePage->setSummary(
        patientCountOk ? patientCount : 0,
        logCountOk ? logCount : 0);
}

void MainWindow::buildToolBar()
{
    m_toolBar = new QToolBar(QString::fromUtf8(u8"主导航"), this);
    addToolBar(Qt::TopToolBarArea, m_toolBar);
    m_toolBar->setMovable(false);
    m_toolBar->setFloatable(false);
    m_toolBar->setToolButtonStyle(Qt::ToolButtonTextOnly);
    m_toolBar->setContextMenuPolicy(Qt::PreventContextMenu);

    m_homeAction = m_toolBar->addAction(QString::fromUtf8(u8"首页"));
    m_patientAction = m_toolBar->addAction(QString::fromUtf8(u8"患者管理"));
    m_logAction = m_toolBar->addAction(QString::fromUtf8(u8"操作记录"));

    QWidget *spacer = new QWidget(m_toolBar);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    m_toolBar->addWidget(spacer);

    m_toolBarUserLabel = new QLabel(m_toolBar);
    m_toolBarUserLabel->setObjectName(QStringLiteral("MutedLabel"));
    m_toolBar->addWidget(m_toolBarUserLabel);

    m_toolBar->addSeparator();
    m_logoutAction = m_toolBar->addAction(QString::fromUtf8(u8"退出登录"));

    m_toolBar->hide();

    connect(m_homeAction, &QAction::triggered, this, &MainWindow::showHomePage);
    connect(m_patientAction, &QAction::triggered, this, &MainWindow::showPatientPage);
    connect(m_logAction, &QAction::triggered, this, &MainWindow::showLogPage);
    connect(m_logoutAction, &QAction::triggered, this, &MainWindow::logout);
}

void MainWindow::buildStatusBar()
{
    m_databaseStatusLabel = new QLabel(
        QString::fromUtf8(u8"数据库：%1").arg(m_databasePath), this);
    m_databaseStatusLabel->setToolTip(m_databasePath);

    QLabel *identityLabel = new QLabel(
        QString::fromUtf8(u8"开发人员：%1    学号：%2")
            .arg(AppConfig::studentName(), AppConfig::studentNumber()),
        this);

    statusBar()->addPermanentWidget(m_databaseStatusLabel);
    statusBar()->addPermanentWidget(identityLabel);
}

void MainWindow::showPage(QWidget *page)
{
    m_stack->setCurrentWidget(page);
}

