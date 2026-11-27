#include "logpage.h"

#include "database.h"

#include <QAbstractItemView>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QTableView>
#include <QVBoxLayout>

LogPage::LogPage(QWidget *parent)
    : QWidget(parent)
    , m_model(nullptr)
    , m_tableView(nullptr)
    , m_statusLabel(nullptr)
{
    setObjectName(QStringLiteral("AppBackground"));

    QVBoxLayout *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(34, 22, 34, 22);
    rootLayout->setSpacing(14);

    QHBoxLayout *headingLayout = new QHBoxLayout();
    QVBoxLayout *titleLayout = new QVBoxLayout();

    QLabel *titleLabel = new QLabel(QString::fromUtf8(u8"操作记录"), this);
    titleLabel->setObjectName(QStringLiteral("PageTitle"));
    titleLayout->addWidget(titleLabel);

    QLabel *helperLabel = new QLabel(
        QString::fromUtf8(u8"按时间倒序显示最近的登录后数据维护操作。"), this);
    helperLabel->setObjectName(QStringLiteral("MutedLabel"));
    titleLayout->addWidget(helperLabel);

    headingLayout->addLayout(titleLayout);
    headingLayout->addStretch(1);

    QPushButton *refreshButton = new QPushButton(QString::fromUtf8(u8"刷新记录"), this);
    QPushButton *backButton = new QPushButton(QString::fromUtf8(u8"返回首页"), this);
    headingLayout->addWidget(refreshButton, 0, Qt::AlignTop);
    headingLayout->addWidget(backButton, 0, Qt::AlignTop);
    rootLayout->addLayout(headingLayout);

    m_model = new QSqlQueryModel(this);
    m_tableView = new QTableView(this);
    m_tableView->setModel(m_model);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->setWordWrap(false);
    m_tableView->setTextElideMode(Qt::ElideRight);
    m_tableView->verticalHeader()->setVisible(false);
    m_tableView->verticalHeader()->setDefaultSectionSize(38);
    m_tableView->horizontalHeader()->setHighlightSections(false);
    rootLayout->addWidget(m_tableView, 1);

    m_statusLabel = new QLabel(this);
    m_statusLabel->setObjectName(QStringLiteral("MutedLabel"));
    rootLayout->addWidget(m_statusLabel);

    connect(refreshButton, &QPushButton::clicked, this, &LogPage::refreshData);
    connect(backButton, &QPushButton::clicked, this, &LogPage::backRequested);

    refreshData();
}

void LogPage::refreshData()
{
    QSqlQuery query(DatabaseManager::instance().database());
    if (!query.exec(QStringLiteral(
            "SELECT l.timestamp, "
            "COALESCE(NULLIF(u.fullname, ''), l.username) AS operator_name, "
            "l.username, l.event, l.details "
            "FROM operation_logs l "
            "LEFT JOIN users u ON u.id = l.user_id "
            "ORDER BY l.id DESC LIMIT 500"))) {
        m_statusLabel->setText(
            QString::fromUtf8(u8"读取操作记录失败：%1").arg(query.lastError().text()));
        m_statusLabel->setStyleSheet(QStringLiteral("color: #B42318;"));
        return;
    }

    m_model->setQuery(query);
    if (m_model->lastError().isValid()) {
        m_statusLabel->setText(
            QString::fromUtf8(u8"加载操作记录失败：%1").arg(m_model->lastError().text()));
        m_statusLabel->setStyleSheet(QStringLiteral("color: #B42318;"));
        return;
    }

    m_model->setHeaderData(0, Qt::Horizontal, QString::fromUtf8(u8"时间"));
    m_model->setHeaderData(1, Qt::Horizontal, QString::fromUtf8(u8"操作人"));
    m_model->setHeaderData(2, Qt::Horizontal, QString::fromUtf8(u8"登录名"));
    m_model->setHeaderData(3, Qt::Horizontal, QString::fromUtf8(u8"操作类型"));
    m_model->setHeaderData(4, Qt::Horizontal, QString::fromUtf8(u8"详情"));

    m_tableView->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::ResizeToContents);
    m_tableView->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::ResizeToContents);
    m_tableView->horizontalHeader()->setSectionResizeMode(
        2, QHeaderView::ResizeToContents);
    m_tableView->horizontalHeader()->setSectionResizeMode(
        3, QHeaderView::ResizeToContents);
    m_tableView->horizontalHeader()->setSectionResizeMode(
        4, QHeaderView::Stretch);

    m_statusLabel->setText(
        QString::fromUtf8(u8"显示最近 %1 条操作记录。").arg(m_model->rowCount()));
    m_statusLabel->setStyleSheet(QString());
}
