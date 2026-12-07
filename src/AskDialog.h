#pragma once

#include <QDialog>
#include <QList>
#include <QStringList>

class QRadioButton;
class QCheckBox;

// 通用选择对话框：若干单选选项 + 可选的“保持此选择”复选框。
class AskDialog : public QDialog {
    Q_OBJECT
public:
    AskDialog(const QString& title, const QString& question,
              const QStringList& options, int defaultIndex = 0,
              const QString& keepText = QString(), QWidget* parent = nullptr);

    int choice() const;          // 选中的选项下标
    bool keepChoice() const;     // 是否勾选了“保持此选择”

private:
    QList<QRadioButton*> m_radios;
    QCheckBox* m_keep = nullptr;
};
