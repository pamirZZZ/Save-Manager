#include "Config.h"
#include "FirstRunWizard.h"
#include "MainWindow.h"

#include <QApplication>
#include <QDialog>
#include <QLocalServer>
#include <QLocalSocket>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("SaveManager"));
    QApplication::setQuitOnLastWindowClosed(false);

    Config::instance().load();

    // 单实例：若已有实例在运行，通知其显示窗口后退出
    const QString serverName = QStringLiteral("SaveManager_SingleInstance_") + qEnvironmentVariable("USERNAME");
    {
        QLocalSocket probe;
        probe.connectToServer(serverName);
        if (probe.waitForConnected(400)) {
            probe.write("show");
            probe.flush();
            probe.waitForBytesWritten(400);
            return 0;
        }
    }
    QLocalServer server;
    QLocalServer::removeServer(serverName);
    server.listen(serverName);

    if (Config::instance().firstRun()) {
        FirstRunWizard w;
        if (w.exec() == QDialog::Accepted) {
            Config::instance().setSaves(w.selectedSaves());
            if (!w.documentsDir().isEmpty())
                Config::instance().setDocumentsDir(w.documentsDir());
        }
        Config::instance().setFirstRun(false);
    }

    MainWindow w;

    QObject::connect(&server, &QLocalServer::newConnection, [&] {
        QLocalSocket* s = server.nextPendingConnection();
        if (!s)
            return;
        QObject::connect(s, &QLocalSocket::readyRead, [&] {
            s->readAll();
            w.showNormal();
            w.raise();
            w.activateWindow();
        });
        QObject::connect(s, &QLocalSocket::disconnected, s, &QLocalSocket::deleteLater);
    });

    w.show();
    return app.exec();
}
