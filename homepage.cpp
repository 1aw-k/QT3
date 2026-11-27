#include "homepage.h"

#include "appconfig.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVariant>
#include <QVBoxLayout>

HomePage::HomePage(QWidget *parent)
    : QWidget(parent)
    , m_welcomeLabel(nullptr)
    , m_userLabel(nullptr)
    , m_patientCountLabel(nullptr)
    , m_logCountLabel(nullptr)
{
    setObjectName(QStringLiteral("AppBackground"));

    QVBoxLayout *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(42, 30, 42, 30);
    rootLayout->setSpacing(20);

    QHBoxLayout *headingLayout = new QHBoxLayout();
    QVBoxLayout *headingTextLayout = new QVBoxLayout();

    QLabel *brandLabel = new QLabel(AppConfig::applicationTitle(), this);
    brandLabel->setObjectName(QStringLiteral("BrandLabel"));
    headingTextLayout->addWidget(brandLabel);

    m_welcomeLabel = new QLabel(QString::fromUtf8(u8"欢迎使用"), this);
    m_welcomeLabel->setObjectName(QStringLiteral("PageTitle"));
    headingTextLayout->addWidget(m_welcomeLabel);

    QLabel *helperLabel = new QLabel(
        QString::fromUtf8(u8"在这里维护患者档案并追踪关键操作。"), this);
    helperLabel->setObjectName(QStringLiteral("MutedLabel"));
    headingTextLayout->addWidget(helperLabel);

    headingLayout->addLayout(headingTextLayout);
    headingLayout->addStretch(1);

    m_userLabel = new QLabel(this);
    m_userLabel->setObjectName(QStringLiteral("MutedLabel"));
    m_userLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    headingLayout->addWidget(m_userLabel);
    rootLayout->addLayout(headingLayout);

    QFrame *summaryPanel = new QFrame(this);
    summaryPanel->setProperty("card", QVariant(true));
    QVBoxLayout *summaryLayout = new QVBoxLayout(summaryPanel);
    summaryLayout->setContentsMargins(24, 20, 24, 20);
    summaryLayout->setSpacing(12);

    QLabel *summaryTitle = new QLabel(QString::fromUtf8(u8"当前数据概览"), summaryPanel);
    summaryTitle->setObjectName(QStringLiteral("SectionTitle"));
    summaryLayout->addWidget(summaryTitle);

    QHBoxLayout *metricsLayout = new QHBoxLayout();
    metricsLayout->setSpacing(40);

    QVBoxLayout *patientMetricLayout = new QVBoxLayout();
    m_patientCountLabel = new QLabel(QStringLiteral("0"), summaryPanel);
    QFont metricFont = m_patientCountLabel->font();
    metricFont.setPointSize(24);
    metricFont.setBold(true);
    m_patientCountLabel->setFont(metricFont);
    patientMetricLayout->addWidget(m_patientCountLabel);
    QLabel *patientMetricName = new QLabel(QString::fromUtf8(u8"患者档案"), summaryPanel);
    patientMetricName->setObjectName(QStringLiteral("MutedLabel"));
    patientMetricLayout->addWidget(patientMetricName);
    metricsLayout->addLayout(patientMetricLayout);

    QVBoxLayout *logMetricLayout = new QVBoxLayout();
    m_logCountLabel = new QLabel(QStringLiteral("0"), summaryPanel);
    m_logCountLabel->setFont(metricFont);
    logMetricLayout->addWidget(m_logCountLabel);
    QLabel *logMetricName = new QLabel(QString::fromUtf8(u8"操作记录"), summaryPanel);
    logMetricName->setObjectName(QStringLiteral("MutedLabel"));
    logMetricLayout->addWidget(logMetricName);
    metricsLayout->addLayout(logMetricLayout);

    metricsLayout->addStretch(1);
    summaryLayout->addLayout(metricsLayout);
    rootLayout->addWidget(summaryPanel);

    QLabel *actionsTitle = new QLabel(QString::fromUtf8(u8"功能入口"), this);
    actionsTitle->setObjectName(QStringLiteral("SectionTitle"));
    rootLayout->addWidget(actionsTitle);

    QHBoxLayout *actionLayout = new QHBoxLayout();
    actionLayout->setSpacing(16);

    QPushButton *patientButton = new QPushButton(
        QString::fromUtf8(u8"患者信息管理\n查询、新增、修改和删除患者档案"), this);
    patientButton->setObjectName(QStringLiteral("LargeAction"));
    actionLayout->addWidget(patientButton, 1);

    QPushButton *logButton = new QPushButton(
        QString::fromUtf8(u8"操作记录\n查看登录后的数据维护记录"), this);
    logButton->setObjectName(QStringLiteral("LargeAction"));
    actionLayout->addWidget(logButton, 1);

    rootLayout->addLayout(actionLayout);
    rootLayout->addStretch(1);

    QLabel *identityLabel = new QLabel(
        QString::fromUtf8(u8"开发人员：%1    学号：%2")
            .arg(AppConfig::studentName(), AppConfig::studentNumber()),
        this);
    identityLabel->setObjectName(QStringLiteral("MutedLabel"));
    rootLayout->addWidget(identityLabel);

    connect(patientButton, &QPushButton::clicked,
            this, &HomePage::patientManagementRequested);
    connect(logButton, &QPushButton::clicked,
            this, &HomePage::operationLogRequested);
}

void HomePage::setUser(const QString &fullName, const QString &username)
{
    m_userLabel->setText(
        QString::fromUtf8(u8"当前用户\n%1  (%2)").arg(fullName, username));
}

void HomePage::setSummary(int patientCount, int operationLogCount)
{
    m_patientCountLabel->setText(QString::number(patientCount));
    m_logCountLabel->setText(QString::number(operationLogCount));
}
