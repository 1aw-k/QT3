#ifndef LOGPAGE_H
#define LOGPAGE_H

#include <QWidget>

class QLabel;
class QSqlQueryModel;
class QTableView;

class LogPage : public QWidget
{
    Q_OBJECT

public:
    explicit LogPage(QWidget *parent = nullptr);

    void refreshData();

signals:
    void backRequested();

private:
    QSqlQueryModel *m_model;
    QTableView *m_tableView;
    QLabel *m_statusLabel;
};

#endif // LOGPAGE_H
