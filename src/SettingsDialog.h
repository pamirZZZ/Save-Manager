#pragma once

#include <QDialog>

class QComboBox;
class QTimeEdit;
class QSpinBox;
class QLineEdit;

// 软件设置：自动备份计划、备份位置、语言、备份覆盖方式、关闭动作。
class SettingsDialog : public QDialog {
    Q_OBJECT
public:
    explicit SettingsDialog(QWidget* parent = nullptr);

private slots:
    void onAccept();

private:
    QComboBox* m_mode = nullptr;
    QTimeEdit* m_time = nullptr;
    QComboBox* m_day = nullptr;
    QSpinBox* m_dom = nullptr;
    QLineEdit* m_backupDir = nullptr;
    QComboBox* m_lang = nullptr;
    QComboBox* m_backupMode = nullptr;
    QComboBox* m_closeAction = nullptr;
};
