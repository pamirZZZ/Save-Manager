#pragma once

#include <QObject>
#include <QSystemTrayIcon>

class QMenu;

// 系统托盘图标与菜单。
class TrayIcon : public QObject {
    Q_OBJECT
public:
    explicit TrayIcon(QObject* parent = nullptr);
    ~TrayIcon() override;

    bool isAvailable() const;
    void showMessage(const QString& title, const QString& msg);

signals:
    void showWindowRequested();
    void backupRequested();
    void quitRequested();

private:
    QSystemTrayIcon m_tray;
    QMenu* m_menu = nullptr;
};
