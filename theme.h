#ifndef THEME_H
#define THEME_H

#include <QString>

inline QString appStyleSheet()
{
    return QStringLiteral(R"QSS(
QWidget {
    color: #172B36;
    font-family: "Microsoft YaHei UI", "Microsoft YaHei", sans-serif;
    font-size: 14px;
}

QMainWindow, QWidget#AppBackground {
    background: #F3F6F7;
}

QLabel#BrandLabel {
    color: #0F766E;
    font-size: 14px;
    font-weight: 700;
}

QLabel#PageTitle {
    color: #102A33;
    font-size: 28px;
    font-weight: 700;
}

QLabel#SectionTitle {
    color: #102A33;
    font-size: 20px;
    font-weight: 700;
}

QLabel#MutedLabel {
    color: #5F737C;
    font-size: 13px;
}

QLabel#ErrorLabel {
    color: #B42318;
    background: #FEF3F2;
    border: 1px solid #FECDCA;
    border-radius: 6px;
    padding: 8px 10px;
}

QFrame#LoginCard, QFrame[card="true"] {
    background: #FFFFFF;
    border: 1px solid #DCE5E8;
    border-radius: 8px;
}

QLineEdit, QComboBox, QDateEdit, QSpinBox, QDoubleSpinBox {
    min-height: 36px;
    background: #FFFFFF;
    border: 1px solid #C9D5DA;
    border-radius: 6px;
    padding: 0 10px;
    selection-background-color: #0F766E;
}

QLineEdit:focus, QComboBox:focus, QDateEdit:focus,
QSpinBox:focus, QDoubleSpinBox:focus {
    border: 2px solid #0F766E;
}

QPushButton {
    min-height: 36px;
    padding: 0 14px;
    background: #FFFFFF;
    border: 1px solid #C9D5DA;
    border-radius: 6px;
    font-weight: 600;
}

QPushButton:hover {
    background: #F0F7F6;
    border-color: #83B7B1;
}

QPushButton:pressed {
    background: #E4F1EF;
}

QPushButton:disabled {
    color: #8B9BA2;
    background: #EEF2F3;
}

QPushButton[role="primary"] {
    color: #FFFFFF;
    background: #0F766E;
    border-color: #0F766E;
}

QPushButton[role="primary"]:hover {
    background: #0B625C;
}

QPushButton[role="danger"] {
    color: #B42318;
    background: #FFF8F7;
    border-color: #F1B8B2;
}

QPushButton[role="danger"]:hover {
    background: #FEE4E2;
}

QPushButton#LargeAction {
    min-height: 92px;
    padding: 16px 20px;
    text-align: left;
    color: #102A33;
    background: #FFFFFF;
    border: 1px solid #DCE5E8;
    border-radius: 8px;
    font-size: 17px;
    font-weight: 700;
}

QPushButton#LargeAction:hover {
    background: #F7FBFA;
    border-color: #0F766E;
}

QTableView {
    color: #172B36;
    background-color: #FFFFFF;
    alternate-background-color: #F7FAFA;
    border: 1px solid #DCE5E8;
    border-radius: 6px;
    gridline-color: #E7EDEF;
    selection-background-color: #D7EEEA;
    selection-color: #102A33;
}

QTableView::item {
    color: #172B36;
    background-color: #FFFFFF;
    padding: 4px 6px;
}

QTableView::item:alternate {
    background-color: #F7FAFA;
}

QTableView::item:selected {
    color: #102A33;
    background-color: #D7EEEA;
}

QTableView QTableCornerButton::section {
    background-color: #EAF0F1;
    border: none;
}

QHeaderView::section {
    min-height: 38px;
    padding: 0 8px;
    color: #334E59;
    background: #EAF0F1;
    border: none;
    border-right: 1px solid #D4DEE1;
    border-bottom: 1px solid #D4DEE1;
    font-weight: 700;
}

QToolBar {
    spacing: 6px;
    padding: 8px 24px;
    background: #FFFFFF;
    border: none;
    border-bottom: 1px solid #DCE5E8;
}

QToolButton {
    min-height: 34px;
    padding: 0 12px;
    border-radius: 6px;
    font-weight: 600;
}

QToolButton:hover {
    background: #EAF0F1;
}

QStatusBar {
    background: #FFFFFF;
    border-top: 1px solid #DCE5E8;
}

QStatusBar QLabel {
    color: #5F737C;
    padding: 0 8px;
}

QDialog {
    background: #F3F6F7;
}

QMessageBox {
    background: #F3F6F7;
}
)QSS");
}

#endif // THEME_H
