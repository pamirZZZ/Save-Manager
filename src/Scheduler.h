#pragma once

#include <QDateTime>
#include <QObject>
#include <QTimer>

// 按配置定时触发自动备份。使用周期性校验，避免长间隔溢出。
class Scheduler : public QObject {
    Q_OBJECT
public:
    explicit Scheduler(QObject* parent = nullptr);

    void start();                 // 读取配置并开始周期检查
    void stop();
    bool runStartupBackup();      // 若模式为“启动时”，立即备份一次并返回 true

    static QDateTime nextRunTime(); // 下一次备份时间；无效表示未启用

signals:
    void backupTriggered(int okCount);

private slots:
    void onTick();

private:
    QTimer m_timer;
    QDateTime m_next;
};
