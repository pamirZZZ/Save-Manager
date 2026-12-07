#pragma once

#include "SaveEntry.h"

#include <QDialog>

class QLineEdit;

// 存档条目的属性编辑：列表名、关联游戏、文件夹位置、自定义图标。
class PropertiesDialog : public QDialog {
    Q_OBJECT
public:
    PropertiesDialog(const SaveEntry& e, QWidget* parent = nullptr);

    SaveEntry entry() const;

private slots:
    void browsePath();
    void browseIcon();

private:
    QLineEdit* m_name = nullptr;
    QLineEdit* m_game = nullptr;
    QLineEdit* m_path = nullptr;
    QLineEdit* m_icon = nullptr;
    SaveEntry m_entry;
};
