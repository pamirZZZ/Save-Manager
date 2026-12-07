#pragma once

#include "SaveEntry.h"

#include <QList>
#include <QMainWindow>

class QTreeView;
class QStandardItemModel;
class QLabel;
class TrayIcon;
class Scheduler;

// 主窗口：以“图标 + 列表”形式展示存档文件夹，并提供右键菜单与工具栏。
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

    void refreshList();
    void backupAll();
    void openSettings();
    void showFirstRunWizard();

protected:
    void closeEvent(QCloseEvent* e) override;

private slots:
    void addSave();
    void onContextMenu(const QPoint& pos);
    void onDoubleClicked(const QModelIndex& idx);
    void backupSelected();
    void replaceSelected();
    void restoreSelected();
    void detailsSelected();
    void propertiesSelected();
    void openFolderSelected();
    void copySelected();
    void transferSelected();
    void removeSelected();
    void onBackupDone(int okCount);

private:
    QTreeView* m_view = nullptr;
    QStandardItemModel* m_model = nullptr;
    QList<SaveEntry> m_saves;
    TrayIcon* m_tray = nullptr;
    Scheduler* m_scheduler = nullptr;
    QLabel* m_status = nullptr;
    bool m_quitting = false;

    void rebuildModel();
    void updateStatusBar();
    SaveEntry entryAt(int row) const;
    int selectedRow() const;
    QList<int> selectedRows() const;
    void doReplace(const SaveEntry& e);
    // 返回 0=创建新备份 1=覆盖旧备份 -1=取消
    int resolveBackupOverwrite(const SaveEntry& e);
};
