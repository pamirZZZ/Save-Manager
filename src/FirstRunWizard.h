#pragma once

#include "SaveEntry.h"

#include <QList>
#include <QWizard>

class QLineEdit;
class QListWidget;

// 首次启动的导览向导：定位 Documents 并选择存档文件夹。
class FirstRunWizard : public QWizard {
    Q_OBJECT
public:
    explicit FirstRunWizard(QWidget* parent = nullptr);

    QList<SaveEntry> selectedSaves() const;
    QString documentsDir() const;

private:
    QLineEdit* m_docEdit = nullptr;
    QListWidget* m_list = nullptr;
};
