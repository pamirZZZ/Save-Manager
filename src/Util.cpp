#include "Util.h"
#include "I18n.h"

#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QFileIconProvider>
#include <QMessageBox>
#include <QPainter>
#include <QPoint>
#include <QPolygon>
#include <QPixmap>
#include <QPushButton>
#include <QStandardPaths>
#include <QStyle>
#include <QWidget>

#ifdef Q_OS_WIN
#include <ShlObj.h>
#include <windows.h>
#endif

namespace Util {

QString appDir() { return QCoreApplication::applicationDirPath(); }

QString executablePath() { return QCoreApplication::applicationFilePath(); }

QString configPath() { return appDir() + QStringLiteral("/SaveManager.cfg"); }

QString defaultBackupDir() { return appDir() + QStringLiteral("/backup"); }

QString documentsDir() {
#ifdef Q_OS_WIN
    PWSTR p = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Documents, KF_FLAG_DEFAULT, nullptr, &p))) {
        QString s = QString::fromWCharArray(p);
        CoTaskMemFree(p);
        if (!s.isEmpty())
            return QDir::fromNativeSeparators(s);
    }
#endif
    return QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
}

quint64 dirSize(const QString& path) {
    quint64 total = 0;
    QDirIterator it(path, QDir::Files | QDir::Hidden | QDir::System, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        total += quint64(qMax<qint64>(0, it.fileInfo().size()));
    }
    return total;
}

QDateTime latestModified(const QString& path) {
    QDateTime latest;
    QDirIterator it(path, QDir::Files | QDir::Hidden | QDir::System, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        QDateTime t = it.fileInfo().lastModified();
        if (!latest.isValid() || t > latest)
            latest = t;
    }
    if (!latest.isValid())
        latest = QFileInfo(path).lastModified();
    return latest;
}

qint64 fileCount(const QString& path) {
    qint64 n = 0;
    QDirIterator it(path, QDir::Files | QDir::Hidden | QDir::System, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        ++n;
    }
    return n;
}

QSet<QString> fileExtensions(const QString& path) {
    QSet<QString> set;
    QDirIterator it(path, QDir::Files | QDir::Hidden | QDir::System, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        set.insert(it.fileInfo().suffix().toLower());
    }
    return set;
}

QString formatSize(quint64 bytes) {
    double b = double(bytes);
    const QStringList units = {QStringLiteral("B"), QStringLiteral("KB"), QStringLiteral("MB"),
                               QStringLiteral("GB"), QStringLiteral("TB")};
    int i = 0;
    while (b >= 1024.0 && i < units.size() - 1) {
        b /= 1024.0;
        ++i;
    }
    if (i == 0)
        return QString::number(bytes) + QStringLiteral(" B");
    return QString::number(b, 'f', 1) + QStringLiteral(" ") + units[i];
}

QString formatDateTime(const QDateTime& dt) {
    if (!dt.isValid())
        return QStringLiteral("-");
    return dt.toString(QStringLiteral("yyyy-MM-dd HH:mm:ss"));
}

bool copyDir(const QString& src, const QString& dst, QString* err) {
    const QFileInfo si(src);
    if (!si.exists() || !si.isDir()) {
        if (err) *err = QStringLiteral("源文件夹不存在：") + src;
        return false;
    }
    if (!QDir().mkpath(dst)) {
        if (err) *err = QStringLiteral("无法创建目标文件夹：") + dst;
        return false;
    }

    QDirIterator it(src, QDir::Files | QDir::Hidden | QDir::System, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const QString f = it.next();
        const QString rel = QDir(src).relativeFilePath(f);
        const QString target = QDir(dst).filePath(rel);
        QDir().mkpath(QFileInfo(target).absolutePath());
        if (QFile::exists(target)) {
            QFile::setPermissions(target,
                QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                QFileDevice::ReadUser | QFileDevice::WriteUser);
            if (!QFile::remove(target)) {
                if (err) *err = QStringLiteral("无法覆盖文件：") + target;
                return false;
            }
        }
        if (!QFile::copy(f, target)) {
            if (err) *err = QStringLiteral("复制失败：") + f;
            return false;
        }
    }

    QDirIterator dit(src, QDir::Dirs | QDir::NoDotAndDotDot | QDir::Hidden, QDirIterator::Subdirectories);
    while (dit.hasNext()) {
        const QString d = dit.next();
        const QString rel = QDir(src).relativeFilePath(d);
        QDir().mkpath(QDir(dst).filePath(rel));
    }
    return true;
}

bool removeDir(const QString& path) {
    if (path.isEmpty() || !QFileInfo(path).exists())
        return true;
    return QDir(path).removeRecursively();
}

bool moveDir(const QString& src, const QString& dst, QString* err) {
    if (!QFileInfo(src).exists()) {
        if (err) *err = QStringLiteral("源文件夹不存在。");
        return false;
    }
    if (QFileInfo::exists(dst)) {
        if (err) *err = QStringLiteral("目标位置已存在。");
        return false;
    }
    QDir().mkpath(QFileInfo(dst).absolutePath());
    if (QDir().rename(src, dst))
        return true;
    if (!copyDir(src, dst, err))
        return false;
    if (!removeDir(src)) {
        if (err) *err = QStringLiteral("移动后无法删除原文件夹。");
        return false;
    }
    return true;
}

QString sanitizeName(const QString& name) {
    QString s = name;
    const QString bad = QStringLiteral("\\/:*?\"<>|");
    for (QChar c : bad)
        s.replace(c, QLatin1Char('_'));
    s = s.trimmed();
    if (s.isEmpty())
        s = QStringLiteral("存档");
    return s;
}

QIcon folderIcon() {
    static QFileIconProvider provider;
    return provider.icon(QFileIconProvider::Folder);
}

QIcon iconForFolder(const QString& path, const QString& customIcon) {
    if (!customIcon.isEmpty() && QFile::exists(customIcon)) {
        const QFileInfo fi(customIcon);
        const QString suf = fi.suffix().toLower();
        if (suf == QStringLiteral("ico") || suf == QStringLiteral("exe") ||
            suf == QStringLiteral("lnk") || suf == QStringLiteral("dll")) {
            static QFileIconProvider provider;
            const QIcon ic = provider.icon(fi);
            if (!ic.isNull())
                return ic;
        }
        QIcon ic(customIcon);
        if (!ic.isNull())
            return ic;
    }
    if (QFileInfo(path).isDir()) {
        static QFileIconProvider provider;
        return provider.icon(QFileInfo(path));
    }
    return folderIcon();
}

QIcon makeAppIcon() {
    // 优先使用嵌入的自定义图标
    const QIcon custom(QStringLiteral(":/app.ico"));
    if (!custom.isNull())
        return custom;

    // 后备：绘制默认图标
    QPixmap pm(64, 64);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);

    // 文件夹主体
    const QColor body(0x3a, 0x6e, 0xd8);
    const QColor tab(0x5b, 0x8d, 0xef);
    p.setPen(Qt::NoPen);
    p.setBrush(tab);
    p.drawRect(QRect(7, 18, 22, 12));
    p.setBrush(body);
    p.drawRect(QRect(7, 28, 50, 28));

    // 备份循环箭头
    const QColor accent(0xff, 0xc9, 0x40);
    QPen pen(accent, 5);
    pen.setCapStyle(Qt::RoundCap);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);
    p.drawArc(QRect(20, 16, 26, 26), 30 * 16, 290 * 16);

    // 箭头尖
    QPolygon arrow;
    arrow << QPoint(46, 18) << QPoint(43, 12) << QPoint(51, 17);
    p.setPen(Qt::NoPen);
    p.setBrush(accent);
    p.drawPolygon(arrow);

    p.end();
    return QIcon(pm);
}

void info(QWidget* parent, const QString& text, const QString& title) {
    QMessageBox box(parent);
    box.setIcon(QMessageBox::Information);
    box.setWindowTitle(I18n::tr(title));
    box.setText(I18n::tr(text));
    box.addButton(I18n::tr(QStringLiteral("确定")), QMessageBox::AcceptRole);
    box.exec();
}

void warn(QWidget* parent, const QString& text, const QString& title) {
    QMessageBox box(parent);
    box.setIcon(QMessageBox::Warning);
    box.setWindowTitle(I18n::tr(title));
    box.setText(I18n::tr(text));
    box.addButton(I18n::tr(QStringLiteral("确定")), QMessageBox::AcceptRole);
    box.exec();
}

bool confirm(QWidget* parent, const QString& text, const QString& title,
             const QString& okText, const QString& cancelText) {
    QMessageBox box(parent);
    box.setIcon(QMessageBox::Question);
    box.setWindowTitle(I18n::tr(title));
    box.setText(I18n::tr(text));
    QPushButton* ok = box.addButton(I18n::tr(okText), QMessageBox::AcceptRole);
    box.addButton(I18n::tr(cancelText), QMessageBox::RejectRole);
    box.setDefaultButton(ok);
    box.exec();
    return box.clickedButton() == ok;
}

int ask(QWidget* parent, const QString& text, const QString& title,
        const QStringList& buttons, int defaultIndex) {
    QMessageBox box(parent);
    box.setIcon(QMessageBox::Question);
    box.setWindowTitle(I18n::tr(title));
    box.setText(I18n::tr(text));
    QList<QPushButton*> btns;
    for (const QString& b : buttons)
        btns << box.addButton(I18n::tr(b), QMessageBox::AcceptRole);
    if (defaultIndex >= 0 && defaultIndex < btns.size())
        box.setDefaultButton(btns.at(defaultIndex));
    box.exec();
    for (int i = 0; i < btns.size(); ++i)
        if (box.clickedButton() == btns.at(i))
            return i;
    return -1;
}

} // namespace Util
