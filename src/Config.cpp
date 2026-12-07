#include "Config.h"
#include "Util.h"

#include <QDir>
#include <QFile>

Config* Config::s_inst = nullptr;

Config::Config() : m_path(Util::configPath()) {}

Config& Config::instance() {
    if (!s_inst)
        s_inst = new Config;
    return *s_inst;
}

QString Config::filePath() const { return m_path; }

QString Config::resolvedBackupDir() const {
    const QString b = backupDir().trimmed();
    return b.isEmpty() ? Util::defaultBackupDir() : QDir::fromNativeSeparators(b);
}

bool Config::load(QString* err) {
    if (!QFile::exists(m_path)) {
        SimpleIni ini;
        ini.appendRaw(QStringLiteral("# ============================================"));
        ini.appendRaw(QStringLiteral("# SaveManager 配置文件"));
        ini.appendRaw(QStringLiteral("# 以 '#' 开头的行是注释。修改后重新启动软件生效。"));
        ini.appendRaw(QStringLiteral("# 路径中的反斜杠 \\ 直接书写即可。"));
        ini.appendRaw(QStringLiteral("# ============================================"));
        ini.setValue(QStringLiteral("General"), QStringLiteral("DocumentsDir"), Util::documentsDir());
        ini.setValue(QStringLiteral("General"), QStringLiteral("BackupDir"), QString());
        ini.setValue(QStringLiteral("General"), QStringLiteral("ScheduleMode"), QStringLiteral("0"));
        ini.setValue(QStringLiteral("General"), QStringLiteral("ScheduleTime"), QStringLiteral("03:00"));
        ini.setValue(QStringLiteral("General"), QStringLiteral("ScheduleDay"), QStringLiteral("1"));
        ini.setValue(QStringLiteral("General"), QStringLiteral("ScheduleDayOfMonth"), QStringLiteral("1"));
        ini.setValue(QStringLiteral("General"), QStringLiteral("Language"), QStringLiteral("0"));
        ini.setValue(QStringLiteral("General"), QStringLiteral("BackupMode"), QStringLiteral("0"));
        ini.setValue(QStringLiteral("General"), QStringLiteral("CloseAction"), QStringLiteral("1"));
        ini.setValue(QStringLiteral("General"), QStringLiteral("TrayHintShown"), QStringLiteral("0"));
        ini.setValue(QStringLiteral("General"), QStringLiteral("FirstRun"), QStringLiteral("1"));
        ini.setValue(QStringLiteral("General"), QStringLiteral("SaveCount"), QStringLiteral("0"));
        if (!ini.save(m_path, err))
            return false;
    }
    if (!m_ini.load(m_path)) {
        if (err) *err = QStringLiteral("无法读取配置文件：") + m_path;
        return false;
    }
    return true;
}

bool Config::save(QString* err) { return m_ini.save(m_path, err); }

QString Config::documentsDir() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("DocumentsDir"));
}

void Config::setDocumentsDir(const QString& v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("DocumentsDir"), v);
}

QString Config::backupDir() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("BackupDir"));
}

void Config::setBackupDir(const QString& v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("BackupDir"), v);
}

int Config::scheduleMode() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("ScheduleMode"), QStringLiteral("0")).toInt();
}

void Config::setScheduleMode(int v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("ScheduleMode"), QString::number(v));
}

QString Config::scheduleTime() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("ScheduleTime"), QStringLiteral("03:00"));
}

void Config::setScheduleTime(const QString& v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("ScheduleTime"), v);
}

int Config::scheduleDay() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("ScheduleDay"), QStringLiteral("1")).toInt();
}

void Config::setScheduleDay(int v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("ScheduleDay"), QString::number(v));
}

int Config::scheduleDayOfMonth() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("ScheduleDayOfMonth"), QStringLiteral("1")).toInt();
}

void Config::setScheduleDayOfMonth(int v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("ScheduleDayOfMonth"), QString::number(v));
}

int Config::language() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("Language"), QStringLiteral("0")).toInt();
}

void Config::setLanguage(int v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("Language"), QString::number(v));
}

int Config::backupMode() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("BackupMode"), QStringLiteral("0")).toInt();
}

void Config::setBackupMode(int v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("BackupMode"), QString::number(v));
}

int Config::closeAction() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("CloseAction"), QStringLiteral("1")).toInt();
}

void Config::setCloseAction(int v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("CloseAction"), QString::number(v));
}

bool Config::trayHintShown() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("TrayHintShown"), QStringLiteral("0")).toInt() != 0;
}

void Config::setTrayHintShown(bool v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("TrayHintShown"), v ? QStringLiteral("1") : QStringLiteral("0"));
    save();
}

bool Config::firstRun() const {
    return m_ini.value(QStringLiteral("General"), QStringLiteral("FirstRun"), QStringLiteral("1")).toInt() != 0;
}

void Config::setFirstRun(bool v) {
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("FirstRun"), v ? QStringLiteral("1") : QStringLiteral("0"));
}

QList<SaveEntry> Config::saves() const {
    QList<SaveEntry> list;
    const int count = m_ini.value(QStringLiteral("General"), QStringLiteral("SaveCount"), QStringLiteral("0")).toInt();
    for (int i = 0; i < count; ++i) {
        const QString sec = QStringLiteral("Save") + QString::number(i);
        SaveEntry e;
        e.name = m_ini.value(sec, QStringLiteral("name"));
        e.path = m_ini.value(sec, QStringLiteral("path"));
        e.game = m_ini.value(sec, QStringLiteral("game"));
        e.icon = m_ini.value(sec, QStringLiteral("icon"));
        e.backupRel = m_ini.value(sec, QStringLiteral("backupRel"));
        if (!e.path.isEmpty())
            list.append(e);
    }
    return list;
}

void Config::setSaves(const QList<SaveEntry>& saves) {
    const int oldCount = m_ini.value(QStringLiteral("General"), QStringLiteral("SaveCount"), QStringLiteral("0")).toInt();
    for (int i = 0; i < oldCount; ++i)
        m_ini.removeSection(QStringLiteral("Save") + QString::number(i));

    const QString appDir = Util::appDir();
    const QString backupRoot = resolvedBackupDir();

    for (int i = 0; i < saves.size(); ++i) {
        const QString sec = QStringLiteral("Save") + QString::number(i);
        const SaveEntry& e = saves.at(i);
        m_ini.setValue(sec, QStringLiteral("name"), e.name);
        m_ini.setValue(sec, QStringLiteral("path"), e.path);
        m_ini.setValue(sec, QStringLiteral("game"), e.game);
        m_ini.setValue(sec, QStringLiteral("icon"), e.icon);

        // 记录备份文件夹相对 exe 的位置，便于整体搬移后恢复
        const QString backupFolder = QDir(backupRoot).filePath(Util::sanitizeName(e.name));
        const QString rel = QDir(appDir).relativeFilePath(backupFolder);
        m_ini.setValue(sec, QStringLiteral("backupRel"), rel);
    }
    m_ini.setValue(QStringLiteral("General"), QStringLiteral("SaveCount"), QString::number(saves.size()));
    save();
}
