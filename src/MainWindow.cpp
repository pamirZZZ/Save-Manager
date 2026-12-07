#include "MainWindow.h"

#include "AskDialog.h"
#include "BackupManager.h"
#include "Config.h"
#include "DetailsDialog.h"
#include "FirstRunWizard.h"
#include "I18n.h"
#include "PropertiesDialog.h"
#include "Scheduler.h"
#include "SettingsDialog.h"
#include "TrayIcon.h"
#include "Util.h"

#include <QAction>
#include <QApplication>
#include <QCloseEvent>
#include <QDesktopServices>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QStandardItemModel>
#include <QStatusBar>
#include <QStyle>
#include <QToolBar>
#include <QTreeView>
#include <QUrl>

#include <algorithm>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("SaveManager"));
    setWindowIcon(Util::makeAppIcon());
    resize(860, 520);

    m_model = new QStandardItemModel(this);
    m_model->setHorizontalHeaderLabels({I18n::tr(QStringLiteral("名称")), I18n::tr(QStringLiteral("修改时间")),
                                        I18n::tr(QStringLiteral("大小")), I18n::tr(QStringLiteral("位置"))});

    m_view = new QTreeView(this);
    m_view->setModel(m_model);
    m_view->setRootIsDecorated(false);
    m_view->setAlternatingRowColors(true);
    m_view->setUniformRowHeights(true);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->setContextMenuPolicy(Qt::CustomContextMenu);
    m_view->setSortingEnabled(false);
    m_view->header()->setStretchLastSection(true);
    m_view->setColumnWidth(0, 220);
    m_view->setColumnWidth(1, 160);
    m_view->setColumnWidth(2, 90);
    setCentralWidget(m_view);

    QToolBar* bar = addToolBar(I18n::tr(QStringLiteral("工具栏")));
    bar->setMovable(false);
    QStyle* st = style();
    QAction* add = bar->addAction(I18n::tr(QStringLiteral("添加存档")));
    add->setIcon(st->standardIcon(QStyle::SP_FileDialogNewFolder));
    connect(add, &QAction::triggered, this, &MainWindow::addSave);
    QAction* backup = bar->addAction(I18n::tr(QStringLiteral("立即备份全部")));
    backup->setIcon(st->standardIcon(QStyle::SP_DialogSaveButton));
    connect(backup, &QAction::triggered, this, &MainWindow::backupAll);
    QAction* restore = bar->addAction(I18n::tr(QStringLiteral("恢复")));
    restore->setIcon(st->standardIcon(QStyle::SP_ArrowBack));
    connect(restore, &QAction::triggered, this, &MainWindow::restoreSelected);
    QAction* refresh = bar->addAction(I18n::tr(QStringLiteral("刷新")));
    refresh->setIcon(st->standardIcon(QStyle::SP_BrowserReload));
    connect(refresh, &QAction::triggered, this, &MainWindow::refreshList);
    QAction* settings = bar->addAction(I18n::tr(QStringLiteral("设置")));
    settings->setIcon(st->standardIcon(QStyle::SP_FileDialogDetailedView));
    connect(settings, &QAction::triggered, this, &MainWindow::openSettings);

    m_status = new QLabel(this);
    statusBar()->addWidget(m_status);

    connect(m_view, &QTreeView::customContextMenuRequested, this, &MainWindow::onContextMenu);
    connect(m_view, &QTreeView::doubleClicked, this, &MainWindow::onDoubleClicked);

    m_saves = Config::instance().saves();

    m_scheduler = new Scheduler(this);
    connect(m_scheduler, &Scheduler::backupTriggered, this, &MainWindow::onBackupDone);

    m_tray = new TrayIcon(this);
    connect(m_tray, &TrayIcon::showWindowRequested, this, [this] {
        showNormal();
        raise();
        activateWindow();
    });
    connect(m_tray, &TrayIcon::backupRequested, this, [this] { backupAll(); });
    connect(m_tray, &TrayIcon::quitRequested, this, [this] {
        m_quitting = true;
        QApplication::quit();
    });

    rebuildModel();
    updateStatusBar();

    m_scheduler->start();
    m_scheduler->runStartupBackup();
}

void MainWindow::rebuildModel() {
    m_model->removeRows(0, m_model->rowCount());
    for (const SaveEntry& e : m_saves) {
        QList<QStandardItem*> row;
        QStandardItem* name = new QStandardItem(
            Util::iconForFolder(e.path, e.icon), e.name.isEmpty() ? e.path : e.name);
        name->setToolTip(e.path);
        row << name;
        row << new QStandardItem(Util::formatDateTime(Util::latestModified(e.path)));
        row << new QStandardItem(Util::formatSize(Util::dirSize(e.path)));
        row << new QStandardItem(e.path);
        m_model->appendRow(row);
    }
}

void MainWindow::refreshList() {
    m_saves = Config::instance().saves();
    rebuildModel();
    updateStatusBar();
}

void MainWindow::updateStatusBar() {
    m_status->setText(I18n::tr(QStringLiteral("备份目录：%1    |    存档数：%2"))
                          .arg(BackupManager::effectiveBackupDir())
                          .arg(m_saves.size()));
}

SaveEntry MainWindow::entryAt(int row) const {
    return m_saves.value(row);
}

int MainWindow::selectedRow() const {
    const QModelIndex idx = m_view->currentIndex();
    if (idx.isValid())
        return idx.row();
    const QModelIndexList sel = m_view->selectionModel()->selectedRows();
    return sel.isEmpty() ? -1 : sel.first().row();
}

QList<int> MainWindow::selectedRows() const {
    QList<int> rows;
    const QModelIndexList sel = m_view->selectionModel()->selectedRows();
    for (const QModelIndex& idx : sel)
        rows << idx.row();
    return rows;
}

void MainWindow::addSave() {
    const QString dir = QFileDialog::getExistingDirectory(
        this, I18n::tr(QStringLiteral("选择存档文件夹")), Config::instance().documentsDir());
    if (dir.isEmpty())
        return;

    SaveEntry e;
    e.path = QDir::fromNativeSeparators(dir);
    e.name = QFileInfo(dir).fileName();
    if (e.name.isEmpty())
        e.name = e.path;
    m_saves.append(e);
    Config::instance().setSaves(m_saves);
    rebuildModel();
    updateStatusBar();
    m_view->setCurrentIndex(m_model->index(m_saves.size() - 1, 0));
    propertiesSelected();
}

void MainWindow::onContextMenu(const QPoint& pos) {
    const QModelIndex idx = m_view->indexAt(pos);
    if (!idx.isValid()) {
        QMenu menu(this);
        menu.addAction(I18n::tr(QStringLiteral("添加存档")), this, &MainWindow::addSave);
        menu.exec(m_view->viewport()->mapToGlobal(pos));
        return;
    }
    if (!m_view->selectionModel()->isRowSelected(idx.row(), idx.parent()))
        m_view->selectionModel()->select(m_model->index(idx.row(), 0),
                                         QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
    m_view->setCurrentIndex(idx);

    QMenu menu(this);
    menu.addAction(I18n::tr(QStringLiteral("备份")), this, &MainWindow::backupSelected);
    menu.addAction(I18n::tr(QStringLiteral("恢复")), this, &MainWindow::restoreSelected);
    menu.addAction(I18n::tr(QStringLiteral("选择外部存档替换")), this, &MainWindow::replaceSelected);
    menu.addAction(I18n::tr(QStringLiteral("详细信息")), this, &MainWindow::detailsSelected);
    menu.addAction(I18n::tr(QStringLiteral("属性")), this, &MainWindow::propertiesSelected);
    menu.addSeparator();
    menu.addAction(I18n::tr(QStringLiteral("打开所在位置")), this, &MainWindow::openFolderSelected);
    menu.addSeparator();
    menu.addAction(I18n::tr(QStringLiteral("复制到...")), this, &MainWindow::copySelected);
    menu.addAction(I18n::tr(QStringLiteral("转移到...")), this, &MainWindow::transferSelected);
    menu.addSeparator();
    menu.addAction(I18n::tr(QStringLiteral("移除条目")), this, &MainWindow::removeSelected);
    menu.exec(m_view->viewport()->mapToGlobal(pos));
}

void MainWindow::onDoubleClicked(const QModelIndex& idx) {
    if (idx.isValid())
        propertiesSelected();
}

int MainWindow::resolveBackupOverwrite(const SaveEntry& e) {
    const int mode = Config::instance().backupMode();
    if (mode == 1)
        return 0;
    if (mode == 2)
        return 1;
    // 每次询问：无已有备份时直接新建
    if (BackupManager::backupsFor(e).isEmpty())
        return 0;

    AskDialog dlg(I18n::tr(QStringLiteral("备份存档")),
                  I18n::tr(QStringLiteral("检测到已有备份，请选择备份方式：")),
                  {I18n::tr(QStringLiteral("创建新备份")), I18n::tr(QStringLiteral("覆盖旧备份"))},
                  0, I18n::tr(QStringLiteral("保持此选择")), this);
    if (dlg.exec() != QDialog::Accepted)
        return -1;
    const int c = dlg.choice();
    if (dlg.keepChoice())
        Config::instance().setBackupMode(c == 1 ? 2 : 1);
    return c;
}

void MainWindow::backupSelected() {
    const QList<int> rows = selectedRows();
    if (rows.isEmpty())
        return;

    if (rows.size() > 1) {
        QList<SaveEntry> entries;
        for (int r : rows)
            entries << entryAt(r);
        QString err;
        const int ok = BackupManager::backupAll(entries, Config::instance().backupMode(), &err);
        if (ok > 0)
            Util::info(this, I18n::tr(QStringLiteral("已备份 %1 个存档到：\n%2"))
                               .arg(ok).arg(BackupManager::effectiveBackupDir()));
        else
            Util::warn(this, I18n::tr(QStringLiteral("备份失败：")) + err);
        return;
    }

    const SaveEntry e = entryAt(rows.first());
    const int overwrite = resolveBackupOverwrite(e);
    if (overwrite < 0)
        return;
    QString err;
    const QString dest = BackupManager::backup(e, overwrite == 1, &err);
    if (dest.isEmpty())
        Util::warn(this, I18n::tr(QStringLiteral("备份失败：")) + err);
    else
        Util::info(this, I18n::tr(QStringLiteral("已备份到：\n%1")).arg(dest));
}

void MainWindow::replaceSelected() {
    const int row = selectedRow();
    if (row < 0)
        return;
    doReplace(entryAt(row));
}

void MainWindow::restoreSelected() {
    const int row = selectedRow();
    if (row < 0)
        return;
    const SaveEntry e = entryAt(row);

    const QStringList baks = BackupManager::backupsFor(e);
    if (baks.isEmpty()) {
        Util::info(this, I18n::tr(QStringLiteral("该存档暂无备份。请先执行“备份”。")));
        return;
    }

    QString chosen;
    if (baks.size() == 1) {
        chosen = baks.first();
    } else {
        QStringList labels;
        for (const QString& b : baks)
            labels << QFileInfo(b).fileName();
        bool ok = false;
        const QString item = QInputDialog::getItem(
            this, I18n::tr(QStringLiteral("选择备份")),
            I18n::tr(QStringLiteral("选择要用于恢复的备份：")), labels, 0, false, &ok);
        if (!ok || item.isEmpty())
            return;
        chosen = baks.at(labels.indexOf(item));
    }

    bool backupFirst = false;
    if (QFileInfo(e.path).isDir() && Util::dirSize(e.path) > 0) {
        const int r = Util::ask(this,
            I18n::tr(QStringLiteral("检测到已有存档文件，请选择处理方式：")),
            I18n::tr(QStringLiteral("恢复存档")),
            {I18n::tr(QStringLiteral("备份原存档")), I18n::tr(QStringLiteral("直接覆盖")),
             I18n::tr(QStringLiteral("取消"))}, 0);
        if (r != 0 && r != 1)
            return;
        backupFirst = (r == 0);
    }

    QString err;
    if (backupFirst) {
        const QString orig = BackupManager::backup(e, false, &err);
        if (orig.isEmpty()) {
            Util::warn(this, I18n::tr(QStringLiteral("备份失败：")) + err);
            return;
        }
    }

    if (!BackupManager::replaceWithBackup(e, chosen, &err)) {
        Util::warn(this, I18n::tr(QStringLiteral("恢复失败：")) + err);
        return;
    }
    Util::info(this, I18n::tr(QStringLiteral("恢复完成。")));
    rebuildModel();
}

void MainWindow::doReplace(const SaveEntry& e) {
    // 选择外部存档
    const QString dir = QFileDialog::getExistingDirectory(
        this, I18n::tr(QStringLiteral("选择替换的存档")), Config::instance().documentsDir());
    if (dir.isEmpty())
        return;
    const QString src = QDir::fromNativeSeparators(dir);

    // 分析：文件数量与类型是否一致（不比较大小）
    const bool countMatch = (Util::fileCount(e.path) == Util::fileCount(src));
    const bool typesMatch = (Util::fileExtensions(e.path) == Util::fileExtensions(src));
    if (!countMatch || !typesMatch) {
        if (!Util::confirm(this,
                I18n::tr(QStringLiteral("选择的存档与当前存档的文件数量或类型不一致，是否确定替换？")),
                I18n::tr(QStringLiteral("选择外部存档替换"))))
            return;
    }

    // 询问是否备份源文件
    bool backupFirst = false;
    if (QFileInfo(e.path).isDir() && Util::dirSize(e.path) > 0) {
        const int r = Util::ask(this,
            I18n::tr(QStringLiteral("检测到已有存档文件，请选择处理方式：")),
            I18n::tr(QStringLiteral("替换存档")),
            {I18n::tr(QStringLiteral("备份原存档")), I18n::tr(QStringLiteral("直接覆盖")),
             I18n::tr(QStringLiteral("取消"))}, 0);
        if (r != 0 && r != 1)
            return;
        backupFirst = (r == 0);
    }

    QString err;
    if (backupFirst) {
        const QString orig = BackupManager::backup(e, false, &err);
        if (orig.isEmpty()) {
            Util::warn(this, I18n::tr(QStringLiteral("备份失败：")) + err);
            return;
        }
    }

    if (!BackupManager::replaceWithBackup(e, src, &err)) {
        Util::warn(this, I18n::tr(QStringLiteral("替换失败：")) + err);
        return;
    }
    Util::info(this, I18n::tr(QStringLiteral("替换完成。")));
    rebuildModel();
}

void MainWindow::detailsSelected() {
    const int row = selectedRow();
    if (row < 0)
        return;
    DetailsDialog dlg(entryAt(row), this);
    dlg.exec();
}

void MainWindow::propertiesSelected() {
    const int row = selectedRow();
    if (row < 0)
        return;
    SaveEntry e = entryAt(row);
    PropertiesDialog dlg(e, this);
    if (dlg.exec() == QDialog::Accepted) {
        e = dlg.entry();
        m_saves[row] = e;
        Config::instance().setSaves(m_saves);
        rebuildModel();
    }
}

void MainWindow::openFolderSelected() {
    const int row = selectedRow();
    if (row < 0)
        return;
    QDesktopServices::openUrl(QUrl::fromLocalFile(entryAt(row).path));
}

void MainWindow::copySelected() {
    const int row = selectedRow();
    if (row < 0)
        return;
    const SaveEntry e = entryAt(row);
    const QString dest = QFileDialog::getExistingDirectory(this, I18n::tr(QStringLiteral("选择复制目标位置")));
    if (dest.isEmpty())
        return;
    const QString finalDest = QDir(dest).filePath(QFileInfo(e.path).fileName());
    QString err;
    if (BackupManager::copyTo(e, finalDest, &err))
        Util::info(this, I18n::tr(QStringLiteral("复制完成：\n%1")).arg(finalDest));
    else
        Util::warn(this, I18n::tr(QStringLiteral("复制失败：")) + err);
}

void MainWindow::transferSelected() {
    const int row = selectedRow();
    if (row < 0)
        return;
    SaveEntry e = entryAt(row);
    const QString dest = QFileDialog::getExistingDirectory(this, I18n::tr(QStringLiteral("选择转移目标位置")));
    if (dest.isEmpty())
        return;
    const QString newPath = QDir(dest).filePath(QFileInfo(e.path).fileName());
    QString err;
    if (!BackupManager::transfer(e, newPath, &err)) {
        Util::warn(this, I18n::tr(QStringLiteral("转移失败：")) + err);
        return;
    }
    m_saves[row] = e;
    Config::instance().setSaves(m_saves);
    rebuildModel();
    updateStatusBar();
    Util::info(this, I18n::tr(QStringLiteral("已转移到：\n%1")).arg(newPath));
}

void MainWindow::removeSelected() {
    QList<int> rows = selectedRows();
    if (rows.isEmpty())
        return;

    QString msg;
    if (rows.size() == 1)
        msg = I18n::tr(QStringLiteral("从列表中移除“%1”？\n（不会删除磁盘上的文件）")).arg(entryAt(rows.first()).name);
    else
        msg = I18n::tr(QStringLiteral("从列表中移除 %1 个条目？\n（不会删除磁盘上的文件）")).arg(rows.size());

    if (!Util::confirm(this, msg, I18n::tr(QStringLiteral("移除"))))
        return;

    std::sort(rows.begin(), rows.end());
    for (int i = rows.size() - 1; i >= 0; --i)
        m_saves.removeAt(rows.at(i));
    Config::instance().setSaves(m_saves);
    rebuildModel();
    updateStatusBar();
}

void MainWindow::backupAll() {
    if (m_saves.isEmpty()) {
        Util::info(this, I18n::tr(QStringLiteral("尚未添加任何存档文件夹。")));
        return;
    }
    QString err;
    const int ok = BackupManager::backupAll(m_saves, Config::instance().backupMode(), &err);
    if (ok > 0)
        Util::info(this, I18n::tr(QStringLiteral("已备份 %1 个存档到：\n%2"))
                           .arg(ok).arg(BackupManager::effectiveBackupDir()));
    else
        Util::warn(this, I18n::tr(QStringLiteral("备份失败：")) + err);
}

void MainWindow::onBackupDone(int okCount) {
    if (okCount > 0 && m_tray && m_tray->isAvailable())
        m_tray->showMessage(QStringLiteral("SaveManager"),
                            I18n::tr(QStringLiteral("自动备份完成，共 %1 个存档。")).arg(okCount));
    updateStatusBar();
}

void MainWindow::openSettings() {
    SettingsDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        m_scheduler->start();
        updateStatusBar();
    }
}

void MainWindow::showFirstRunWizard() {
    FirstRunWizard w(this);
    if (w.exec() == QDialog::Accepted) {
        Config::instance().setSaves(w.selectedSaves());
        if (!w.documentsDir().isEmpty())
            Config::instance().setDocumentsDir(w.documentsDir());
        Config::instance().setFirstRun(false);
        refreshList();
    }
}

void MainWindow::closeEvent(QCloseEvent* e) {
    if (m_quitting) {
        e->accept();
        return;
    }

    int action = Config::instance().closeAction();
    if (action == 2) {
        AskDialog dlg(I18n::tr(QStringLiteral("关闭操作")),
                      I18n::tr(QStringLiteral("请选择关闭窗口时的操作：")),
                      {I18n::tr(QStringLiteral("退出程序")), I18n::tr(QStringLiteral("最小化到任务栏"))},
                      1, I18n::tr(QStringLiteral("保持此选择")), this);
        if (dlg.exec() != QDialog::Accepted) {
            e->ignore();
            return;
        }
        action = dlg.choice();
        if (dlg.keepChoice())
            Config::instance().setCloseAction(action);
    }

    if (action == 1 && m_tray && m_tray->isAvailable()) {
        hide();
        e->ignore();
        if (!Config::instance().trayHintShown()) {
            m_tray->showMessage(QStringLiteral("SaveManager"),
                                I18n::tr(QStringLiteral("程序仍在后台运行，可从系统托盘恢复。")));
            Config::instance().setTrayHintShown(true);
        }
    } else {
        e->accept();
        QApplication::quit();
    }
}
