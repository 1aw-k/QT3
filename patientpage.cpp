#include "patientpage.h"

#include "database.h"
#include "patientdialog.h"
#include "patientmodel.h"

#include <QAbstractItemView>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSortFilterProxyModel>
#include <QSqlError>
#include <QSqlQuery>
#include <QTableView>
#include <QVBoxLayout>

PatientPage::PatientPage(QWidget *parent)
    : QWidget(parent)
    , m_model(nullptr)
    , m_proxyModel(nullptr)
    , m_tableView(nullptr)
    , m_searchEdit(nullptr)
    , m_resultLabel(nullptr)
    , m_currentUserId(-1)
{
    setObjectName(QStringLiteral("AppBackground"));

    QVBoxLayout *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(34, 22, 34, 22);
    rootLayout->setSpacing(14);

    QHBoxLayout *headingLayout = new QHBoxLayout();
    QVBoxLayout *titleLayout = new QVBoxLayout();

    QLabel *titleLabel = new QLabel(QString::fromUtf8(u8"患者信息管理"), this);
    titleLabel->setObjectName(QStringLiteral("PageTitle"));
    titleLayout->addWidget(titleLabel);

    QLabel *helperLabel = new QLabel(
        QString::fromUtf8(u8"维护患者基本信息，保存结果会同步写入 SQLite 数据库。"), this);
    helperLabel->setObjectName(QStringLiteral("MutedLabel"));
    titleLayout->addWidget(helperLabel);

    headingLayout->addLayout(titleLayout);
    headingLayout->addStretch(1);

    QPushButton *backButton = new QPushButton(QString::fromUtf8(u8"返回首页"), this);
    backButton->setMinimumWidth(100);
    headingLayout->addWidget(backButton, 0, Qt::AlignTop);
    rootLayout->addLayout(headingLayout);

    QHBoxLayout *actionLayout = new QHBoxLayout();
    actionLayout->setSpacing(8);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(
        QString::fromUtf8(u8"按姓名、身份证号或手机号搜索"));
    m_searchEdit->setClearButtonEnabled(true);
    actionLayout->addWidget(m_searchEdit, 1);

    QPushButton *searchButton = new QPushButton(QString::fromUtf8(u8"查询"), this);
    QPushButton *resetButton = new QPushButton(QString::fromUtf8(u8"重置"), this);
    QPushButton *refreshButton = new QPushButton(QString::fromUtf8(u8"刷新"), this);
    QPushButton *addButton = new QPushButton(QString::fromUtf8(u8"新增患者"), this);
    QPushButton *editButton = new QPushButton(QString::fromUtf8(u8"修改"), this);
    QPushButton *deleteButton = new QPushButton(QString::fromUtf8(u8"删除"), this);
    addButton->setProperty("role", QStringLiteral("primary"));
    deleteButton->setProperty("role", QStringLiteral("danger"));
    actionLayout->addWidget(searchButton);
    actionLayout->addWidget(resetButton);
    actionLayout->addSpacing(12);
    actionLayout->addWidget(refreshButton);
    actionLayout->addWidget(addButton);
    actionLayout->addWidget(editButton);
    actionLayout->addWidget(deleteButton);
    rootLayout->addLayout(actionLayout);

    m_model = new PatientTableModel(DatabaseManager::instance().database(), this);
    m_proxyModel = new QSortFilterProxyModel(this);
    m_proxyModel->setSourceModel(m_model);
    m_proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_proxyModel->setFilterKeyColumn(-1);
    m_proxyModel->setDynamicSortFilter(true);

    m_tableView = new QTableView(this);
    m_tableView->setModel(m_proxyModel);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->setSortingEnabled(true);
    m_tableView->setWordWrap(false);
    m_tableView->setTextElideMode(Qt::ElideRight);
    m_tableView->verticalHeader()->setVisible(false);
    m_tableView->verticalHeader()->setDefaultSectionSize(38);
    m_tableView->horizontalHeader()->setHighlightSections(false);
    m_tableView->horizontalHeader()->setMinimumSectionSize(70);

    const int nameColumn = m_model->fieldIndex(QStringLiteral("name"));
    const int idCardColumn = m_model->fieldIndex(QStringLiteral("id_card"));
    const int mobileColumn = m_model->fieldIndex(QStringLiteral("mobilephone"));
    const int createdColumn = m_model->fieldIndex(QStringLiteral("created_timestamp"));

    m_tableView->setColumnHidden(createdColumn, true);
    for (int column = 0; column < m_model->columnCount(); ++column) {
        m_tableView->horizontalHeader()->setSectionResizeMode(
            column, QHeaderView::ResizeToContents);
    }
    if (nameColumn >= 0) {
        m_tableView->horizontalHeader()->setSectionResizeMode(
            nameColumn, QHeaderView::Stretch);
    }
    if (idCardColumn >= 0) {
        m_tableView->horizontalHeader()->setSectionResizeMode(
            idCardColumn, QHeaderView::Stretch);
    }
    if (mobileColumn >= 0) {
        m_tableView->horizontalHeader()->setSectionResizeMode(
            mobileColumn, QHeaderView::ResizeToContents);
    }

    rootLayout->addWidget(m_tableView, 1);

    QHBoxLayout *statusLayout = new QHBoxLayout();
    m_resultLabel = new QLabel(this);
    m_resultLabel->setObjectName(QStringLiteral("MutedLabel"));
    statusLayout->addWidget(m_resultLabel);
    statusLayout->addStretch(1);
    QLabel *selectionHint = new QLabel(
        QString::fromUtf8(u8"双击记录可直接修改"), this);
    selectionHint->setObjectName(QStringLiteral("MutedLabel"));
    statusLayout->addWidget(selectionHint);
    rootLayout->addLayout(statusLayout);

    connect(backButton, &QPushButton::clicked, this, &PatientPage::backRequested);
    connect(searchButton, &QPushButton::clicked, this, &PatientPage::applyFilter);
    connect(resetButton, &QPushButton::clicked, this, &PatientPage::clearFilter);
    connect(refreshButton, &QPushButton::clicked, this, &PatientPage::refreshData);
    connect(addButton, &QPushButton::clicked, this, &PatientPage::addPatient);
    connect(editButton, &QPushButton::clicked, this, &PatientPage::editSelectedPatient);
    connect(deleteButton, &QPushButton::clicked, this, &PatientPage::deleteSelectedPatient);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &PatientPage::applyFilter);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &PatientPage::applyFilter);
    connect(m_tableView, &QTableView::doubleClicked,
            this, &PatientPage::editSelectedPatient);
    connect(m_proxyModel, &QSortFilterProxyModel::rowsInserted,
            this, &PatientPage::updateResultStatus);
    connect(m_proxyModel, &QSortFilterProxyModel::rowsRemoved,
            this, &PatientPage::updateResultStatus);
    connect(m_proxyModel, &QSortFilterProxyModel::modelReset,
            this, &PatientPage::updateResultStatus);

    refreshData();
}

void PatientPage::setCurrentUser(int userId, const QString &username)
{
    m_currentUserId = userId;
    m_currentUsername = username;
}

void PatientPage::refreshData()
{
    if (!m_model->refresh()) {
        m_resultLabel->setText(
            QString::fromUtf8(u8"读取患者数据失败：%1").arg(m_model->lastError().text()));
        m_resultLabel->setStyleSheet(QStringLiteral("color: #B42318;"));
        return;
    }

    m_resultLabel->setStyleSheet(QString());
    applyFilter();
}

void PatientPage::addPatient()
{
    PatientDialog dialog(DatabaseManager::instance().database(), -1, this);
    if (dialog.exec() == QDialog::Accepted) {
        logAction(
            QString::fromUtf8(u8"新增患者"),
            QString::fromUtf8(u8"患者ID：%1").arg(dialog.patientId()));
        refreshData();
    }
}

void PatientPage::editSelectedPatient()
{
    const int patientId = selectedPatientId();
    if (patientId <= 0) {
        m_resultLabel->setText(QString::fromUtf8(u8"请先选择要修改的患者记录。"));
        m_resultLabel->setStyleSheet(QStringLiteral("color: #B54708;"));
        return;
    }

    PatientDialog dialog(DatabaseManager::instance().database(), patientId, this);
    if (dialog.exec() == QDialog::Accepted) {
        logAction(
            QString::fromUtf8(u8"修改患者"),
            QString::fromUtf8(u8"患者ID：%1").arg(patientId));
        refreshData();
    }
}

void PatientPage::deleteSelectedPatient()
{
    const int patientId = selectedPatientId();
    if (patientId <= 0) {
        m_resultLabel->setText(QString::fromUtf8(u8"请先选择要删除的患者记录。"));
        m_resultLabel->setStyleSheet(QStringLiteral("color: #B54708;"));
        return;
    }

    QSqlQuery recordQuery(DatabaseManager::instance().database());
    recordQuery.prepare(QStringLiteral(
        "SELECT name, id_card FROM patients WHERE id = ?"));
    recordQuery.addBindValue(patientId);
    if (!recordQuery.exec() || !recordQuery.next()) {
        QMessageBox::critical(
            this,
            QString::fromUtf8(u8"删除失败"),
            QString::fromUtf8(u8"无法读取待删除记录：%1").arg(recordQuery.lastError().text()));
        return;
    }

    const QString patientName = recordQuery.value(0).toString();
    const QString idCard = recordQuery.value(1).toString();
    const QMessageBox::StandardButton answer = QMessageBox::question(
        this,
        QString::fromUtf8(u8"确认删除"),
        QString::fromUtf8(u8"确定删除患者“%1”（身份证号：%2）吗？\n\n此操作不可撤销。")
            .arg(patientName, idCard),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);
    if (answer != QMessageBox::Yes) {
        m_resultLabel->setText(QString::fromUtf8(u8"已取消删除，记录保持不变。"));
        m_resultLabel->setStyleSheet(QStringLiteral("color: #5F737C;"));
        return;
    }

    QSqlDatabase database = DatabaseManager::instance().database();
    if (!database.transaction()) {
        QMessageBox::critical(
            this,
            QString::fromUtf8(u8"删除失败"),
            QString::fromUtf8(u8"无法开始数据库事务：%1").arg(database.lastError().text()));
        return;
    }

    QSqlQuery deleteQuery(database);
    deleteQuery.prepare(QStringLiteral("DELETE FROM patients WHERE id = ?"));
    deleteQuery.addBindValue(patientId);
    if (!deleteQuery.exec() || deleteQuery.numRowsAffected() != 1) {
        database.rollback();
        QMessageBox::critical(
            this,
            QString::fromUtf8(u8"删除失败"),
            QString::fromUtf8(u8"删除记录失败：%1").arg(deleteQuery.lastError().text()));
        return;
    }

    if (!database.commit()) {
        database.rollback();
        QMessageBox::critical(
            this,
            QString::fromUtf8(u8"删除失败"),
            QString::fromUtf8(u8"提交删除操作失败：%1").arg(database.lastError().text()));
        return;
    }

    logAction(
        QString::fromUtf8(u8"删除患者"),
        QString::fromUtf8(u8"患者ID：%1；姓名：%2").arg(patientId).arg(patientName));
    refreshData();
    m_resultLabel->setStyleSheet(QString());
}

void PatientPage::applyFilter()
{
    const QString filterText = m_searchEdit->text().trimmed();
    m_proxyModel->setFilterFixedString(filterText);
    if (!filterText.isEmpty() && m_proxyModel->rowCount() > 0) {
        m_tableView->selectRow(0);
    }
    updateResultStatus();
}

void PatientPage::clearFilter()
{
    m_searchEdit->clear();
    applyFilter();
    m_searchEdit->setFocus();
}

void PatientPage::updateResultStatus()
{
    const int visibleCount = m_proxyModel->rowCount();
    const int totalCount = m_model->rowCount();
    if (!m_searchEdit->text().trimmed().isEmpty() && visibleCount == 0) {
        m_resultLabel->setText(
            QString::fromUtf8(u8"未找到匹配记录。当前共有 %1 条患者记录。").arg(totalCount));
        m_resultLabel->setStyleSheet(QStringLiteral("color: #B54708;"));
        return;
    }

    m_resultLabel->setText(
        QString::fromUtf8(u8"显示 %1 条记录，数据库中共 %2 条患者记录。")
            .arg(visibleCount)
            .arg(totalCount));
    m_resultLabel->setStyleSheet(QString());
}

int PatientPage::selectedPatientId() const
{
    const QModelIndex proxyIndex = m_tableView->currentIndex();
    if (!proxyIndex.isValid()) {
        return -1;
    }

    const QModelIndex sourceIndex = m_proxyModel->mapToSource(proxyIndex);
    const int idColumn = m_model->fieldIndex(QStringLiteral("id"));
    if (idColumn < 0) {
        return -1;
    }
    return m_model->data(m_model->index(sourceIndex.row(), idColumn)).toInt();
}

void PatientPage::logAction(const QString &event, const QString &details)
{
    DatabaseManager::instance().logOperation(
        m_currentUserId, m_currentUsername, event, details);
}
