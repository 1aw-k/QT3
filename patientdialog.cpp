#include "patientdialog.h"

#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDateTime>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QSqlError>
#include <QSqlQuery>
#include <QSpinBox>
#include <QVariant>
#include <QVBoxLayout>

PatientDialog::PatientDialog(const QSqlDatabase &database, int patientId, QWidget *parent)
    : QDialog(parent)
    , m_database(database)
    , m_patientId(patientId)
    , m_nameEdit(nullptr)
    , m_idCardEdit(nullptr)
    , m_sexCombo(nullptr)
    , m_birthDateEdit(nullptr)
    , m_heightSpinBox(nullptr)
    , m_weightSpinBox(nullptr)
    , m_mobileEdit(nullptr)
    , m_ageSpinBox(nullptr)
    , m_errorLabel(nullptr)
    , m_saveButton(nullptr)
{
    setWindowTitle(
        m_patientId > 0
            ? QString::fromUtf8(u8"修改患者信息")
            : QString::fromUtf8(u8"新增患者信息"));
    setModal(true);
    resize(560, 570);

    QVBoxLayout *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(28, 24, 28, 24);
    rootLayout->setSpacing(16);

    QLabel *titleLabel = new QLabel(
        m_patientId > 0
            ? QString::fromUtf8(u8"修改患者档案")
            : QString::fromUtf8(u8"建立患者档案"),
        this);
    titleLabel->setObjectName(QStringLiteral("SectionTitle"));
    rootLayout->addWidget(titleLabel);

    QLabel *helperLabel = new QLabel(
        QString::fromUtf8(u8"姓名和身份证号必填，身份证号在数据库中必须唯一。"), this);
    helperLabel->setObjectName(QStringLiteral("MutedLabel"));
    helperLabel->setWordWrap(true);
    rootLayout->addWidget(helperLabel);

    QFormLayout *formLayout = new QFormLayout();
    formLayout->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    formLayout->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
    formLayout->setHorizontalSpacing(18);
    formLayout->setVerticalSpacing(11);

    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText(QString::fromUtf8(u8"请输入患者姓名"));
    formLayout->addRow(QString::fromUtf8(u8"姓名 *"), m_nameEdit);

    m_idCardEdit = new QLineEdit(this);
    m_idCardEdit->setPlaceholderText(QString::fromUtf8(u8"15 位或 18 位身份证号"));
    m_idCardEdit->setMaxLength(18);
    formLayout->addRow(QString::fromUtf8(u8"身份证号 *"), m_idCardEdit);

    m_sexCombo = new QComboBox(this);
    m_sexCombo->addItem(QString::fromUtf8(u8"男"), 0);
    m_sexCombo->addItem(QString::fromUtf8(u8"女"), 1);
    m_sexCombo->addItem(QString::fromUtf8(u8"未知"), 2);
    formLayout->addRow(QString::fromUtf8(u8"性别"), m_sexCombo);

    m_birthDateEdit = new QDateEdit(this);
    m_birthDateEdit->setCalendarPopup(true);
    m_birthDateEdit->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
    m_birthDateEdit->setDate(QDate::currentDate().addYears(-30));
    m_birthDateEdit->setMaximumDate(QDate::currentDate());
    formLayout->addRow(QString::fromUtf8(u8"出生日期"), m_birthDateEdit);

    m_heightSpinBox = new QDoubleSpinBox(this);
    m_heightSpinBox->setRange(0.0, 250.0);
    m_heightSpinBox->setDecimals(1);
    m_heightSpinBox->setSingleStep(0.5);
    m_heightSpinBox->setSuffix(QString::fromUtf8(u8" cm"));
    m_heightSpinBox->setSpecialValueText(QString::fromUtf8(u8"未填写"));
    formLayout->addRow(QString::fromUtf8(u8"身高"), m_heightSpinBox);

    m_weightSpinBox = new QDoubleSpinBox(this);
    m_weightSpinBox->setRange(0.0, 350.0);
    m_weightSpinBox->setDecimals(1);
    m_weightSpinBox->setSingleStep(0.5);
    m_weightSpinBox->setSuffix(QString::fromUtf8(u8" kg"));
    m_weightSpinBox->setSpecialValueText(QString::fromUtf8(u8"未填写"));
    formLayout->addRow(QString::fromUtf8(u8"体重"), m_weightSpinBox);

    m_mobileEdit = new QLineEdit(this);
    m_mobileEdit->setPlaceholderText(QString::fromUtf8(u8"11 位手机号，可不填写"));
    m_mobileEdit->setMaxLength(11);
    formLayout->addRow(QString::fromUtf8(u8"手机号"), m_mobileEdit);

    m_ageSpinBox = new QSpinBox(this);
    m_ageSpinBox->setRange(0, 150);
    m_ageSpinBox->setSuffix(QString::fromUtf8(u8" 岁"));
    m_ageSpinBox->setSpecialValueText(QString::fromUtf8(u8"按出生日期计算"));
    formLayout->addRow(QString::fromUtf8(u8"年龄"), m_ageSpinBox);

    rootLayout->addLayout(formLayout);

    m_errorLabel = new QLabel(this);
    m_errorLabel->setObjectName(QStringLiteral("ErrorLabel"));
    m_errorLabel->setWordWrap(true);
    m_errorLabel->hide();
    rootLayout->addWidget(m_errorLabel);

    rootLayout->addStretch(1);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch(1);
    QPushButton *cancelButton = new QPushButton(QString::fromUtf8(u8"取消"), this);
    m_saveButton = new QPushButton(QString::fromUtf8(u8"保存"), this);
    m_saveButton->setProperty("role", QStringLiteral("primary"));
    m_saveButton->setMinimumWidth(96);
    cancelButton->setMinimumWidth(96);
    cancelButton->setAutoDefault(false);
    m_saveButton->setDefault(true);
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(m_saveButton);
    rootLayout->addLayout(buttonLayout);

    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_saveButton, &QPushButton::clicked, this, &PatientDialog::savePatient);
    connect(m_birthDateEdit, &QDateEdit::dateChanged,
            this, &PatientDialog::updateAgeFromBirthDate);
    connect(m_nameEdit, &QLineEdit::textEdited, this, [this]() {
        m_errorLabel->hide();
    });
    connect(m_idCardEdit, &QLineEdit::textEdited, this, [this]() {
        m_errorLabel->hide();
    });

    if (m_patientId > 0) {
        loadPatient();
    } else {
        m_nameEdit->setFocus();
    }
}

int PatientDialog::patientId() const
{
    return m_patientId;
}

void PatientDialog::savePatient()
{
    m_errorLabel->hide();
    if (!validatePatientData()) {
        return;
    }

    if (!m_database.transaction()) {
        showValidationError(
            QString::fromUtf8(u8"无法开始数据库事务：%1").arg(m_database.lastError().text()));
        return;
    }

    QSqlQuery query(m_database);
    if (m_patientId > 0) {
        query.prepare(QStringLiteral(
            "UPDATE patients SET id_card = ?, name = ?, sex = ?, dob = ?, "
            "height = ?, weight = ?, mobilephone = ?, age = ? WHERE id = ?"));
    } else {
        query.prepare(QStringLiteral(
            "INSERT INTO patients(id_card, name, sex, dob, height, weight, "
            "mobilephone, age, created_timestamp) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)"));
    }

    query.addBindValue(m_idCardEdit->text().trimmed().toUpper());
    query.addBindValue(m_nameEdit->text().trimmed());
    query.addBindValue(m_sexCombo->currentData().toInt());
    query.addBindValue(m_birthDateEdit->date().toString(QStringLiteral("yyyy-MM-dd")));
    query.addBindValue(
        m_heightSpinBox->value() > 0.0 ? QVariant(m_heightSpinBox->value()) : QVariant());
    query.addBindValue(
        m_weightSpinBox->value() > 0.0 ? QVariant(m_weightSpinBox->value()) : QVariant());
    query.addBindValue(
        m_mobileEdit->text().trimmed().isEmpty()
            ? QVariant()
            : QVariant(m_mobileEdit->text().trimmed()));
    query.addBindValue(m_ageSpinBox->value());

    if (m_patientId > 0) {
        query.addBindValue(m_patientId);
    } else {
        query.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));
    }

    if (!query.exec()) {
        m_database.rollback();
        if (query.lastError().nativeErrorCode() == QStringLiteral("19")) {
            showValidationError(
                QString::fromUtf8(u8"身份证号已存在，请检查后重新输入。"), m_idCardEdit);
        } else {
            showValidationError(
                QString::fromUtf8(u8"保存失败：%1").arg(query.lastError().text()));
        }
        return;
    }

    if (m_patientId <= 0) {
        m_patientId = query.lastInsertId().toInt();
    }

    if (!m_database.commit()) {
        m_database.rollback();
        showValidationError(
            QString::fromUtf8(u8"提交数据库事务失败：%1").arg(m_database.lastError().text()));
        return;
    }

    accept();
}

void PatientDialog::updateAgeFromBirthDate()
{
    m_ageSpinBox->setValue(calculateAge(m_birthDateEdit->date()));
}

void PatientDialog::loadPatient()
{
    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(
        "SELECT id_card, name, sex, dob, height, weight, mobilephone, age "
        "FROM patients WHERE id = ?"));
    query.addBindValue(m_patientId);
    if (!query.exec() || !query.next()) {
        QMessageBox::critical(
            this,
            QString::fromUtf8(u8"读取失败"),
            QString::fromUtf8(u8"无法读取患者记录：%1").arg(query.lastError().text()));
        reject();
        return;
    }

    m_idCardEdit->setText(query.value(0).toString());
    m_nameEdit->setText(query.value(1).toString());
    const int sexIndex = m_sexCombo->findData(query.value(2).toInt());
    m_sexCombo->setCurrentIndex(sexIndex >= 0 ? sexIndex : 2);

    const QDate birthDate =
        QDate::fromString(query.value(3).toString(), QStringLiteral("yyyy-MM-dd"));
    if (birthDate.isValid()) {
        m_birthDateEdit->setDate(birthDate);
    }
    m_heightSpinBox->setValue(query.value(4).isNull() ? 0.0 : query.value(4).toDouble());
    m_weightSpinBox->setValue(query.value(5).isNull() ? 0.0 : query.value(5).toDouble());
    m_mobileEdit->setText(query.value(6).toString());
    m_ageSpinBox->setValue(query.value(7).isNull() ? 0 : query.value(7).toInt());

    m_nameEdit->setFocus();
    m_nameEdit->selectAll();
}

void PatientDialog::showValidationError(const QString &message, QWidget *focusWidget)
{
    m_errorLabel->setText(message);
    m_errorLabel->show();
    if (focusWidget) {
        focusWidget->setFocus();
    }
}

bool PatientDialog::validatePatientData()
{
    const QString name = m_nameEdit->text().trimmed();
    const QString idCard = m_idCardEdit->text().trimmed();
    const QString mobile = m_mobileEdit->text().trimmed();

    if (name.isEmpty()) {
        showValidationError(QString::fromUtf8(u8"姓名不能为空。"), m_nameEdit);
        return false;
    }

    static const QRegularExpression idCardPattern(
        QStringLiteral("^(?:[0-9]{15}|[0-9]{17}[0-9Xx])$"));
    if (!idCardPattern.match(idCard).hasMatch()) {
        showValidationError(
            QString::fromUtf8(u8"身份证号必须是 15 位，或 18 位且最后一位可为 X。"),
            m_idCardEdit);
        return false;
    }

    static const QRegularExpression mobilePattern(QStringLiteral("^1[0-9]{10}$"));
    if (!mobile.isEmpty() && !mobilePattern.match(mobile).hasMatch()) {
        showValidationError(
            QString::fromUtf8(u8"手机号必须是 11 位数字并以 1 开头。"), m_mobileEdit);
        return false;
    }

    if (patientIdCardExists(idCard.toUpper())) {
        showValidationError(
            QString::fromUtf8(u8"身份证号已存在，请检查后重新输入。"), m_idCardEdit);
        return false;
    }

    if (m_ageSpinBox->value() == 0) {
        m_ageSpinBox->setValue(calculateAge(m_birthDateEdit->date()));
    }

    return true;
}

bool PatientDialog::patientIdCardExists(const QString &idCard)
{
    QSqlQuery query(m_database);
    if (m_patientId > 0) {
        query.prepare(QStringLiteral(
            "SELECT id FROM patients WHERE UPPER(id_card) = ? AND id <> ?"));
        query.addBindValue(idCard);
        query.addBindValue(m_patientId);
    } else {
        query.prepare(QStringLiteral(
            "SELECT id FROM patients WHERE UPPER(id_card) = ?"));
        query.addBindValue(idCard);
    }

    if (!query.exec()) {
        showValidationError(
            QString::fromUtf8(u8"检查身份证号失败：%1").arg(query.lastError().text()));
        return true;
    }
    return query.next();
}

int PatientDialog::calculateAge(const QDate &birthDate) const
{
    if (!birthDate.isValid()) {
        return 0;
    }

    QDate today = QDate::currentDate();
    int age = today.year() - birthDate.year();
    if (today.month() < birthDate.month()
        || (today.month() == birthDate.month() && today.day() < birthDate.day())) {
        --age;
    }
    return qMax(0, age);
}
