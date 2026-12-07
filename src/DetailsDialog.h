#pragma once

#include "SaveEntry.h"

#include <QDialog>

// 存档的详细信息：属性与备份历史。
class DetailsDialog : public QDialog {
    Q_OBJECT
public:
    DetailsDialog(const SaveEntry& e, QWidget* parent = nullptr);
};
