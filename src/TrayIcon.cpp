#include "TrayIcon.h"
#include "I18n.h"
#include "Util.h"

#include <QAction>
#include <QMenu>

TrayIcon::TrayIcon(QObject* parent) : QObject(parent) {
    m_tray.setIcon(Util::makeAppIcon());
    m_tray.setToolTip(QStringLiteral("SaveManager"));

    m_menu = new QMenu();
    QAction* show = m_menu->addAction(I18n::tr(QStringLiteral("显示主窗口")));
    QAction* backup = m_menu->addAction(I18n::tr(QStringLiteral("立即备份全部")));
    m_menu->addSeparator();
    QAction* quit = m_menu->addAction(I18n::tr(QStringLiteral("退出")));
    m_tray.setContextMenu(m_menu);

    connect(show, &QAction::triggered, this, [this] { emit showWindowRequested(); });
    connect(backup, &QAction::triggered, this, [this] { emit backupRequested(); });
    connect(quit, &QAction::triggered, this, [this] { emit quitRequested(); });
    connect(&m_tray, &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason r) {
        if (r == QSystemTrayIcon::Trigger || r == QSystemTrayIcon::DoubleClick)
            emit showWindowRequested();
    });

    m_tray.show();
}

TrayIcon::~TrayIcon() {
    delete m_menu;
}

bool TrayIcon::isAvailable() const {
    return QSystemTrayIcon::isSystemTrayAvailable();
}

void TrayIcon::showMessage(const QString& title, const QString& msg) {
    m_tray.showMessage(title, msg, QSystemTrayIcon::Information, 3000);
}
