#include "AskDialog.h"
#include "I18n.h"

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QVBoxLayout>

AskDialog::AskDialog(const QString& title, const QString& question,
                     const QStringList& options, int defaultIndex,
                     const QString& keepText, QWidget* parent)
    : QDialog(parent) {
    setWindowTitle(title);

    QVBoxLayout* l = new QVBoxLayout(this);
    l->addWidget(new QLabel(question, this));
    for (int i = 0; i < options.size(); ++i) {
        QRadioButton* r = new QRadioButton(options.at(i), this);
        if (i == defaultIndex)
            r->setChecked(true);
        m_radios << r;
        l->addWidget(r);
    }
    if (!keepText.isEmpty()) {
        m_keep = new QCheckBox(keepText, this);
        l->addWidget(m_keep);
    }

    QDialogButtonBox* bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    bb->button(QDialogButtonBox::Ok)->setText(I18n::tr(QStringLiteral("确定")));
    bb->button(QDialogButtonBox::Cancel)->setText(I18n::tr(QStringLiteral("取消")));
    connect(bb, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);
    l->addWidget(bb);
}

int AskDialog::choice() const {
    for (int i = 0; i < m_radios.size(); ++i)
        if (m_radios.at(i)->isChecked())
            return i;
    return 0;
}

bool AskDialog::keepChoice() const {
    return m_keep && m_keep->isChecked();
}
