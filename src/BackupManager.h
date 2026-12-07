#pragma once

#include "SaveEntry.h"

#include <QList>
#include <QString>
#include <QStringList>

// 存档文件夹的备份、替换、恢复、复制、转移操作。
class BackupManager {
public:
    static QString effectiveBackupDir();

    // 备份一份存档。overwriteLatest=false 创建新时间戳备份；true 覆盖最近一次备份。
    static QString backup(const SaveEntry& e, bool overwriteLatest, QString* err = nullptr);

    // 该存档已有的备份目录列表（按时间倒序）。
    static QStringList backupsFor(const SaveEntry& e);

    // 用备份覆盖当前存档（先清空当前内容，再复制备份内容）。用于替换与恢复。
    static bool replaceWithBackup(const SaveEntry& e, const QString& backupPath, QString* err = nullptr);

    // 复制存档到指定位置。
    static bool copyTo(const SaveEntry& e, const QString& dest, QString* err = nullptr);

    // 转移（移动）存档到新位置，成功后更新 e.path。
    static bool transfer(SaveEntry& e, const QString& newPath, QString* err = nullptr);

    // 批量备份。mode：0/1 创建新备份，2 覆盖旧备份。
    static int backupAll(const QList<SaveEntry>& saves, int mode, QString* lastErr = nullptr);
};
