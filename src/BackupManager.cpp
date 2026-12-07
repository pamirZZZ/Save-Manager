#include "BackupManager.h"
#include "Config.h"
#include "Util.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>

QString BackupManager::effectiveBackupDir() {
    return Config::instance().resolvedBackupDir();
}

static bool clearDirContents(const QString& path, QString* err) {
    QDir d(path);
    if (!d.exists())
        return true;
    const QFileInfoList entries = d.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot);
    for (const QFileInfo& fi : entries) {
        if (fi.isDir()) {
            if (!QDir(fi.absoluteFilePath()).removeRecursively()) {
                if (err) *err = QStringLiteral("无法删除：") + fi.absoluteFilePath();
                return false;
            }
        } else {
            QFile::setPermissions(fi.absoluteFilePath(),
                QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                QFileDevice::ReadUser | QFileDevice::WriteUser);
            if (!QFile::remove(fi.absoluteFilePath())) {
                if (err) *err = QStringLiteral("无法删除：") + fi.absoluteFilePath();
                return false;
            }
        }
    }
    return true;
}

QString BackupManager::backup(const SaveEntry& e, bool overwriteLatest, QString* err) {
    if (e.path.isEmpty() || !QFileInfo(e.path).isDir()) {
        if (err) *err = QStringLiteral("存档文件夹不存在：") + e.path;
        return QString();
    }
    const QString root = effectiveBackupDir();
    const QString nameFolder = QDir(root).filePath(Util::sanitizeName(e.name));

    if (overwriteLatest) {
        const QStringList baks = backupsFor(e);
        if (!baks.isEmpty()) {
            const QString dest = baks.first();
            if (!clearDirContents(dest, err))
                return QString();
            if (!Util::copyDir(e.path, dest, err))
                return QString();
            return dest;
        }
    }

    const QString ts = QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd_HH-mm-ss"));
    const QString dest = QDir(nameFolder).filePath(ts);
    if (!Util::copyDir(e.path, dest, err))
        return QString();
    return dest;
}

QStringList BackupManager::backupsFor(const SaveEntry& e) {
    const QString base = QDir(effectiveBackupDir()).filePath(Util::sanitizeName(e.name));
    const QDir d(base);
    if (!d.exists())
        return {};
    QStringList list;
    const QFileInfoList entries = d.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name | QDir::Reversed);
    for (const QFileInfo& fi : entries)
        list << fi.absoluteFilePath();
    return list;
}

bool BackupManager::replaceWithBackup(const SaveEntry& e, const QString& backupPath, QString* err) {
    if (!QFileInfo(backupPath).isDir()) {
        if (err) *err = QStringLiteral("备份文件夹不存在：") + backupPath;
        return false;
    }
    if (e.path.isEmpty()) {
        if (err) *err = QStringLiteral("当前存档路径为空。");
        return false;
    }

    QDir cur(e.path);
    if (cur.exists()) {
        if (!clearDirContents(e.path, err))
            return false;
    } else {
        QDir().mkpath(e.path);
    }

    return Util::copyDir(backupPath, e.path, err);
}

bool BackupManager::copyTo(const SaveEntry& e, const QString& dest, QString* err) {
    return Util::copyDir(e.path, dest, err);
}

bool BackupManager::transfer(SaveEntry& e, const QString& newPath, QString* err) {
    if (!Util::moveDir(e.path, newPath, err))
        return false;
    e.path = QDir::fromNativeSeparators(newPath);
    return true;
}

int BackupManager::backupAll(const QList<SaveEntry>& saves, int mode, QString* lastErr) {
    int ok = 0;
    for (const SaveEntry& e : saves) {
        QString err;
        const bool overwrite = (mode == 2);
        if (backup(e, overwrite, &err).isEmpty()) {
            if (lastErr) *lastErr = err;
        } else {
            ++ok;
        }
    }
    return ok;
}
