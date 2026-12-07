#include "SimpleIni.h"

#include <QFile>
#include <QStringConverter>
#include <QTextStream>

bool SimpleIni::load(const QString& path) {
    m_lines.clear();
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return false;

    QTextStream in(&f);
    in.setEncoding(QStringConverter::Utf8);
    in.setGenerateByteOrderMark(false);

    QString currentSection;
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.endsWith(QLatin1Char('\r')))
            line.chop(1);

        const QString t = line.trimmed();
        if (t.isEmpty() || t.startsWith(QLatin1Char('#')) || t.startsWith(QLatin1Char(';'))) {
            Line l;
            l.kind = QStringLiteral("other");
            l.raw = line;
            m_lines.append(l);
        } else if (t.startsWith(QLatin1Char('[')) && t.endsWith(QLatin1Char(']'))) {
            const QString name = t.mid(1, t.size() - 2).trimmed();
            currentSection = name;
            Line l;
            l.kind = QStringLiteral("section");
            l.raw = line;
            l.section = name;
            m_lines.append(l);
        } else {
            const int eq = t.indexOf(QLatin1Char('='));
            if (eq > 0) {
                Line l;
                l.kind = QStringLiteral("entry");
                l.raw = line;
                l.section = currentSection;
                l.key = t.left(eq).trimmed();
                l.value = t.mid(eq + 1).trimmed();
                m_lines.append(l);
            } else {
                Line l;
                l.kind = QStringLiteral("other");
                l.raw = line;
                m_lines.append(l);
            }
        }
    }
    return true;
}

bool SimpleIni::save(const QString& path, QString* err) const {
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        if (err) *err = QStringLiteral("无法写入配置文件：") + path;
        return false;
    }
    QTextStream out(&f);
    out.setEncoding(QStringConverter::Utf8);
    out.setGenerateByteOrderMark(true);
    for (const Line& l : m_lines) {
        if (l.kind == QStringLiteral("entry"))
            out << l.key << QStringLiteral(" = ") << l.value << QLatin1Char('\n');
        else
            out << l.raw << QLatin1Char('\n');
    }
    return true;
}

int SimpleIni::findEntry(const QString& section, const QString& key) const {
    for (int i = 0; i < m_lines.size(); ++i) {
        const Line& l = m_lines.at(i);
        if (l.kind == QStringLiteral("entry") && l.section == section && l.key == key)
            return i;
    }
    return -1;
}

int SimpleIni::findSection(const QString& section) const {
    for (int i = 0; i < m_lines.size(); ++i) {
        const Line& l = m_lines.at(i);
        if (l.kind == QStringLiteral("section") && l.section == section)
            return i;
    }
    return -1;
}

int SimpleIni::sectionEnd(int sectionIndex) const {
    for (int i = sectionIndex + 1; i < m_lines.size(); ++i) {
        if (m_lines.at(i).kind == QStringLiteral("section"))
            return i;
    }
    return m_lines.size();
}

QString SimpleIni::value(const QString& section, const QString& key, const QString& def) const {
    const int i = findEntry(section, key);
    return i >= 0 ? m_lines.at(i).value : def;
}

void SimpleIni::setValue(const QString& section, const QString& key, const QString& value) {
    const int e = findEntry(section, key);
    if (e >= 0) {
        m_lines[e].value = value;
        return;
    }

    Line entry;
    entry.kind = QStringLiteral("entry");
    entry.section = section;
    entry.key = key;
    entry.value = value;

    const int sec = findSection(section);
    if (sec >= 0) {
        const int end = sectionEnd(sec);
        int lastEntry = -1;
        for (int i = sec; i < end; ++i)
            if (m_lines.at(i).kind == QStringLiteral("entry"))
                lastEntry = i;
        const int pos = lastEntry >= 0 ? lastEntry + 1 : sec + 1;
        m_lines.insert(pos, entry);
    } else {
        Line header;
        header.kind = QStringLiteral("section");
        header.raw = QLatin1Char('[') + section + QLatin1Char(']');
        header.section = section;
        m_lines.append(header);
        m_lines.append(entry);
    }
}

void SimpleIni::removeSection(const QString& section) {
    const int sec = findSection(section);
    if (sec < 0)
        return;
    const int end = sectionEnd(sec);
    m_lines.remove(sec, end - sec);
}

QStringList SimpleIni::sections() const {
    QStringList list;
    for (const Line& l : m_lines) {
        if (l.kind == QStringLiteral("section") && !list.contains(l.section))
            list << l.section;
    }
    return list;
}

void SimpleIni::appendRaw(const QString& line) {
    Line l;
    l.kind = QStringLiteral("other");
    l.raw = line;
    m_lines.append(l);
}
