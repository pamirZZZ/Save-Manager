#include "DetailsDialog.h"
#include "BackupManager.h"
#include "I18n.h"
#include "Util.h"

#include <QDialogButtonBox>
#include <QFileInfo>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

DetailsDialog::DetailsDialog(const SaveEntry& e, QWidget* parent) : QDialog(parent) {
    setWindowTitle(I18n::tr(QStringLiteral("详细信息")));
    resize(480, 420);

    QVBoxLayout* main = new QVBoxLayout(this);

    QGroupBox* box = new QGroupBox(e.name, this);
    QFormLayout* fl = new QFormLayout(box);
    fl->addRow(I18n::tr(QStringLiteral("列表名：")), new QLabel(e.name, box));
    fl->addRow(I18n::tr(QStringLiteral("关联游戏：")),
               new QLabel(e.game.isEmpty() ? I18n::tr(QStringLiteral("-")) : e.game, box));
    fl->addRow(I18n::tr(QStringLiteral("文件夹位置：")), new QLabel(e.path, box));
    fl->addRow(I18n::tr(QStringLiteral("自定义图标：")),
               new QLabel(e.icon.isEmpty() ? I18n::tr(QStringLiteral("-")) : e.icon, box));
    fl->addRow(I18n::tr(QStringLiteral("修改时间：")),
               new QLabel(Util::formatDateTime(Util::latestModified(e.path)), box));
    fl->addRow(I18n::tr(QStringLiteral("大小：")), new QLabel(Util::formatSize(Util::dirSize(e.path)), box));
    fl->addRow(I18n::tr(QStringLiteral("文件数量：")),
               new QLabel(QString::number(Util::fileCount(e.path)), box));
    main->addWidget(box);

    main->addWidget(new QLabel(I18n::tr(QStringLiteral("备份历史：")), this));
    QListWidget* list = new QListWidget(this);
    const QStringList baks = BackupManager::backupsFor(e);
    for (const QString& b : baks) {
        const QFileInfo fi(b);
        const QString txt = fi.fileName() + QStringLiteral("    ") +
                            Util::formatSize(Util::dirSize(b)) + QStringLiteral("    ") +
                            Util::formatDateTime(Util::latestModified(b));
        list->addItem(txt);
    }
    if (baks.isEmpty())
        list->addItem(I18n::tr(QStringLiteral("（暂无备份）")));
    main->addWidget(list);

    QDialogButtonBox* bb = new QDialogButtonBox(QDialogButtonBox::Close, this);
    bb->button(QDialogButtonBox::Close)->setText(I18n::tr(QStringLiteral("关闭")));
    connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);
    main->addWidget(bb);
}
