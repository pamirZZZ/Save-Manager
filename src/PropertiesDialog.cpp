#include "PropertiesDialog.h"
#include "I18n.h"
#include "Util.h"

#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>

PropertiesDialog::PropertiesDialog(const SaveEntry& e, QWidget* parent)
    : QDialog(parent), m_entry(e) {
    setWindowTitle(I18n::tr(QStringLiteral("属性")));

    QFormLayout* fl = new QFormLayout(this);
    m_name = new QLineEdit(e.name, this);
    m_game = new QLineEdit(e.game, this);
    m_path = new QLineEdit(e.path, this);
    m_icon = new QLineEdit(e.icon, this);

    QHBoxLayout* pathBox = new QHBoxLayout;
    QPushButton* pathBtn = new QPushButton(I18n::tr(QStringLiteral("浏览")), this);
    pathBox->addWidget(m_path);
    pathBox->addWidget(pathBtn);
    connect(pathBtn, &QPushButton::clicked, this, &PropertiesDialog::browsePath);

    QHBoxLayout* iconBox = new QHBoxLayout;
    QPushButton* iconBtn = new QPushButton(I18n::tr(QStringLiteral("浏览")), this);
    iconBox->addWidget(m_icon);
    iconBox->addWidget(iconBtn);
    connect(iconBtn, &QPushButton::clicked, this, &PropertiesDialog::browseIcon);

    fl->addRow(I18n::tr(QStringLiteral("列表名：")), m_name);
    fl->addRow(I18n::tr(QStringLiteral("关联游戏：")), m_game);
    fl->addRow(I18n::tr(QStringLiteral("文件夹位置：")), pathBox);
    fl->addRow(I18n::tr(QStringLiteral("自定义图标：")), iconBox);

    QDialogButtonBox* bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    bb->button(QDialogButtonBox::Ok)->setText(I18n::tr(QStringLiteral("确定")));
    bb->button(QDialogButtonBox::Cancel)->setText(I18n::tr(QStringLiteral("取消")));
    connect(bb, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);
    fl->addRow(bb);
}

void PropertiesDialog::browsePath() {
    const QString d = QFileDialog::getExistingDirectory(
        this, I18n::tr(QStringLiteral("选择文件夹位置")), m_path->text());
    if (!d.isEmpty())
        m_path->setText(QDir::fromNativeSeparators(d));
}

void PropertiesDialog::browseIcon() {
    const QString f = QFileDialog::getOpenFileName(
        this, I18n::tr(QStringLiteral("选择图标文件")), m_icon->text(),
        I18n::tr(QStringLiteral("图标或程序 (*.ico *.png *.jpg *.jpeg *.bmp *.exe *.lnk);;所有文件 (*.*)")));
    if (!f.isEmpty())
        m_icon->setText(QDir::fromNativeSeparators(f));
}

SaveEntry PropertiesDialog::entry() const {
    SaveEntry e = m_entry;
    e.name = m_name->text().trimmed();
    e.game = m_game->text().trimmed();
    e.path = QDir::fromNativeSeparators(m_path->text().trimmed());
    e.icon = QDir::fromNativeSeparators(m_icon->text().trimmed());
    return e;
}
