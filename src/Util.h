#pragma once

#include <QString>
#include <QStringList>
#include <QSet>
#include <QDateTime>
#include <QIcon>

class QWidget;

namespace Util {

// 目录与路径
QString appDir();
QString executablePath();
QString configPath();           // exe 同目录下的 SaveManager.cfg
QString documentsDir();         // 通过 Windows API 获取 Documents 目录
QString defaultBackupDir();     // exe 同目录下的 backup 目录

// 目录统计
quint64 dirSize(const QString& path);          // 递归统计字节数
QDateTime latestModified(const QString& path); // 最新文件修改时间
qint64 fileCount(const QString& path);         // 文件数量
QSet<QString> fileExtensions(const QString& path); // 文件夹内所有文件扩展名集合（小写）

// 格式化
QString formatSize(quint64 bytes);
QString formatDateTime(const QDateTime& dt);

// 目录操作
bool copyDir(const QString& src, const QString& dst, QString* err = nullptr);
bool removeDir(const QString& path);
bool moveDir(const QString& src, const QString& dst, QString* err = nullptr);
QString sanitizeName(const QString& name);     // 清理文件名中的非法字符

// 图标
QIcon folderIcon();
QIcon iconForFolder(const QString& path, const QString& customIcon);
QIcon makeAppIcon();

// 对话框辅助
void info(QWidget* parent, const QString& text, const QString& title = QStringLiteral("提示"));
void warn(QWidget* parent, const QString& text, const QString& title = QStringLiteral("提示"));
bool confirm(QWidget* parent, const QString& text,
             const QString& title = QStringLiteral("确认"),
             const QString& okText = QStringLiteral("确定"),
             const QString& cancelText = QStringLiteral("取消"));
int ask(QWidget* parent, const QString& text, const QString& title,
        const QStringList& buttons, int defaultIndex = 0); // 返回被点击按钮下标

} // namespace Util
