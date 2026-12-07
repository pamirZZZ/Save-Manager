#pragma once

#include <QString>
#include <QStringList>
#include <QVector>

// 简单的行保留型 INI 解析器。
// 支持 [Section] 段落与 key = value 条目，# 或 ; 开头的行视为注释。
// 加载后修改某条值时会原地更新，注释与未知行会被保留。
class SimpleIni {
public:
    bool load(const QString& path);
    bool save(const QString& path, QString* err = nullptr) const;

    QString value(const QString& section, const QString& key, const QString& def = QString()) const;
    void setValue(const QString& section, const QString& key, const QString& value);
    void removeSection(const QString& section);
    QStringList sections() const;
    void appendRaw(const QString& line);

    bool isEmpty() const { return m_lines.isEmpty(); }

private:
    struct Line {
        QString kind;    // "section" | "entry" | "other"
        QString raw;     // section/other 的原始文本
        QString section; // section 名称（section 行：本段落名；entry 行：所属段落）
        QString key;
        QString value;
    };
    QVector<Line> m_lines;

    int findEntry(const QString& section, const QString& key) const;
    int findSection(const QString& section) const;
    int sectionEnd(int sectionIndex) const;
};
