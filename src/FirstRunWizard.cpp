#include "FirstRunWizard.h"
#include "I18n.h"
#include "Util.h"

#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWizardPage>

FirstRunWizard::FirstRunWizard(QWidget* parent) : QWizard(parent) {
    setWindowTitle(I18n::tr(QStringLiteral("SaveManager 初始设置")));
    setWizardStyle(QWizard::ModernStyle);
    setOption(QWizard::NoBackButtonOnStartPage, true);
    setButtonText(QWizard::NextButton, I18n::tr(QStringLiteral("下一步")));
    setButtonText(QWizard::BackButton, I18n::tr(QStringLiteral("上一步")));
    setButtonText(QWizard::FinishButton, I18n::tr(QStringLiteral("完成")));
    setButtonText(QWizard::CancelButton, I18n::tr(QStringLiteral("取消")));

    QWizardPage* p1 = new QWizardPage(this);
    p1->setTitle(I18n::tr(QStringLiteral("开始")));
    QVBoxLayout* l1 = new QVBoxLayout(p1);
    QLabel* t1 = new QLabel(
        I18n::tr(QStringLiteral("首次使用需要完成以下设置：\n1. 确认 Documents 文件夹位置\n2. 选择需要管理的游戏存档文件夹")),
        p1);
    l1->addWidget(t1);
    l1->addStretch();
    addPage(p1);

    QWizardPage* p2 = new QWizardPage(this);
    p2->setTitle(I18n::tr(QStringLiteral("Documents 文件夹")));
    QFormLayout* fl = new QFormLayout(p2);
    m_docEdit = new QLineEdit(Util::documentsDir(), p2);
    QPushButton* browseDoc = new QPushButton(I18n::tr(QStringLiteral("手动选择")), p2);
    connect(browseDoc, &QPushButton::clicked, this, [this] {
        const QString d = QFileDialog::getExistingDirectory(
            this, I18n::tr(QStringLiteral("选择 Documents 文件夹")), m_docEdit->text());
        if (!d.isEmpty())
            m_docEdit->setText(QDir::fromNativeSeparators(d));
    });
    QHBoxLayout* hb = new QHBoxLayout;
    hb->addWidget(m_docEdit);
    hb->addWidget(browseDoc);
    fl->addRow(I18n::tr(QStringLiteral("位置：")), hb);
    addPage(p2);

    QWizardPage* p3 = new QWizardPage(this);
    p3->setTitle(I18n::tr(QStringLiteral("选择存档文件夹")));
    QVBoxLayout* l3 = new QVBoxLayout(p3);
    l3->addWidget(new QLabel(I18n::tr(QStringLiteral("添加需要备份或管理的游戏存档文件夹。")), p3));
    m_list = new QListWidget(p3);
    l3->addWidget(m_list);
    QHBoxLayout* hb2 = new QHBoxLayout;
    QPushButton* addBtn = new QPushButton(I18n::tr(QStringLiteral("添加文件夹")), p3);
    QPushButton* rmBtn = new QPushButton(I18n::tr(QStringLiteral("移除所选")), p3);
    hb2->addWidget(addBtn);
    hb2->addWidget(rmBtn);
    hb2->addStretch();
    l3->addLayout(hb2);
    connect(addBtn, &QPushButton::clicked, this, [this] {
        QString d = QFileDialog::getExistingDirectory(
            this, I18n::tr(QStringLiteral("选择存档文件夹")), m_docEdit->text());
        if (d.isEmpty())
            return;
        d = QDir::fromNativeSeparators(d);
        QListWidgetItem* it = new QListWidgetItem(d, m_list);
        it->setData(Qt::UserRole, d);
        it->setIcon(Util::folderIcon());
    });
    connect(rmBtn, &QPushButton::clicked, this, [this] {
        const QList<QListWidgetItem*> sel = m_list->selectedItems();
        for (QListWidgetItem* it : sel)
            delete it;
    });
    addPage(p3);

    QWizardPage* p4 = new QWizardPage(this);
    p4->setTitle(I18n::tr(QStringLiteral("完成")));
    QVBoxLayout* l4 = new QVBoxLayout(p4);
    l4->addWidget(new QLabel(I18n::tr(QStringLiteral("设置完成，点击“完成”开始使用。")), p4));
    l4->addStretch();
    addPage(p4);
}

QList<SaveEntry> FirstRunWizard::selectedSaves() const {
    QList<SaveEntry> list;
    for (int i = 0; i < m_list->count(); ++i) {
        const QListWidgetItem* it = m_list->item(i);
        SaveEntry e;
        e.path = it->data(Qt::UserRole).toString();
        e.name = QFileInfo(e.path).fileName();
        if (e.name.isEmpty())
            e.name = e.path;
        list.append(e);
    }
    return list;
}

QString FirstRunWizard::documentsDir() const {
    return QDir::fromNativeSeparators(m_docEdit->text());
}
