#pragma once

#include "SimpleIni.h"
#include "SaveEntry.h"

#include <QList>
#include <QString>

// 应用程序配置，读写 exe 同目录下的 SaveManager.cfg。
class Config {
public:
    static Config& instance();

    bool load(QString* err = nullptr);
    bool save(QString* err = nullptr);

    QString filePath() const;
    QString resolvedBackupDir() const; // 空 BackupDir 时返回默认目录（exe 同级 backup）

    // General
    QString documentsDir() const;
    void setDocumentsDir(const QString& v);

    QString backupDir() const;
    void setBackupDir(const QString& v);

    int scheduleMode() const;    // 0 关闭 1 每天 2 每小时 3 每周 4 每月 5 启动时
    void setScheduleMode(int v);

    QString scheduleTime() const;
    void setScheduleTime(const QString& v);

    int scheduleDay() const;
    void setScheduleDay(int v);

    int scheduleDayOfMonth() const;
    void setScheduleDayOfMonth(int v);

    int language() const;        // 0 中文 1 English
    void setLanguage(int v);

    int backupMode() const;      // 0 每次询问 1 创建新备份 2 覆盖旧备份
    void setBackupMode(int v);

    int closeAction() const;     // 0 退出 1 最小化到托盘 2 每次询问
    void setCloseAction(int v);

    bool trayHintShown() const;  // 是否已显示过托盘提示（仅首次最小化显示一次）
    void setTrayHintShown(bool v);

    bool firstRun() const;
    void setFirstRun(bool v);

    // 存档列表
    QList<SaveEntry> saves() const;
    void setSaves(const QList<SaveEntry>& saves);

private:
    Config();
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;

    SimpleIni m_ini;
    QString m_path;
    static Config* s_inst;
};
