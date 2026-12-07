#include "SettingsDialog.h"
#include "Config.h"
#include "I18n.h"
#include "Util.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTimeEdit>
#include <QVBoxLayout>

SettingsDialog::SettingsDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle(I18n::tr(QStringLiteral("设置")));

    QVBoxLayout* main = new QVBoxLayout(this);

    QGroupBox* g1 = new QGroupBox(I18n::tr(QStringLiteral("自动备份")), this);
    QFormLayout* f1 = new QFormLayout(g1);
    m_mode = new QComboBox(g1);
    m_mode->addItems({I18n::tr(QStringLiteral("关闭")), I18n::tr(QStringLiteral("每天")),
                      I18n::tr(QStringLiteral("每小时")), I18n::tr(QStringLiteral("每周")),
                      I18n::tr(QStringLiteral("每月")), I18n::tr(QStringLiteral("每次启动时"))});
    m_mode->setCurrentIndex(Config::instance().scheduleMode());
    f1->addRow(I18n::tr(QStringLiteral("备份频率：")), m_mode);

    m_time = new QTimeEdit(QTime::fromString(Config::instance().scheduleTime(), QStringLiteral("HH:mm")), g1);
    m_time->setDisplayFormat(QStringLiteral("HH:mm"));
    f1->addRow(I18n::tr(QStringLiteral("备份时间：")), m_time);

    m_day = new QComboBox(g1);
    m_day->addItems({I18n::tr(QStringLiteral("周一")), I18n::tr(QStringLiteral("周二")),
                     I18n::tr(QStringLiteral("周三")), I18n::tr(QStringLiteral("周四")),
                     I18n::tr(QStringLiteral("周五")), I18n::tr(QStringLiteral("周六")),
                     I18n::tr(QStringLiteral("周日"))});
    m_day->setCurrentIndex(Config::instance().scheduleDay() - 1);
    f1->addRow(I18n::tr(QStringLiteral("每周几：")), m_day);

    m_dom = new QSpinBox(g1);
    m_dom->setRange(1, 28);
    m_dom->setValue(Config::instance().scheduleDayOfMonth());
    f1->addRow(I18n::tr(QStringLiteral("每月第几天：")), m_dom);
    main->addWidget(g1);

    QGroupBox* g2 = new QGroupBox(I18n::tr(QStringLiteral("备份位置")), this);
    QFormLayout* f2 = new QFormLayout(g2);
    QHBoxLayout* hb = new QHBoxLayout;
    m_backupDir = new QLineEdit(Config::instance().backupDir(), g2);
    m_backupDir->setPlaceholderText(Util::defaultBackupDir());
    QPushButton* browse = new QPushButton(I18n::tr(QStringLiteral("浏览")), g2);
    hb->addWidget(m_backupDir);
    hb->addWidget(browse);
    connect(browse, &QPushButton::clicked, this, [this] {
        const QString start = m_backupDir->text().isEmpty() ? Util::defaultBackupDir() : m_backupDir->text();
        const QString d = QFileDialog::getExistingDirectory(this, I18n::tr(QStringLiteral("选择备份目录")), start);
        if (!d.isEmpty())
            m_backupDir->setText(QDir::fromNativeSeparators(d));
    });
    f2->addRow(I18n::tr(QStringLiteral("目录：")), hb);
    f2->addRow(QString(), new QLabel(I18n::tr(QStringLiteral("留空则使用默认目录：")) + Util::defaultBackupDir(), g2));
    main->addWidget(g2);

    QGroupBox* g3 = new QGroupBox(I18n::tr(QStringLiteral("常规")), this);
    QFormLayout* f3 = new QFormLayout(g3);
    m_lang = new QComboBox(g3);
    m_lang->addItems({I18n::tr(QStringLiteral("中文")), QStringLiteral("English")});
    m_lang->setCurrentIndex(Config::instance().language());
    f3->addRow(I18n::tr(QStringLiteral("语言：")), m_lang);
    f3->addRow(QString(), new QLabel(I18n::tr(QStringLiteral("语言更改将在下次启动时生效。")), g3));

    m_backupMode = new QComboBox(g3);
    m_backupMode->addItems({I18n::tr(QStringLiteral("每次询问")), I18n::tr(QStringLiteral("创建新备份")),
                            I18n::tr(QStringLiteral("覆盖旧备份"))});
    m_backupMode->setCurrentIndex(Config::instance().backupMode());
    f3->addRow(I18n::tr(QStringLiteral("存档覆盖：")), m_backupMode);

    m_closeAction = new QComboBox(g3);
    m_closeAction->addItems({I18n::tr(QStringLiteral("退出程序")), I18n::tr(QStringLiteral("最小化到任务栏")),
                             I18n::tr(QStringLiteral("每次均询问"))});
    m_closeAction->setCurrentIndex(Config::instance().closeAction());
    f3->addRow(I18n::tr(QStringLiteral("单击关闭时：")), m_closeAction);
    main->addWidget(g3);

    QDialogButtonBox* bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    bb->button(QDialogButtonBox::Ok)->setText(I18n::tr(QStringLiteral("确定")));
    bb->button(QDialogButtonBox::Cancel)->setText(I18n::tr(QStringLiteral("取消")));
    connect(bb, &QDialogButtonBox::accepted, this, &SettingsDialog::onAccept);
    connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);
    main->addWidget(bb);
}

void SettingsDialog::onAccept() {
    Config& c = Config::instance();
    c.setScheduleMode(m_mode->currentIndex());
    c.setScheduleTime(m_time->time().toString(QStringLiteral("HH:mm")));
    c.setScheduleDay(m_day->currentIndex() + 1);
    c.setScheduleDayOfMonth(m_dom->value());
    c.setBackupDir(m_backupDir->text().trimmed());
    c.setLanguage(m_lang->currentIndex());
    c.setBackupMode(m_backupMode->currentIndex());
    c.setCloseAction(m_closeAction->currentIndex());
    c.save();
    accept();
}
