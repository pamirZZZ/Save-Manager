#include "Scheduler.h"
#include "BackupManager.h"
#include "Config.h"

#include <QTime>

Scheduler::Scheduler(QObject* parent) : QObject(parent) {
    m_timer.setInterval(60 * 1000);
    connect(&m_timer, &QTimer::timeout, this, &Scheduler::onTick);
}

void Scheduler::start() {
    m_timer.stop();
    m_next = nextRunTime();
    if (m_next.isValid())
        m_timer.start();
}

void Scheduler::stop() {
    m_timer.stop();
}

bool Scheduler::runStartupBackup() {
    if (Config::instance().scheduleMode() != 5)
        return false;
    QString err;
    const int ok = BackupManager::backupAll(Config::instance().saves(), Config::instance().backupMode(), &err);
    emit backupTriggered(ok);
    return true;
}

void Scheduler::onTick() {
    if (!m_next.isValid())
        return;
    if (QDateTime::currentDateTime() >= m_next) {
        QString err;
        const int ok = BackupManager::backupAll(Config::instance().saves(), Config::instance().backupMode(), &err);
        emit backupTriggered(ok);
        m_next = nextRunTime();
        if (!m_next.isValid())
            m_timer.stop();
    }
}

QDateTime Scheduler::nextRunTime() {
    const int mode = Config::instance().scheduleMode();
    const QDateTime now = QDateTime::currentDateTime();

    QTime t = QTime::fromString(Config::instance().scheduleTime(), QStringLiteral("HH:mm"));
    if (!t.isValid())
        t = QTime(3, 0);

    QDateTime next;
    switch (mode) {
    case 1: { // 每天
        next = QDateTime(now.date(), t);
        if (next <= now)
            next = next.addDays(1);
        break;
    }
    case 2: { // 每小时（整点）
        next = QDateTime(now.date(), QTime(now.time().hour(), 0)).addSecs(3600);
        break;
    }
    case 3: { // 每周
        const int day = qBound(1, Config::instance().scheduleDay(), 7);
        const int cur = now.date().dayOfWeek(); // 1=周一 ... 7=周日
        int diff = (day - cur + 7) % 7;
        QDateTime base = QDateTime(now.date(), t);
        if (diff == 0 && base <= now)
            diff = 7;
        next = base.addDays(diff);
        break;
    }
    case 4: { // 每月
        const int dom = qBound(1, Config::instance().scheduleDayOfMonth(), 28);
        QDateTime base(QDate(now.date().year(), now.date().month(), dom), t);
        if (base <= now)
            base = base.addMonths(1);
        next = base;
        break;
    }
    default:
        return QDateTime();
    }
    return next;
}
